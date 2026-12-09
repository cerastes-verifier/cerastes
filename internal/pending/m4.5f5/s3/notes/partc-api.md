# Part C API note (il-analyst -> orchestrator, edg-backend), 2026-12-09 13:50 UTC

No code written; `src/` untouched. [R] = read in code at HEAD 4227350b (file:line), [I] = inferred. Everything below was read in `src/vir`,
`src/viper` and the self-test cases; nothing was built or run.

## 0. Outcome (read this first)

1. **The lowering is already per link.** Commits 2 and 3 made `predicate_decl`, `fold_on_demand`, `fold_stmt`, `null_instance_fold`,
   `link_leaf`, `link_cell`, the sibling-row skip, the pair row, `separation_rows`, `inserted_unfold`, `leaf_value_rule` and the leak rows
   key on `PredicateBody::Link::callee` or on the pointee structure's own predicate, not on "the node's own predicate" [R: sites in
   section 3]. What still assumes "a link points to its own type" in `src/vir` and `src/viper` is small: **one gate and the noun
   functions in `lower.cpp` (about 8 sites, all texts or the gate), five rules in `check.cpp`, and the definition in `vir.cpp`**. No new
   VIR field is needed.
2. **The S59 (m) Viper, hand-read against the code, is what the current lowering writes** [R: `s59_m_folders.vpr:250-257` writes the
   item node's empty instances as `fold acc(PL_item__1(null), write)` then `fold acc(PL_folder__0(null), write)`, each under its own
   guard, one held row per link over `PL_item` and `PL_folder` and NO sibling row between the two (different pointee predicates); that is
   `fold_on_demand` at lower.cpp:10005-10090 with `q = *pl.callee`]. So the lowering work is the gate, the nouns and the texts; the risk is
   in `check.cpp` (a rule that admits too much) and in the reader's data, not in the rows.
3. **One definition, widened; `check.cpp` keeps refusing every new shape through a local self-link test until step 2.** The widening of
   `is_node` changes its value only on a structure that lies on an owning cycle WITHOUT a self-loop (a mutual pair, a 3-cycle), and
   `check_program` refuses every such program today (section 4, rule A), so step 1 changes no verdict and no Viper.
4. Three existing self-test cases pin messages that a careless rewrite would change (section 8): `nodepl_lower_link_to_another_predicate`,
   `nodepl_lower_list_predicate_link_to_another_predicate`, `nodepl_two_links_list_predicate`, `listpl_predicate_not_over_a_list_node`.
   The plan below keeps each substring.
5. Questions for the orchestrator: none that block. Three decisions of mine are listed in section 9 for veto.

## 1. The definition of item 3 over any cycle, and where it lives

**Where:** `src/vir/vir.cpp` (`is_node_link` at 2534, `node_links` 2541, `is_node` 2554) and its declarations/comment in `src/vir/vir.h:1363-1376`
[R]. The signatures stay (`bool is_node_link(const StructType&, const StructMember&)`, `std::vector<const StructMember*> node_links(const
StructType&)`, `bool is_node(const StructType&)`), so every caller compiles unchanged. `holds_node` (2474) and `struct_holds_node` (2449)
are already written over `is_node` of the pointee and need no edit [R: vir.cpp:2457-2462, 2657, 2794].

```
namespace {
// the ONE edge of the owning graph: the pointee structure of an owning pointer member, else null
const StructType* owning_edge(const StructMember& m)
{
    return m.owning && m.type.is_ptr() && m.type.pointee != nullptr && m.type.pointee->is_struct() ? m.type.pointee->struct_type : nullptr;
}
}
// S lies on a cycle of the owning graph: a path of one or more owning edges leads from S back to S
bool is_node(const StructType& st)
{
    std::set<const StructType*> seen;
    std::vector<const StructType*> todo {&st};
    while (!todo.empty()) { const StructType* at {todo.back()}; todo.pop_back();
        for (const StructMember& m : at->members)
        { const StructType* t {owning_edge(m)}; if (t == nullptr) continue; if (t == &st) return true; if (seen.insert(t).second) todo.push_back(t); } }
    return false;
}
// an owning member of a node whose pointee is a node (its own type, a node of its cycle, a node of another cycle)
bool is_node_link(const StructType& st, const StructMember& m) { const StructType* t {owning_edge(m)}; return t != nullptr && is_node(st) && is_node(*t); }
// node_links: unchanged loop over is_node_link, declaration order
```

Properties (each is a self-test case or an audit item):
- **Terminates on any cycle of any length**: each structure is expanded at most once (`seen`), so at most |structs| expansions [I, by the
  loop]. No recursion (so no stack depth either). Audit C item: this is the only new traversal; `owning_reaches` (check.cpp:425) already
  carries a `seen` set; `struct_holds_node` is bounded by depth 16; `contains_by_value` by depth 64 [R].
- **`is_node(S)` is true iff `node_links(S)` is non-empty** [I, proof]: S on a cycle through the member `m` -> its pointee `T` is on the
  same cycle, so `is_node(T)`, so `m` is a link; conversely a link makes `is_node(S)` true by the first conjunct. `check.cpp` states the
  equivalence as an internal guard in `node_predicate_rule` (cheap; section 4).
- **Only owning pointer members are edges.** A by-value member and a non-owning pointer are not. A cycle that needs a by-value edge is
  not a node cycle; it stays refused (item 1, M8) by `check.cpp` rule A below, not by the definition.
- **A holder is not a node and its member is not a link** (`is_node_link` needs `is_node(st)`): `struct set { owning struct tree *root; }`
  has `node_links(set).empty()`; `root` is a *link leaf* of the holder, which the existing sites already test as "owning pointer whose
  pointee `is_node`" (vir.cpp:2657, 2794; check.cpp:2226; lower.cpp:4042, 22014, 28530, 28564) [R], not as `is_node_link`. No edit.
- **Cost:** `is_node` is a DFS per call (no cache: `StructType` is a plain struct and any pointer-keyed cache would go stale across the
  self-test's many programs: a stale cache is an unsound answer). Called per store, per leaf in `object_leaves` loops; structures are few.
  [I: no measurable cost; the full check's timing will show it]
- **The reader must not use `vir::is_node` on a program under construction to decide something it cannot revisit** [I]: while `struct_info`
  is in the middle of a structure (members of a later structure not yet added) the answer is transient. Item 3's design already says the
  reader makes its own test on the front end's field lists; `check.cpp`'s agreement rule below is the net for any disagreement. I mention it
  because `encode.cpp`'s `list_node_of` (7296) and `node_phrase` (7306) call `vir::is_node`/`node_links` and are read during `struct_info`.

## 2. What the edg-backend must hand me (PredicateBody and the program)

`PredicateBody` ALREADY carries every datum [R: vir.h:988-1044]: `links[]` each `{callee, member, member_name, loc, text}` in ascending
member order, `payloads[]` (empty until Part P), `nullable`, `shaped`, `clauses[]` (empty for a node predicate). **Change in meaning only:**
`Link::callee` is the NODE PREDICATE OF THE LINK MEMBER'S POINTEE STRUCTURE (itself for a self link, another node's predicate otherwise);
the vir.h comment at 995-996 and 1000 is updated. `Link::text` is read by no one in `src/vir` or `src/viper` [R: grep `\.text` finds only
unrelated `l.text`; the lowering writes its own texts from `member_name` and the argument's spelling]; fill it as before.

What I need in the VIR the reader builds, per node `S` (in any declaration order):
1. exactly one `Function` with `predicate = list_predicate = true` over `p: S *`, the block atom as its one `requires` (as `add_list_predicate`
   at encode.cpp:7253-7292 does), `nullable`, `shaped`, no clauses, no payloads;
2. **every predicate of the program added before any routine** (check.cpp:1360-1370 `list_predicate_rules` last loop, unchanged: ids are
   deque positions, a later predicate would shift the Viper names `PL_x__<id>` of existing programs). For a cycle: add the Functions of all
   its nodes first (flag, parameter, atom), THEN fill each `pbody.links` (a `callee` may stand later in `Program::functions()`: vir.h:1000
   already says so [R]). Name order: I suggest struct-id order inside a cycle so that `PL_folder__0`, `PL_item__1` come out as in S59 (m); an
   existing program with only self-loop nodes must keep today's creation order (its Viper must not move). Your call, not mine, but name it
   in your note to me;
3. one `Link` per link of the node in member order with `callee` = the pointee's node predicate (pointer, already created) and `member` the
   member's index; `check.cpp` compares each against `node_links(*S)` (section 4);
4. the instances over link leaves, the inserted `unfold`s and the written `fold`s exactly as for a self link (`b_.instance(pred_of_pointee,
   arg)`): the instance's callee must be the pointee's predicate (the type check `Expr::type` vs `callee->params[0].type` is generic);
5. nothing else: no per-structure flag, no SCC table, no new Program API.

## 3. Every site that assumes a link's pointee is the node's own predicate (or its own type)

"N" = behaviour-neutral for every program the reader builds today (self links only); "T" = text only; "R" = a rule.

| # | Site | What it assumes | Change | |
|---|---|---|---|---|
| 1 | vir.cpp:2534-2562 `is_node_link`, `is_node` (header comment 1363-1368, "step A1: the only edge ... is the self-loop") | self loop only | the definition of section 1 | N (step 1) |
| 2 | vir.h:995-1000 comment on `Link::callee` | "each callee the predicate itself" | comment only | N |
| 3 | check.cpp:528-548 member rule: `is_node_link(st,m) && !list_node(st)` / `!is_node_link(st,m) && owning_reaches(T, &st)` | `is_node_link` means self link; the second clause refuses a mutual cycle | step 1: both read a local `points_to_self(st, m)` (today's `is_node_link`); step 2: rule set of section 4 | N then R |
| 4 | check.cpp:1286-1303 `list_node(st)` | every owning member is a self link (`is_node_link`) | step 1: `points_to_self`; step 2: every owning member `is_node_link` (a non-link owning member = payload, refused: Part P/M8) | N then R |
| 5 | check.cpp:1314-1370 `list_predicate_rules`: `l.callee == &f` (1347) | each link's callee is the predicate itself | step 2: `l.callee != nullptr && l.callee->list_predicate` and over the link member's pointee structure; message keeps "does not nest itself over each owning member" | R |
| 6 | check.cpp:1611-1635 `node_predicate_rule` | text "an owning member points to itself" | text; add the `is_node == !node_links.empty()` guard | N |
| 7 | check.cpp:1641-1670 `predicate_cycle_rule` | every non-self-loop cycle of predicates is refused | step 2: a cycle member that is `list_predicate` is not refused; the refusal of a user's predicate that is on or nests into a cycle stays; new: a user's predicate that nests a node predicate, and a node predicate that nests a non-node predicate, are refused | R |
| 8 | check.cpp:8123-8200 `instance_measure_rules` | none: it already asks "every function of the recursion cycle has exactly one instance measure of a node predicate" and never that the predicates are equal [R: 8184-8199] | none; a self-test case proves two predicates in one cycle | N |
| 9 | lower.cpp:9652-9685 `node_predicate_gate`: `own_type_links = ... && l.callee == &f`; `f.list_predicate && !own_type_links` => internal error | links all to the predicate itself | `own_type_links` becomes "every link's callee is a node predicate (`callee->list_predicate`) whose parameter pointee structure is the link member's pointee"; the payload and user-predicate-two-links branches stay; **the message text keeps "has N links and M payloads, which this step does not lower"** (pinned, section 8) for the case that still fails | R |
| 10 | lower.cpp:9688-9702 `node_noun`, `owns_text`, `smaller_verb` | the noun by link count alone: 1 link = list, more = tree | noun by item 2: all links to itself -> 1 "list", >=2 "tree"; otherwise "nodes". `smaller_verb`: "fewer" for "nodes". The three texts "the nodes `a` owns", "may not get fewer" are item 2's and item 10's | T |
| 11 | lower.cpp:27323, 27354, 27396 loop measure text (`list_measure_tree` bool, "smaller"/"shorter ... in this loop") | two nouns | store the verb string from `smaller_verb` instead of the bool ("may not get fewer in this loop") | T |
| 12 | lower.cpp:18095-18099 and 31488-31494: function measure and call-site termination text | uses `owns_text`, `smaller_verb` | follow 10, no edit | T |
| 13 | lower.cpp:9956-9970 `null_instance_fold` message "Viper's own fold of the empty <noun of callee> that ends <owns_text(callee, arg)>": `arg` is the PARENT node's pointer but the noun is the LINK's predicate | built as if callee == parent | pass the parent predicate for the "ends" phrase, keep the callee's noun for "the empty ...": for a self link the text is byte-identical | T |
| 14 | lower.cpp:10098 (`second_of_its_predicate` null fold text) | own predicate: correct (it folds the instance's own predicate) | none | N |
| 15 | lower.cpp:5482 `leaf_value_rule` "... nor a list it holds" and 22140, 22179 leak rows "still holds/owns a <noun> of `S`" | "a " + noun | add `node_phrase_a(f)` = "a list" / "a tree" / "nodes" (no article); "...nor nodes it holds", "...still owns nodes of `item`" | T |
| 16 | lower.cpp:5436-5452 `list_predicate_of` (first node predicate over the field's pointee structure) | none: keyed on the POINTEE structure, which is the link's pointee predicate; unique because `node_predicate_rule` requires exactly one | none | N |
| 17 | lower.cpp:10005-10090 `fold_on_demand`: per link `q = *pl.callee` for the empty instance, held row, liveness row and the nested text; sibling row only when `lx.callee == ly.callee` (10062) | none | none | N |
| 18 | lower.cpp:10620-10710 `fold_stmt` (written fold): the same, `q = *pl.callee`; sibling row only for one callee (10692) | none | none | N |
| 19 | lower.cpp:9731-9737 `predicate_decl`: `instance_unit(*l.callee, link_leaf(f, l, p))`, `link_leaf` reads the OWNER's block | none; a nested unit of another predicate is the S59 (m) body | none | N |
| 20 | lower.cpp:10150-10170 `instance_rows` pair row `a == null || a != b` between any two node predicates (`is_list_predicate` of both); `separation_rows` (10190); `second_of_its_predicate` compares predicate pointers | none | none | N |
| 21 | lower.cpp:10520-10557 `inserted_unfold`: the guard's cell is the node's first link, `link_cell(pred, links.front())` | none (any link of the node is a cell of its block) | none | N |
| 22 | lower.cpp:22110-22200 `predicate_leak_rows`: one row per node predicate, exemptions by `c.pred == &pf` | none | texts of 15 | T |
| 23 | lower.cpp:18104-18108, 18545-18560 explicit termination: an instance measure has no explicit row; "a fixed point precedes a recursive call whose measure is an instance" is an internal error (19471) | none | none: mutual disposers call each other through call-graph components, not through predicate identity | N |
| 24 | lower.cpp:22014, 28530, 28564, 4042, 4121, 4219, 31562 (traversal guards 6 and 7, `holds_node_one_level`) | key on `is_node(pointee)` | widen with section 1; **every one of them is then correct for a mutual cycle** (the descent stops at the first node) | N |
| 25 | lower.cpp:23772 D6 place: `link_leaf_count(st) != 1`; vir.cpp:2623-2660 `requires_site_stays_in_frame`: every owning member `is_node(pointee)` | link leaf = owning pointer to a node | none; `link_leaf_count` is "how many owning members point to a node", any cycle | N |
| 26 | vir.cpp:3089 `predicate_cycle_members` and check.cpp:326-337 `named_predicates_` fixed point | a visited set, any cycle | none (terminate on any cycle [R]) | N |
| 27 | check.cpp:2202-2247 `list_site_rules`, 2249ff `instance_rules` keys `{root, member}` | per member, not per predicate | none: two link leaves of a site give two keys | N |

Not on the list because nothing reads them as per-structure: `lowered.cpp` (names only), `emit.cpp` (order-agnostic predicate list at 606),
`prelude.cpp`. `self_owning_member`, named in the planning survey, no longer exists in `src/vir` or `src/viper` (replaced by the
`is_node` family in step A1) [R: grep].

## 4. check.cpp as the rules will read

**A. Member rule (`struct_type`, 528-548).** Step 1: unchanged verdicts through `points_to_self`. Step 2, for an owning pointer member `m` of `st`
with pointee structure `T` (positive identification):
- the existing refusals (not a pointer, an aggregate-array pointee) stay;
- **a cycle through a by-value member** (new explicit rule, today only implied by the second clause): for each by-value member (or element
  of an array member) of structure type `U` of `st`, if `U == &st` or `owning_reaches(U, &st)` over owning AND by-value edges, refuse, text
  names M8 ("a cycle through a by-value member"). `owning_reaches` already ends on any graph (`seen`, check.cpp:425);
- **a payload** (an owning member of a node that is not a link: `!is_node_link(st, m)` while `is_node(st)`): refused, naming Part P (today's text for
  a node with a payload: "a payload is Part P"); an owning member of a NON-node (a holder's member to a plain structure) is accepted as today;
- the second clause `!is_node_link && owning_reaches(T,&st)` stays as belt and braces (it can only fire for a cycle through a by-value edge).
`rc` self-test substring "makes the struct own itself" (cases 23: `owning_field_cycle_self` and `_pair`) must stay in the payload text and in the by-value text.

**B. `list_node(st)`** (1286): every owning member is `is_node_link(st, m)`, every other member a scalar or a non-owning pointer to a structure of
the program, at least one owning member. Unchanged for self-only nodes.

**C. Agreement.** `node_predicate_rule` (1611): for every `st` with `is_node(st)` exactly one node predicate over `st` (unchanged; text "is a node (it lies
on a cycle of owning members)"; keeps "has N node predicates"); plus the internal guard `is_node(st) == !node_links(st).empty()`.
`list_predicate_rules` (1314): a node predicate is over a structure with `is_node` and `list_node` true; its links are exactly `node_links(*node)` in
order (`&node->members[l.member] == node_link_members[k]`, 1347); each link's `callee` is a function with `list_predicate` whose parameter
pointee is the link member's pointee structure; `payloads` empty (Part P); `nullable`, no clauses. `predicate_body_rules` (1444) already checks
that the callee is a read predicate of the program and that its pointee equals the link's pointee [R: 1479-1493]. Between them, "node predicate
over S" <=> "S is a node", and "link k nests the predicate of the k-th link's pointee".

**D. `predicate_cycle_rule`** (1641): `predicate_cycle_members` is computed over all predicates. Refuse a member iff it is NOT a node predicate (a
user's predicate on any cycle stays refused: `predbody_cycle_*` unchanged); a node predicate on a cycle is fine because rule C already
forces every link of a node predicate to a node predicate, so a cycle that contains a node predicate contains only node predicates. New
positive rules: a non-node predicate with a link whose callee is a node predicate is refused ("no user's predicate nests one"); a node predicate with a
link to a non-node predicate is refused by C.

**E. Instance-measure rule** (8123): no change [R: it admits any node predicate per function and requires only that every function of the
call cycle has one instance measure of a node predicate]. Self-test: two predicates in one cycle.

**F. Items already generic:** list_site_rules (2202), instance_rules (2249; keys `{rkey, member}`), predicate_loop_rules (8251), `holds_node` users
(789, 2369, 2408), the statement rules for `fold`/`unfold` (4735-4770: any `is_list_predicate` callee).

## 5. Order of steps (after you accept this note and say item 1's snapshot is cut)

**Step 1: the definition and the agreement, behaviour-neutral, the reader and `check_program` still refuse every new shape.**
Files: `src/vir/vir.cpp`, `src/vir/vir.h` (comment), `src/vir/check.cpp` (the `points_to_self` local in rule A/B, the text and the guard of rule C),
`src/viper/selftest_cases59.inc` (new, one include line in `selftest.cpp`; or append to 56: your choice, I use a new file). No `lower.cpp` edit.
Why it is neutral [I, to be proven]: `is_node`'s value changes only on a structure on an owning cycle without a self-loop. Such a structure
makes `check_program` refuse today (rule A's second clause fires at each member of the cycle: the existing `owning_field_cycle_pair` verdict)
and after step 1 (the same clause reads `points_to_self`, still false). Every other structure's `is_node` is as before (a self-loop is a cycle).
Proofs I will run (once you say builds are allowed and src/ is mine): VIR self-test: every pre-existing case same verdict, the written `.vpr` files `diff -rq` identical to
`build/m4.5f5/s3/base/selftest`; new cases as section 7 list; `check.cpp` change reviewed for "unchanged on self-only programs".

**Step 2: links to another node and mutual cycles accepted by `check_program` and lowering; the reader still refuses.** Files: `check.cpp`
(rules A to D), `lower.cpp` (sites 9, 10, 11, 13, 15), vir.h comments, self-test cases. After it, `owning_field_cycle_pair` flips. Neutral for
every program the reader builds; evidence: VIR self-test + regeneration byte-identical.

**Step 3 (edg-backend's, not mine):** the reader builds the predicates together and lifts its refusals; the regeneration; the new programs.

Between steps I report; the audit C material is sections 3 and 8.

## 6. A thing the orchestrator should know about the messages in `src/`

`src/vir` messages that name Part C or M4.5f5 for a form Part C builds: check.cpp:545 (member rule text: "a cycle through another structure
Part C", lifted at step 2; the payload part keeps its Part P home), check.cpp:1285 comment, 1639 comment, lower.cpp:9650, 9682, 9689 (gate text
and comment), vir.h:996, 1365-1367 comments [R]. `src/backend/encode.cpp` has its own (edg-backend).

## 7. Self-test cases I will add (positive and twin each), file `selftest_cases59.inc`

Helpers: `mutual_kit(k)` builds `struct folder { owning struct item *items; int id; }`, `struct item { owning struct item *next; owning struct folder *sub; int
size; }` and their two predicates created together (functions first, links after), with `pred_make`/`predbody_nest`-style helpers taking a
callee; `rc` = check refusal, `ru` = lowering backstop, `lc` = verifies with Silicon (the corpus run by `run_tests.py`; I do not run it).

Step 1 (every one `rc`, each observes `is_node` through the agreement rule or through the unchanged refusal):
- `nodedef_pair_a_is_a_node`, `nodedef_pair_b_is_a_node`: A <-> B, no predicates -> "the struct 'A' is a node ... has 0 node predicates" and the same for B. Twin: `nodedef_chain_is_no_node` is an accepted program (`lc`): `struct leaf {int v;}`, `struct hold { owning struct leaf *p; }`, no predicate, a function that mallocs and frees: not a node, no predicate needed. Twin 2 (`rc`): a predicate over `hold` -> "is not over a list node" (the existing text).
- `nodedef_three_cycle_each_is_a_node` (3 structures, `rc` per struct), twin `nodedef_two_of_three_by_value` (`rc`, the third edge by value: refused as today at the member, "makes the struct own itself").
- `nodedef_shelf_entry`: `shelf {next, entries}` with `entry {next}`: both are nodes (`rc` "has 0 node predicates" for entry, and shelf still refused at the member, today's text); twin: a holder `struct set { owning struct entry *e }` -> accepted, `set` is no node (`lc`).
- `owning_field_cycle_pair` and `owning_field_cycle_self` UNCHANGED at step 1.

Step 2 (positive, then the twin that stays refused for the stated reason):
- `partc_pair_verifies` (this IS the flipped `owning_field_cycle_pair`; I keep the name for the positive `lc` and rename nothing else): folder/item with their predicates;
  `pb_has` pins the two nested units (`acc(PL_item__1(loc(member(p, 0), 0)...`, `acc(PL_folder__0(...`), `items_dispose`/`folder_dispose` calling each other with
  implied instance measures verify. Twins: `owning_field_cycle_pair_no_predicates` (`rc`, "has 0 node predicates"), `..._one_predicate` (`rc`), `..._predicate_nests_itself`
  (`rc`, "does not nest itself over each owning member": `item`'s `sub` link nests `PL_item`), `..._link_to_a_user_predicate` (`rc`), `..._user_predicate_on_the_cycle` (`rc`,
  "is part of a cycle of predicates that is not a self-loop": the existing text), `..._user_predicate_nests_a_node_predicate` (`rc`).
- `partc_pair_recursion_on_same_instance_fails` (`lc`, `termination` at the call), twin of the positive; `partc_pair_texts`: `k.require_map("termination", "... the nodes `t` owns may not get fewer")`.
- `partc_pair_pair_row` (two instances of different predicates in one `requires`: verifies; the twin passes `a == b` ... cannot type; instead `partc_pair_two_folders_same_pointer` (`lc`, fails the pair row at the call)).
- `partc_pair_fold_on_demand_rows` (`lc`): `folder_add` by the item site; `pb_has` for the two empty-instance folds, the held rows over `PL_item` and `PL_folder`, and NO sibling row; twin: the same with `next` and `sub` both pointing to items (a node with two links of ONE predicate, `item2 {next, other}`): the sibling row stands (`require_map` "point to the same node").
- `partc_shelf_entry_verifies` (`lc`, a link into another cycle: two instances of two predicates in one `requires`, the loop over shelves), twins: shelf freed with its entries owned (leak row), the entry list's predicate missing (`rc`).
- `partc_three_cycle_verifies` (`lc`): A -> B -> C -> A, text "the nodes ... owns"; twin `rc`: C's predicate is a user's.
- `partc_instance_measure_two_predicates_mixed_with_integer` (`rc`, existing text "whose measure is not an instance of a node predicate"): twin of 8's positive.
- by-value: `partc_cycle_by_value_refused` (`rc`, the new rule A text), `partc_payload_refused` (`rc`, "payload", positive: a holder with a plain owning member `lc`).
- raw lowering (`ru`): a node predicate whose link callee is another node predicate over the WRONG structure (agreement hole): "has N links ... which this step does not lower" (the
  gate's text kept); a link to a non-node predicate: the two existing `nodepl_lower_*` cases must still pass unchanged.
- texts: `partc_text_nodes_noun` (`ru`-free: `require_map` on a call row: "calls `consume` without owning the whole allocation `f` points to: `consume` needs the nodes `f` owns, ...").
Total about 30 cases, 6 to 8 of them `lc` (Silicon).

## 8. Existing cases whose pinned text this plan keeps (do not weaken)

[R] `nodepl_lower_link_to_another_predicate` (cases56:233) "has 2 links and 0 payloads, which this step does not lower"; `nodepl_lower_list_predicate_link_to_another_predicate` (cases56:223)
"has 1 links and 0 payloads, which this step does not lower" (both link a node predicate to a user's non-node predicate `other`: the gate still fires for it);
`nodepl_two_links_list_predicate`, `nodepl_tree_predicate_misses_a_link` "does not nest itself over each owning member"; `listpl_predicate_not_over_a_list_node`
"is not over a list node"; `owning_field_cycle_self` "makes the struct own itself"; `predbody_cycle_two_predicates` "is part of a cycle of predicates that is not a self-loop",
`predbody_nesting_a_cycle_member`, `predbody_nesting_a_refused_chain`; `listpl_lower_*` "an owning leaf that points to a list node" etc. (the `refuse_list_owner` texts, sites 24);
`partb_measure_mixed_cycle` "whose measure is not an instance of a node predicate"; `nodepl_node_without_its_predicate` "has 0 node predicates". If one of these must change,
that is a STOP for you, not my edit.

## 9. Decisions of mine (veto if you disagree) and the audit C material from this side

1. Texts for the third noun outside "the nodes `a` owns": "a list"/"a tree"/"nodes" (no article) in the leak rows and the store row (site 15); "fewer" in the measure text.
2. `is_node` has no cache (section 1).
3. `owning_field_cycle_pair` keeps its name as the positive case; the refused twins get new names (section 7). The count of cases changes by about +30 and the existing 4299/1008 stay.

Audit C material (my side): (a) `is_node` terminates on any cycle (the only new traversal), (b) a user's predicate cannot join a cycle (rule D, both directions, cases), (c) the node predicate's links
equal `node_links` in order and each callee is THE predicate of the pointee (rule C + `node_predicate_rule` uniqueness: without uniqueness `list_predicate_of` would silently take the first),
(d) the unit of another predicate is guarded exactly as its own (`instance_unit(*l.callee, ...)` reads the callee's `nullable`; lower.cpp:9731-9737; the liveness `acc` under `!= null`), (e) the
three texts name the right structure (site 13 is the one place that mixes parent and link), (f) no new internal error path swallowed: gate (site 9) returns false and `predicate_decl` emits nothing:
every later site that reads `pbody.links` of a gate-failed predicate already tolerates it (the `callee == nullptr` returns at 10029-10050, 10626) [R]; I will add one case per failure.
