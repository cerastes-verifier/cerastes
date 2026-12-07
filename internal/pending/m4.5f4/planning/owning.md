# M4.5f4 planning survey: the owning-field code as built (2026-12-07)

Verbatim report of a read-only survey agent (Opus) at commit `c67516cc`, saved by the planning of M4.5f4
(`.claude/plans/m4-5f4-recursive-owning-fields.md`). Nothing was built or run. The planner read in the source
`close_leaf`/`close_struct`, the settle step and the checker's owner rule of a predicate loop (both keyed on named
objects, not on a structure type), `held_keys` (a block site on a formal gets no place of its own) and the three
callers of the loop's closure sites (owners in scope, named leaves, owning globals only). What the plan does with
it: section 2's seven unbounded traversals get guards in Part A1 and are never reached, since the plan's item 3
refuses every named object and `owning` variable that holds a list; section 11's top-level-token rows are the plan's
item 7 (the value rule) and item 6 (an `unfold` before `free` and before a callee's atom); section 11's item 4 (a
suspected defect of `close_source`, inferred, fail closed) is probed in Part A (A2) and noted in
`internal/notes/standing.md`; section 11's items 1 to 3 are corrections to record 0055's text.

---

I did not call the advisor tool: you ruled it out as a project rule, and that takes precedence over the system prompt's default. Nothing was built, run or edited.

# Survey: owning fields as built (c67516cc), for M4.5f4 planning

**Path legend:**
- `E` = /home/mborland/Documents/cerastes/cerastes/src/backend/encode.cpp
- `L` = /home/mborland/Documents/cerastes/cerastes/src/vir/lower.cpp
- `C` = /home/mborland/Documents/cerastes/cerastes/src/vir/check.cpp
- `H` = /home/mborland/Documents/cerastes/cerastes/src/vir/vir.h
- `T` = /home/mborland/Documents/cerastes/cerastes/tests/memory
- `D` = /home/mborland/Documents/cerastes/cerastes/doc/modules/ROOT/pages
- `P` = /home/mborland/Documents/cerastes/cerastes/scripts/lint_viper.py

## 1. The flag and the cycle check

**The flag.**
- The attribute is registered as `{"owning","?(X)","r|v|p|d",RAF_ENTITY_ATTACHED}` at src/backend/register_attributes.cpp:74 [read].
- It is stored as `StructMember::owning` (H:193-195), copied into `StructLeaf::owning` (H:246-247) and `LeafPath::owning` (H:309) [read].
- `struct_leaves` and its two sibling views expand by-value members only; they never follow pointers (H:272-283) [read: the doc comment].

**The reader, in `struct_info` (E:34252-34752).**
- It collects the attribute nodes per member (E:34361) [read].
- It refuses with `unsupported_annotation` [read]:
  - a bit-field (E:34375-34379);
  - the attribute twice, `owning(n)`, an array, a non-pointer or reference, a function pointer, `void*`, a `const` or `volatile` pointee, a pointee with an aggregate array (E:34455-34511).
- After those, the cycle check runs (E:34685-34704), then `add_member` and the flag is set (E:34705-34709) [read].

**The algorithm in the encoder.** `owning_reaches(from,target,limit,seen)` at E:34216-34247 (declared at E:482-487) [read]:
- It is a depth-first search with a `seen` set.
- A by-value struct member is always an edge.
- An owning pointer-to-struct field is an edge only if it is declared no later than `limit`, comparing (`seq`, `column`) keys (E:34222-34239).
- The test is `pu == t || owning_reaches(pu,t,f,seen)` (E:34691).
- So a cycle is reported once, at its last-declared owning field.

**What the encoder reports.**
- Self-cycle: "owning field `next` of `struct node` makes `struct node` own itself; recursive ownership is M4.5f4 (decision 0055 item 2)" (E:34697-34698) [read].
- Mutual cycle: "…closes a cycle of ownership through `struct A`; recursive ownership is M4.5f4…" (E:34699-34700) [read].
- The position is the attribute node (E:34695). The member is not added (`continue`) and `ok=false`. The struct becomes `!ok` and silent, so its uses are not diagnosed again (E:34286, 34741-34748, comment at E:465) [read].

**The backstop in `check.cpp`.**
- `owning_reaches` at C:412-434 walks `held_struct` (by value, arrays included) and owning pointer→struct fields. It has a `seen` set and no declaration-order limit [read].
- At C:512-534, every owning member whose pointee is the struct itself, or reaches it, fails with "the owning member 'x' of the struct 'S' makes the struct own itself" [read].
- That is the same text for a mutual cycle, and it is reported at every owning field on the cycle (both `A.b` and `B.a`) [inferred from the loop].

**Tests.**
- T/negative/reject_owning_field_recursive.c expects `rejected cerastes-unsupported_annotation @ L9` (trailing attribute) [read].
- reject_owning_field_mutual.c expects `@ L16`, which is `B.a`, the later field [read].
- The self-tests `owning_field_cycle_self` and `owning_field_cycle_pair` (src/viper/selftest_cases23.inc:193-209) are `rc` cases: `check_program` must reject them with a message containing "makes the struct own itself" (src/viper/selftest.cpp:611-614) [read].

## 2. Traversals that rely on acyclicity

**Would recurse forever (no visited set, no depth bound) on a self-referential owning field:**

| Function | Where | What happens |
|---|---|---|
| `close_leaf` ↔ `close_struct` | E:7164-7180, 7182-7197 | Mutual recursion into the pointee's owning leaves; stack overflow. It stops only at a leaf that is also `ref_to_uninit` (E:7174-7177) [read] |
| `close_source` | E:7391-7560 | Calls `close_leaf` twice per cover (`given_blocks` E:7446-7450; clause E:7455) [read] |
| `apply_owning_closure`, `apply_invariant_closure` | E:7562-7612, 7616-7657 | Reach the loop through `close_source` [read] |
| `deep_expr` | E:6629-6653 | `close_struct` for an owning `struct S*` global or `static` local (called from `apply_owning_globals` E:6786 and `deep_clause` E:6668) [read] |
| `global_closure` | E:6655-6667 | `close_struct` for a struct global or `static` struct local (`add_static_local_atoms` E:15571, 15585) [read] |
| `exempt_owned_fields` | L:21327-21352 | Recurses into each owning leaf's pointee. It ignores `ref_to_uninit` and emits a new `exm_` per level. It runs in `main` for every static owner whose type points to a struct (L:21407-21414) [read] |
| `closure_leaf` / `make_closure`, inside `owner_loop_sites` | L:27631-27666, 27667-27706 | Generic recursive lambda. It is called for owning `struct S*` locals (L:27746-27768), struct leaves (L:27772-27840) and owning globals (L:27843-27868). `owner_marked` is tested only at the root (L:27758, 27829, 27857) [read] |

**Finite: walk by value or expression trees only, so they would not loop** [read unless noted]:
- `owning_leaves` (E:7068-7080), `leaf_is_owning` (E:13917), `owning_leaf_at` and `owning_member_addr` (E:21394-21424), `owner_target`, `owner_by_name` (E:21427-21475).
- `vir_aggregate_has_marked` (E:14067, depth-bounded), `vir_struct_has_marked` (E:14371, depth < 32).
- `vir::struct_has_owning_member` (src/vir/vir.cpp:2631-2659, `seen` set).
- C: `struct_has_marked` (C:6507), `owning_leaf_place` (C:6528-6548).
- L, owner enumerations: `owners_of`, `has_owning_leaf`, `leaf_owners_of` (L:4114-4158), `global_owners_of` (L:4256-4275), `held_name`, `owner_value`, `owner_type`, `owner_text` (L:4191-4253), `site_leaf_owner` (L:4504), `tracked_owner_at` (L:5411), `owning_leaf_of` (L:5450).
- L, rows and checks: `held_updates` (L:4335-4468), `is_heap_program` (L:8604-8644), `block_cells` (L:8879-8895), `array_block_possible` (L:27034+, depth > 64 bound), `owner_marked` (L:27874).
- Per-site loops, finite in the number of sites: `resolve_blocks` (L:28142+), `wblock_rows` (L:28679), `block_call_rows`' `deep()` (L:10154-10168), `closure_cover` (L:21594-21621) [read]; `tie_not_invalidating` (E:6074) [inferred].

**Would skip silently:**
- Named owners (`held_` ghosts, `global_owners_of`, `leaf_owners_of`) cover only the top-level leaf such as `s.head`, never `head->next`. That is by design, since deeper levels are closure sites [read].
- `check.cpp`'s `predicate_pointee_ok` accepts an owning link (see §7) [read].

## 3. The closure pass

**When it runs.**
- `encode_contract` (E:7963-8151) calls, in order: `apply_owning` (E:8146), `apply_owning_globals` (E:8147), `apply_owning_closure` (E:8148), `finish_atoms` (E:8149) [read].
- After that, `function_of` calls `check_not_invalidating` and `tie_not_invalidating` (E:7800-7804) [read].
- Loop invariants: `apply_invariant_closure` (E:26398), before `check_invariant_atoms` [read].
- Static struct locals: `add_static_local_atoms` (E:15479, run at E:35123, after every body) builds `global_closure` directly [read].

**Sources.** Every `Owns` atom and every `OwnsBlock` site, per list (requires = 0, ensures = 1) (E:7576-7606) [read]. A site marked `must_init` (requires side) or `ref_to_uninit` closes nothing (`closure_marked` E:7319-7353, tested at E:7401) [read].

**What an atom covers.** A pointer to a struct covers its owning leaves (E:7419-7430). A leaf atom `owns(p->q)` covers its own leaf (E:7431-7444) [read].

**The VIR form.**
- `Binary(LOr, Binary(Eq, Deref(MemberAddr…(base,k)), Null), Atom(OwnsBlock, Deref(MemberAddr…), amount −1))`.
- A nested pointee gives `LOr(eq, LAnd(site, inner))` (E:7167-7179; `leaf_read` E:7151-7159).
- It is spliced after the source atom as `LAnd(atom, clause…)` by `replace_node` (E:7551-7559), so it inherits the atom's guards [read].
- Its `PlaceKey` `via` ends in the load step (`closure_cover` relies on this, L:21597) [read].
- Each clause is recorded in `closure_source_` for messages (E:7466) [read].

**Merging a written clause.**
- A written block site on the same place, with guards equal to the source's guards plus `L==NULL`, is accepted. Any other shape is rejected (E:7467-7494) [read].
- `reads`/`live`/`owns` on the leaf's block beside the source is rejected (E:7495-7515) [read].
- A duplicate place is left to `finish_atoms` (E:7516-7519) [read].

**Bodiless contracts.**
- A given `ensures` block with no `requires` partner is rejected, except a partnerless `owns(*r)` result whose closure gives exactly one block (E:7520-7543) [read].
- The tie row ("returns the block of `X` without saying it is the one its `requires` took") is in `wf_method` (L:32544, row at L:32650-32662) [read].

**Covered atoms.** The clause is still added in VIR. Lowering turns it into `true` (`block_atom`, L:9256-9260), gives it a `false` guard at returns (L:21656-21660) and skips it in the leak exemption (L:21369) [read].

**Lowering of the clause.**
- At calls: `block_call_rows` (L:10111-10262). It emits separation rows first, deferring "deep" closure sites (0056 item 12), then `block_rows` per site (L:9287+; the token row is `token_held`, L:9269-9274) [read].
- At returns: `block_returns` (L:21635+, `block_rows` at L:21706) [read].
- As a contract atom: `block_atom` (L:9157-9262) [read].
- Also: `leak_exemption` (L:21356), `block_entry_checks` (L:21546), `site_root` (L:10433), and `block_mode` (marked closure, L:8702-8722) [read].

## 4. Stores to an owning field

**Through a pointer** (`p->q = x`): `store` (L:7851; owning branch at L:7937-7941) calls `leaf_value_rule` (L:5469-5496). It emits no leak row [read]. Message: "owning field `p->q` receives a pointer that is not the start of a block the function holds" [read].

**Inside an expression:** `cell_write` (L:14955; L:15097-15119) [read].

**By name** (`s.q = x`, `g.q = x`): `leaf_owner_of` then `global_owner_rows` (L:5357-5391, called at L:7927-7934). It emits, in order [read]:
1. the `ending_row` "assigning to owning field `s.q` still holds its block" (L:5378-5379, L:4486);
2. the value rule;
3. the one-object row;
4. then `global_owner_after`: `held := nv != null` (L:5392-5395).

A Viper row of this shape, from the fixture tests/viper-smoke/memory/s41_c_main_holds_ok.vpr:174-179 [read]:
```
if (!((t__4 != null) ==> ((offset_of(t__4) == 0) && (perm(loc(block_of(t__4), (-1)).tok) == write)))) {
    assert false
  }
  ...
  held_GB_g__0_0 := t__4 != null
```

**`held_` ghosts.**
- Declared per scope (L:4165-4172); set to `false` at scope entry (L:19476-19480) [read].
- After every call and `free`: `held := held && perm(cell)>none && holds_token(v)` (L:4378-4388) [read].
- A callee given `&s` whose `ensures` covers the leaf (`gives_param_leaf`, L:4594) gives `held := (perm(cell)>none ? v : null) != null` (L:4389-4403); there is an alias variant (L:4404-4418) [read].
- Globals and leaves of struct globals: L:4423-4467 [read].
- By-value parameter copies: L:30608-30630 [read].

**Lifetime end:** `owners_exit` (L:5580-5615): "owning field `s.q` still holds its block" [read].

**`main`'s exemption.**
- Tags `cerastes:owning-global GB_g/k` (L:1889-1901) [read].
- Terms in `leak_exemption` (L:21383-21416) [read].
- Deeper levels through `exm_` ghosts (`exempt_owned_fields`) [read].

**Copies:** `struct_store` (L:7451-7545; owning leaf at L:7524-7540) uses the named rows or `leaf_value_rule`; `struct_cell_write` handles it inside expressions (L:14922+) [read].

## 5. Loops

**How a written block site is read and lowered.**
- In the encoder, invariant clauses get `apply_invariant_closure` (`env.contract=false`, so `closure_marked` is never consulted, E:7401) [read].
- In lowering, `bsites = loop_block_atoms(s)` plus `owner_loop_sites` synthetic sites (L:24776-24779) [read].
- `resolve_blocks` (L:28142) turns each into a `WBlock`, "keyed on the CURRENT value" (L:2744) [read].
- For a local `n`: `b.var=n`, `b.p=var(n)` (L:28162-28184). It is merged only with an owning loop variable [read].
- The carrier clauses come from `wblock_invariants` (L:28536) [read].
- Rows:
  - entry: `wblock_rows(…,false)` (L:26336);
  - back edge: `wblock_rows(…,true)` (L:26799);
  - back-edge `forperm` leak row with `loop_token_exemption` (L:26831-26840; L:28087) [read].
- What it carries (record 0054 item 4): the token and its value, full liveness, every cell, the block facts, `flag ==> range` [read: the record].
- `requires` closure sites are entry-keyed automatic places (0054 item 2, "Loops") [read: the record].

**Closest existing tests.**
1. T/pred_loop_dispose.c: exactly the candidate program, written with user predicates `nodes` and `stack` [read].
2. T/pred_loop_nodes_dispose.c [read: header].
3. T/owning_field_loop_owner_replaced_written.c and owning_field_loop_owning_local_free.c, which free struct blocks through an owner each iteration [read].

**No test walks a linked structure without a predicate.** Every `->next` walk is in a `pred_*` test, `list_*` test or verifast port [read: grep].

## 6. `--strict-owner`, `not_invalidating`, `ref_to_uninit`

**`--strict-owner`** [read]:
- p4: `owner_target` admits an owning member address (E:21427-21436), used by `assignment_parts` (E:29090-29093) and initializer lists (E:28349-28352).
- p6: `owner_by_name` admits `s.q`, `p->q`, `(*pp)->q` (E:21440-21475); used in `free` (E:25654-25658) and `strict_owner_arguments` (E:21477-21492).
- Pin: T/negative/reject_strict_owner_non_owning_field.c.

**`not_invalidating`** [read]:
- Runs after `finish_atoms` ("closures of owning fields are counted", E:5959).
- `tie_not_invalidating` splices `E == old(E)` after the framing atom, closure sites included (E:6068-6072).

**`ref_to_uninit` on a field** [read]:
- Reader at E:34513+; flag set at E:34710-34713.
- The closure stops below a marked leaf (E:7174-7177); the site's mode is marked (L:8702-8722, `marked_field_site`); loop closures are skipped for a marked owner (L:27874).

## 7. Predicates meeting owners

**A predicate's parameter may not point to a structure with an `owning` member.**
- `judge_signature` (E:8626) rejects with `Diag::predicate`: "a block atom on a structure with a marked member `m` (`owning` or `ref_to_uninit`: M8)" (E:8732-8736) [read].
- `check.cpp`'s `predicate_pointee_ok` (C:1240-1262) does **not** refuse it: an owning link counts as a link [read].

**Predicate loops in a function with an owner** [read]:
- `predicate_loop_ok` (E:26444+) refuses a `requires` atom (E:26464-26470) and an invariant atom.
- `settle_predicate_loops_of` (E:26520, called E:31810) refuses an `owning` local or a struct local with an owning member (E:26524-26537).
- `settle_predicate_loops` (E:26566, run at the end of the run) refuses owning globals (E:26571-26606).
- The backstop is C:7684-7831: the owner rule at C:7814-7830, `requires` atoms at C:7739-7756, atom beside instance at C:1961-1966.

**`struct stack {OWNING node *head}` with a non-owning `node` and a user predicate `nodes`:**
- `nodes` is accepted [inferred from E:8721-8746].
- A predicate over `struct stack` is refused (marked member `head`) [read rule].
- `owns(*s)` or `owns_block(s)` closes only `s->head == NULL || owns_block(s->head)`, the first node [read mechanism].
- An instance beside that atom is refused (E:8109-8128) [read].
- A predicate loop in such a function is refused (the `requires` atom rule) [read].

## 8. What the driver does today on the candidate program

- The first rejection is `cerastes-unsupported_annotation` at the `CERASTES_OWNING` on `next` [read: E:34691-34700, format at src/backend/diagnostics.def:103-104].
- The message: "owning field `next` of `struct node` makes `struct node` own itself; recursive ownership is M4.5f4 (decision 0055 item 2) is not supported by "cerastes verify" (decision 0037)" [read].
- `struct node` becomes `!ok` and silent. `struct stack`'s `head` then fails silently, `struct stack` becomes `!ok` too, and the functions that use them get no further messages (E:34651-34665) [inferred].
- On `struct node` alone with `owns_block(n)` in a contract, the result is the same single message [inferred].
- If only the check were lifted, the encoder would overflow its stack in `close_leaf` while encoding the contract, before `check_program` could run [inferred].

## 9. Inventory

**Counts** [read: ls]:
- T/owning_field_*.c: 97, plus struct_owning_field.c:
  - 42 loops;
  - 21 contracts and closure;
  - 3 stores through a pointer;
  - 22 named leaves (locals, globals, statics);
  - 9 copies and values.
- T/negative: 137 files:
  - 20 `reject_*`;
  - 57 loops;
  - 60 others.
- Pinned false alarms: 4 (loop_chain_null_owner, loop_main_alias, loop_owner_replaced_alias, loop_struct_copy_int), plus tests/long/memory/negative/owning_field_loop_chain_cell_write_false_alarm.c.
- Elsewhere: tests/long 1+3, tests/vlibc 2+2.

**Best models for new tests:** pred_loop_dispose.c, list_push_pop_length.c, owning_field_lifecycle.c (the twin of both reject tests), owning_field_chain.c, owning_field_loop_chain.c, owning_field_loop_owner_replaced_written.c, tests/memory/verifast/stack.c.

**Docs** [read]:
- D/memory.adoc:
  - `#owning-fields` 2376-2516 (store 2407, "A structure in a variable" 2429, copies 2457, loops 2471-2510, values 2511);
  - `#marked-owning-fields` 2517-2587;
  - `#marked-pointees` 2588-2633;
  - `#p4417-owners` 2634-2676;
  - the not-yet bullet 2847-2852.
- D/annotations.adoc:523-545 (`#owning-members`; cycle at 537-538).
- D/error-messages.adoc:728-740 and 1156-1171.
- D/tutorial/lists.adoc says nothing about owning fields. Its sections are at lines 11, 44, 79, 118, 151, 195 and 227; "What is next" names the stack ports.

**Every mention of M4.5f4 or "own itself" outside `internal/`:** the ones you listed, plus memory.adoc:2389 ("as long as no structure owns itself") and annotations.adoc:537. Inside `internal/`: plan.md, status.md, handoff.md, notes/m4.5f.md, m8.md, README.md, references.md, questions.md, decisions/0070 (lines 15-16, 186), pending/m4.5f2 (partR-encode.md:34, partR-vir.md:13), .claude/plans/m4-5f2-recursive-predicates.md.

## 10. The lint (P)

| Rule | Lines | Size |
|---|---|---|
| Header comment on owner and leaf shapes | 3595-3620 | |
| `lint_owning_global_tags`: tags, `held_` assignments (`owner_assignment_ok` 3652, `guarded_update_*` 3679-3723), exemption terms, held comparisons | 4031-4213 | ~180 lines |
| `lint_exemption_ghosts`: the `exm_` chain | 3968-4030 | ~60 |
| `lint_leaf_carry`: `hp_` | 3818-3872 | ~55 |
| `lint_leaf_entry_snapshot`: `hsl_` | 3873-3967 | ~95 |
| `temp_entry_problem` | 3755-3797 | |
| `block_clause_problem`: closure-clause conjuncts, "pointers its closure reaches" | 9922-10005 | ~85 |
| `lint_marked_kept_rows` | 7164-7196 | |
| `lint_owner_loop_ghosts` | 3309-3344 | |

All [read].

## 11. Surprises

**Where the code contradicts record 0055.**
1. Record 0055 still names M4.5f2 as the home of recursive fields: the message text at item 2 (0055:90-91), item 11 (0055:357) and Consequences (0055:395). The code names M4.5f4 [read].
2. Item 7 says "one level of closure is carried" for a three-level chain, and names `*_false_alarm.c` pins. As built, loop closures go to any depth (L:27631-27666; record 0056 item 7), and those pin files no longer exist [read].
3. Covered atoms: the record says the closure is "dropped". The code adds it and lowers it to `true` [read].

**Possible bugs, inferred from the code (nothing was run).**
4. `close_source` has a `return` when it merges a written clause (E:7476-7494). That `return` drops the sibling covers of the same atom, and any clauses already collected for it. With two owning fields and one written clause, the other field's clause is silently missing [read code; consequence inferred].
5. A self-referential field that is both `owning` and `ref_to_uninit` would terminate in the encoder's closure (E:7175), but not in `exempt_owned_fields` or the loop `closure_leaf`, neither of which tests `ref_to_uninit` below the root [read].
6. `judge_signature` has no `check.cpp` backstop for an owning link (§7) [read].

**Rows that need a block's token at the top level** (a block folded inside an instance fails them, or makes them vacuous):
- `leaf_value_rule` (L:5485-5492), `global_owner_rows` (L:5380-5387), `owning_rows` (L:5639-5676);
- `block_rows`' `token_held`, used at calls (L:10240), returns (L:21706), `free` (dealloc, L:9326-9334), loop sites (L:28795), `fold` (L:10057);
- `holds_token` in `held_updates` (L:4309-4315, 4352, 4374, 4388, 4433): `held` turns false, so the owner rows pass vacuously;
- `forperm` leak rows (L:21427, 26836) and the `exm_`/exemption terms (top-level tokens only; `predicate_leak_rows` at L:21436 covers instances);
- `owner_alias_rows` (L:4626).

All [read].

**Feasibility, inferred.** In push, the store `n->next = s->head` fails the value rule whenever the rest of the list is folded. The dispose loop's function `requires` an atom on `s`, so today's predicate-loop rules would refuse the loop (E:26464-26470).
