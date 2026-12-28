# il-analyst-l-b report 1 (S15 session 4): Part S in the lowering

## Outcome
[R] Built and probed. `src/vir/lower.cpp`: the placeholder is replaced by the two rows; no new Viper row, no changed condition. No `inhale`, axiom or trusted row.
- `StrResult` -> `true`.
- `StrRest` -> `ghost(s) - (offset_of(r) - offset_of(s))`, `ghost(s)` = what `cerastes_strlen(s)` is there (own `sl_`, or the call's temporary). A total Viper term, no obligation of its own (check.cpp places it behind the atom, so under its chain's guard it is in `[0, ghost(s)]`).
- New helper `Lowerer::ghost_length` (the body of the old `case StrLen`, moved): `StrLen` and `StrRest` share it.
- A tied local takes its root's rows: no lowering code. [R] `probe b.c`: literal root `str_fz_schar(.., offset_of(LIT_1()) + 4)`, `const` array root `.. , 4)`, local array `offset_of(v_buf__1) + 4`, chain `q = p`; own string parameter `offset_of(p_s) + sl_s - offset_of(t)` (probe a.c).

## Probes [R]
- a.c (callee bodiless `find`, bodyful `tail` with `cerastes_strlen(r) == 0`, caller `rest` with `strlen(p)`): Silicon verified, 7 s (`il-analyst-l-b/out/a.vpr`).
- b.c (three tied roots): verified, 16 s.
- The `find` postcondition prints `(sl - (offset_of(res) - offset_of(p))) <= sl` under `res == null || (.. && true && ..)`.
- Found on the way, pre-existing behaviour (not StrRest): `cerastes_strlen(s) - (r - s)` in an `ensures` draws the `ptrdiff_t` overflow obligation of record 0065 item 7 on `r - s` in the `__wf`, which fails; a page must not write that form.

## No existing program changes [R]
394 test files naming `cerastes_string`/`cerastes_owns_string`/`cerastes_strlen` regenerated through the hook with the current tree: 1148 files (`.vpr` and `.map`) byte-identical to `$S/base/vpr`, 0 differ, 0 missing.

## Readers of a contract's expression in lower.cpp (both new nodes have only leaf children: `Result`, `Formal`) [R: read in code]
- `lower_node`: the two rows above. Framing: no heap read (`Result`, `Formal`: no load); no snapshot, no framing row.
- `old`: check_program refuses both under `old`, so `old_value_node`/`Old` never meet them.
- Reads collection (`collect_derived`, `fq_collect`/`fq_mentions`, `has_range_atom`, `has_forall`, `has_apply`, `getter_apps`, `mem_scan`/`touches_cells`, `collect_global_uses_expr`): look for atoms, loads, quantifiers, applications or globals; leaves have none. The walkers that record mentions of `s`, the result or `cerastes_strlen(s)` see them already from the two orderings required left of the atom.
- Dispatchers and pure functions: check_program refuses both kinds there (`fn_dispatch`, `fn_ext`, `pure`, lemma, predicate, entry).
- `__wf`: the clause is lowered with obligations; neither kind draws one. `postconditions`: the clause is asserted whole, `StrResult` as `true`.
- `always_true` (`CMode::Call`/`Ret`, functions with atoms): `true && x` folds to `x` as for an atom.
- Kind-switch defaults (`same_site_tree` -> unequal, so `closure_shape` does not recognize a block site guarded by `cerastes_strlen(r)`; `unfold_condition` -> nullptr; `same_place_tree`/`same_row_root`/`root_key_of` are over place roots): each fails closed; `same_site_tree` already has no `StrLen` case.
- `closed_expr` (prologue): a `StrResult` recurses into `Result` and is an internal error, as any result there.

## Counsel
No calls.

## Not run
`run_tests.py`, lint, self-tests (next: selftest_cases112 with the S cases). Part S's negative forms are il-analyst-v-b's and test-mutator's.
