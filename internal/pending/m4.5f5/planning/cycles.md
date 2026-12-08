# M4.5f5 planning: mutual cycles, payloads and the loop place of a list leaf in the code as built (2026-12-08)

Verbatim report of a read-only survey agent (Explore, no advisor) at `0d857c71`: cycle detection and the list-node
test, the predicate graph and the sites that assume a self-loop, payload shapes, what may hold a list and the
traversal guards, and D6 (an ordinary loop that loads a list leaf). Nothing was built or run. The plan cites it by
section; its §2 items 1 to 3, 8, 12 and 13 rest on it. Its headline: a mutual cycle passes every guard keyed on a
member that points to its own structure, so the guards are re-keyed before the refusal lifts (the plan's item 3).
Its second finding (an owning `int *` payload is refused with home "M8", not "M4.5f5") is the plan's Flip F5.

---

I'm in read-only mode, so I'm returning the report here and not writing a plan file. Every claim is from code at HEAD `0d857c71`, marked [R] (read) or [I] (inferred). Short paths: E = `src/backend/encode.cpp`, L = `src/vir/lower.cpp`, C = `src/vir/check.cpp`, V = `src/vir/vir.cpp`, VH = `src/vir/vir.h`, LV = `scripts/lint_viper.py`, all under `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f4`.

Two findings stand out:
- **Mutual cycles would crash the reader, not mis-verify.** Every guard against endless descent tests "has an owning member pointing to itself". A cycle A→B→A passes all of them, so the closure code recurses until the stack overflows (item 4) [I].
- **The payload message names the wrong home for scalar payloads.** An owned `int *` or `char *` payload is refused at the link with "M8", not "M4.5f5" as record 0071 item 1 says (item 3b) [R]. The pin checks only tag and line, so nothing catches it.

**What moved since the older surveys:** `check_predicate_graph` 9064→E:9711; `close_leaf` E:7164→7357; `close_source` E:7391→7596; `fold_stmt` L:10015→10446; `leaf_value_rule` L:5469→5543; `predicate_leak_rows` L:21436→21900; `ptr_use` L:7365→7346. Record 0071 item 11's L:23003/23496 are now `held_keys` L:23510 and the unused-variable holder at L:24019-24033.

---

**1. Cycle detection and the list-node test**
- **List-node test** [R]:
  - `struct_info` (E:35321) pre-scans for a member pointing to the structure itself (E:35423-35435).
  - The owning-member branch (E:35779-35824) refuses at that member:
    - an owning member to another structure beside a self member: "(an owned payload)" (E:35792-35796), home M4.5f5;
    - a second self member: "(a tree)" (E:35797-35800), home M4.5f5;
    - a bad shape: `list_shape_refusal` (E:35801-35805), home M8.
  - Otherwise it sets `list_member` (E:35811) and calls `add_list_predicate` at the end (E:35875-35878).
- **Cycle through another structure** [R]:
  - `owning_reaches` (E:35285-35316) is a depth-first walk with a `seen` set over the front end's field lists.
  - Its edges are by-value structure members (always) and owning fields declared no later than the field being checked (decl-position key, E:35291-35304).
  - Callers: E:35716 (a by-value member) and E:35813-35823 ("makes `S` own itself through `T` … M4.5f5").
  - Because of the declaration-order limit, the cycle is reported at the field declared last. This matches the pin `reject_owning_field_mutual.c` @L16.
- **`check.cpp` backstop** [R]:
  - `owning_reaches` over VIR (C:418-437) and `list_node` (C:1279-1303), used at C:527-540 with "makes the struct own itself … M4.5f5".
  - The self-test cases `owning_field_cycle_self` and `owning_field_cycle_pair` are at `selftest_cases23.inc:194-212`.
- **What the reader keeps per structure** [R]:
  - `StructMember::owning` and `ref_to_uninit` flags (E:35836-35844).
  - `structs_` (a StructInfo with ok/silent/type).
  - `list_preds_`, a map from structure to its list predicate (E:7128).
  - The owning leaves (path, type, marked) are recomputed on demand by `owning_leaves` (E:7112-7124). No graph or strongly-connected-component data is stored.
- **The list predicate** [R]:
  - `add_list_predicate` (E:7238-7263) makes one predicate per list-node structure: C name is the tag, one parameter `p`, the block atom, nullable, shaped.
  - Its nested instance is `callee = f` (itself), `member`, text "the list `p->next` owns".
  - The Viper prefix `PL_` comes from L:79. `check.cpp` requires every list predicate to come before any routine (C:1340-1352, trap 11).
- **What one predicate per structure of a strongly connected component would need** [I]:
  - `struct_info` is lazy and works per structure. A structure is registered before its members are read (E:35318-35320, 35414-35416).
  - So the predicates of a component can only be built after all its member structures are read, and still before any routine.
  - The nested callee of P_A is P_B (`PredicateBody::Nested::callee` already allows another function, VH:997-998).
  - `owning_reaches`' declaration-order limit is only suited to refusing; it cannot be reused to compute components.

**2. Predicate graph and body shapes**
- **Data and checks** [R]:
  - `PredicateBody` (VH:987-1027) holds one `Nested` (callee/member/member_name/loc/text) plus value clauses. The body's block atom is `requires_[0]`.
  - `check_predicate_graph` (E:9711-9764) walks `pred_order_` of user routines only. The list predicate is a VIR function, never in `pred_order_`, so this check never sees it.
  - `check.cpp`'s `predicate_cycle_rule` (C:1573-1598) uses `predicate_cycle_members` (V:2962-2988), which covers every predicate, list ones included.
  - `list_predicate_rules` (C:1326-1336) demands `nested.callee == &f`, the self member, and `list_node` (self).
  - `instance_rules` (C:2150-2265) is generic apart from `list_leaf_root` (V:2487).
  - The lint's cycle rule is at LV:5782-5789. It also requires a `PL_` predicate to nest ITSELF (LV:5791-5793) and refuses a user predicate nesting a `PL_` (LV:5794-5795).
- **Sites that assume the nested predicate is the same one (self-loop)**:
  - `fold_on_demand`'s nested held row uses `perm_of_pred(method_name(pred), link)` (L:10042-10044) [R]. It needs `pbody.nested.callee`.
  - The null-instance fold `null_instance_fold(pred,…)` folds `pred(null)` (L:9973-9992). It is called from L:10036-10039 and the written fold at L:10494-10507 [R]. It needs `Q(null)`.
  - `fold_stmt`'s held, null and liveness rows already use `q = nested.callee` (L:10508-10523) [R].
  - `link_leaf` (L:9722-9737), `link_cell` (L:9953-9970), `predicate_decl` (L:9741-9780) and `inserted_unfold` (L:10408-10443) read the predicate's own member. They are generic [R].
  - The leak row `predicate_leak_rows` (L:21900+) is per predicate. Exemptions use `c.pred == &pf`, which is generic; the message reads "a list of `struct …`" [R].
  - The measure:
    - lowering L:27017-27040 needs only `is_list_predicate`;
    - `check.cpp` C:7972-7990 needs an invariant instance of the same callee and variable;
    - the reader's `list_measure_instance` (E:8920-8943) is keyed on `list_node_of` (self) [R].
    - The termination plugin records `nestedPredicates` for any `acc(Q(e))` at an `unfold`, and the relation is transitive (`silicon.md`:39, 54-64). So mutual nesting should check [I, from the survey].
  - Messages: `instance_text` "the list `x` owns" for every list predicate (L:9620-9627); fold texts "cerastes folds one node back" (L:10045-10047) [R].
  - Lint: the fold on demand and the written fold spell `{pred}(null)` and `perm({pred}(<link>))` (LV:5516-5520, 5615-5623) [R].
  - The reader's own keys are all self-only: `list_node_of` (E:7266-7273), `list_pred_of`, `close_source` `cv.list` (E:7683), `convert_list_sites` (E:8396+), `inserted_unfolds` (E:27000-27011), and `vir::self_owning_member` (V:2534-2545) [R].

**3. The payload**
- **(a) Accepted pointees outside a list node** [R]:
  - E:35539-35595 refuses `owning(n)`, arrays, non-pointers and references, function pointers, `void *`, const or volatile pointees, and pointers to a structure with aggregate array members.
  - Pointers to integers (`char` included) and to structures are accepted. `check.cpp` mirrors this at C:516-540.
  - So `CERASTES_OWNING char *name` in a non-list structure is accepted [I: no rule refuses it, no test pins it].
  - Its clause `p->name == NULL || cerastes_owns_block(p->name)` is a block site through a load (`close_leaf`, E:7357-7383). It is lowered by `block_conj` (L:9109) with token, lv, offset 0 and the one cell.
  - `char` storage: a counted `malloc(n*sizeof(char))` is refused, M4.6 (E:25970-25973). No test in `tests/memory` has an owning char member or a single-char malloc [R]. A "name" string is therefore M4.6; a payload today is one `char` [I].
- **(b) The member rule** [R]:
  - `list_shape_refusal` (E:7197-7234) admits scalars and non-owning pointers to structures. It refuses arrays, by-value structures, pointers to non-structures, references and `ref_to_uninit` members. It ignores the `owning` marker.
  - The mismatch in practice:
    - an owning `int *`/`char *` payload is refused at the link with home **M8**, through `list_shape_refusal` (E:35801-35805);
    - only an owning pointer to a structure gets the M4.5f5 text (E:35792-35796).
  - Record 0071 item 1 says M4.5f5 for both. The pin `own_list_reject_payload.c` checks only tag and line.
  - `check.cpp`'s `list_node` and `predicate_pointee_ok` (C:1253-1303) also refuse a pointer to a scalar, and `predicate_rules` refuses marked members of non-list predicates (C:1392-1404).
- **(c) Is there any predicate body with two block atoms or a site through a load?** No [R]:
  - the reader's `judge_shape` (E:9551-9553, 9618-9621);
  - `check.cpp`'s `predicate_rules` (C:1406-1418);
  - the lint's `pred_body_problem` (LV:5279+): core lines once (LV:5348-5350), "pointer member that is not a pointer to a structure … M8" (LV:5395-5397);
  - `PredicateBody` has no slot for one.
  - What it would need [I]: a data field in `PredicateBody` (VH:984-986 says the body is never derived from the type); the guarded clause in `predicate_decl`; the payload block's rows in `fold_on_demand` (L:9995-10054) and `fold_stmt` (L:10483-10492). An unfold needs nothing extra. The leak rows already cover tokens inside `P(x)` (L:21900+). The lint body and fold rules need the same.
- **(d) A holder with a list leaf and a non-list owning leaf** [R]:
  - `struct stack { owning node *head; owning int *stats; }` is accepted at the declaration.
  - Every site covering it is refused at the atom (M4.8): E:7832-7841 (unwritten), E:7823-7831 (written clause, deviation D8). Pin: `own_list_reject_sibling_under_site.c`.
  - The early `return` after merging a written non-list clause (E:7842-7859) still drops the sibling covers for non-list holders. It was never probed for that case; `standing.md:168` stays open.

**4. What may hold a list**
- **Refusals** [R]:
  - by-value parameter or result: `signature_vtype` E:577-583;
  - global or `static` local: `global_vtype` E:704-709;
  - `owning` parameter: `read_marker` E:5722-5729;
  - `owning` function: `apply_function_markers` E:6536-6543;
  - `owning` variable: `read_variable_markers` E:21925-21932;
  - copy, value, compound literal or temporary: `struct_type_of` E:22491-22498;
  - local: `declaration` E:27724-27732;
  - struct copy: `copy_struct` E:28996-29003;
  - marked member: E:35825-35834;
  - source rules in `close_source`: E:7610-7621, 7670-7694, 7696-7754.
  - Backstops: C:787, C:2270-2273, C:2308-2314, C:2112-2146 (`list_site_rules`), L:4210, L:4308, L:31200.
- **The seven traversal guards (now internal errors)** [R]:
  - traversals 1-5 share one guard in `close_leaf`, E:7369-7380; its message still says "built in step A2";
  - traversal 6: `exempt_owned_fields`, L:21802-21810;
  - traversal 7: `owner_loop_sites`' `closure_leaf` L:28211-28217 and `make_closure` L:28245-28252, through `refuse_list_owner` (L:4146-4152).
- **What the guards key on** [R]: all seven test "the pointee is a list node" via `self_owning_member`. The holder refusals test "holds a list": the reader recursively (E:7141-7160); the backstops one level deep (V:2449-2470, L:4122-4145).
  - A tree has a self member, so every guard fires [R].
  - A mutual cycle has none, so nothing fires. `close_source` → `close_leaf` → `close_struct` would recurse A→B→A until the stack overflows [I]. All of them must learn "is a node of an owning cycle".

**5. D6**
- **Cause** [R]:
  - The list unit is `acc(P(h)) && (h != null ==> acc(lv(h), write))` (`instance_unit`, L:9710-9719), held in the method frame.
  - An instance is never a site, so `held_keys` (L:23510-23566) adds no key for it. It only adds keys for atom sites and for block sites through a load (L:23531-23545). A site on the formal itself rides on the copy `s`'s heap place (L:24027-24250).
  - A non-list leaf's clause is a block site through a load, so it gets an `eb_` place (snapshot `entry_snapshots` L:20655-20683, places L:23700-23860).
  - In the loop, `ptr_use` (L:7346-7384) asserts `perm(lv(block_of(t))) > none` on the loaded head, which fails: `lifetime`.
- **The fix** [I]:
  - A key for the list leaf, an `eb_`/`lb_` snapshot (`entry_snapshots`, `need_lb` L:23369-23410), and branches in `key_root_ref` and `key_tag` (L:23456-23505). Without them it hits the internal error at L:23485.
  - A liveness-only place: precedent at L:23842-23860, using `add_place`'s `gl` alias guards (L:23784-23815), with no token.
  - The rows are the existing ones: entry `kl := perm(lv)` (L:26453-26459), invariant `gl ==> acc(lv, kl)` (L:26512-26516), back-edge "not lost" row (L:27281-27284). At exit the invariant comes back into the frame.
- **Predicate loops** [R]: they cannot load `s->head`. Using `s` there is refused (E:27522-27531), and item 11 keeps the sites in the frame. So the D6 place applies to ordinary loops only and must stay off in predicate loops.
- **Soundness question** [I]: the lv is carried at amount `kl` (write) while `P(h)` stays in the frame.
  - The value kept for `s->head` must tie the load to `eb`.
  - Aliasing with a heap place for a local `n = s->head` must go through the `gl` guards. Without them the entry exhale fails, which is fail closed.
- **Trees and holders** [I]: a tree holder has one leaf, so the same code applies. A holder with two list leaves is accepted today (C:2232-2238 keys by root and member), so it needs two places with pairwise guards. A payload lives inside the body, so it adds no leaf.

**6. Other things a cycle or payload meets**
- **Store value rule** [R]: `leaf_value_rule` (L:5543-5584) adds the `perm(P(x))` disjunct only through `list_predicate_of` (L:5525-5542, keyed on self).
  - For `a->b = x` in a mutual cycle, a folded `P_b` fails the plain row, which is fail closed [I].
  - Callers: `struct_store` L:7621, `store` L:8030, `struct_cell_write` L:15384, `cell_write` L:15573.
- **`free` of a node still holding a payload** [R]: `free`'s parameter carries no closure (0055:125-127). No row stands at `free(p)` (0055:198-207). The end-of-function `leak_row` (L:21884-21897) reports, or a loop's back-edge token row.

---

**Sites to change**

(M) Mutual cycles:
- component detection plus refusal: E:35285-35316, 35779-35824 (~80-120 lines);
- deferred creation of all component predicates before any routine: `add_list_predicate` E:7238-7263 (~60);
- the "cycle node" test: E:7128-7192, 7266-7273, `close_leaf` guard 7369-7380, `close_source` 7683 (~40);
- V:2449-2470, 2534, 2604-2675, `predicate_cycle_members` 2962 (~40);
- C:418-437, 527-540, 1279-1336, 1573-1598, 2112-2146, 7972 (~60);
- L:4122-4145, 5525-5542, 21802-21810, 28211-28252 (~40);
- `fold_on_demand` and the null-fold callers L:10036-10047, 10494-10507, plus texts L:9620 (~30);
- reader measure/sites E:8396+, 8920-8943, 27000 (~20);
- lint LV:5782-5795, 5516-5623 (~50, plus tests);
- flip self-test case `owning_field_cycle_pair`.

(P) Payload:
- E:35787-35812 and 7197-7234 (~30);
- `PredicateBody` VH:987 plus V (~20);
- `add_list_predicate`, including recursive closure of a structure payload (~40);
- C:1253-1303, 1392-1404, 1424-1476 (~50);
- `predicate_decl` L:9741-9780, `fold_on_demand` L:9995-10054, `fold_stmt` L:10483-10492 (~80-120);
- lint `pred_body_problem` LV:5279-5420 and LV:5481-5640 (~80, plus tests);
- `char` strings wait for M4.6 (E:25970).

(D6) Loads of a list leaf in an ordinary loop:
- `held_keys` L:23510-23566 (~15);
- derived key / `collect_derived` L:8446-8530 (~20);
- `entry_snapshots` L:20625-20683 (~15);
- `key_root_ref` / `key_tag` / labels L:23456-23505, 23620-23660 (~25);
- `loop_places` liveness-only place L:23784-23860 (~30);
- case splits L:25486 (~10);
- 3-4 self-test cases. The loop rows themselves stay unchanged.

**Traps**
1. **Unguarded liveness permission.** A body or payload clause must keep `L != null ==> acc(lv)`. Two null leaves (a tree's two null children, two null payloads) would otherwise hold one cell twice, an infeasible state, and everything after would verify. See the comment at L:9706-9709.
2. **The "list node" test means different things.** In VIR and lowering it is `self_owning_member`, which is true for a tree (first self member only) and false for a mutual cycle. `link_cell`/`link_leaf` read one member. These fail closed via Viper's `fold.failed` as an internal error, but any change must not route a tree through one-nested rows only.
3. **`close_source` early return (E:7859)** for non-list holders silently drops sibling clauses. Every case traced fails closed [I], but it is a weakening.
4. **`check_predicate_graph` never sees list predicates.** Exempting list components in `predicate_cycle_members` must keep refusing cycles among user predicates.
5. **Tokens folded inside an instance are invisible** to `forperm t [t.tok]`, `holds_token` and `held_updates` (`owning.md` §11). A payload's token inside `P(x)` is accounted for only by the `P` leak row.
6. **D6's place must take the alias guards and the not-lost row.** It also must not run in predicate loops.
