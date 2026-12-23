# lint-owner report 2 (M4.7 session 4, step 2: the lint for function-pointer cells)

**Outcome: the lint accepts cells and refuses every range or other fact about one. [R] It is clean on the newest self-test cells (st-c13, 39 files) and on the merged corpus (18625 files, 0 problems). One existing unit test is flipped (below). Nothing of mine is uncommitted outside my files; the orchestrator commits.**

## Rules (`scripts/lint_viper.py`)
1. **Fields** (`lint_fn_fields`): `v_fn_<n>_<c>: Int`, `d_fn_<n>_<c>: Bool`, `v_ptr_..fn_..: Ref`, `d_ptr_..: Bool`, `<n>` from 1; anything else refused. It replaces Part A's refusal of every `fn_` field.
2. **Leaf kind `fn`** (exact suffix). The sites that took an unknown suffix for an integer refuse a range: `_own_int_range`, `_std_type_range` (so `_block_type_range`), `_type_range_problem`, the heap views (no range line; an array leaf is refused), `program_start` (`== N` with N >= 0, or no value part).
3. **The value rule, one positive rule over every line** (`lint_fn_cells`): a `.v_fn_` read stands beside `==`/`!=`/`:=` (other side: a cell, a name, 0 or a positive number), as a `?:` arm, as a method's argument, or as the location of `acc`/`perm`. Everything else is refused: order, arithmetic, a function's argument, a condition, a bare value. No function, domain or user predicate holds one; no quantified `acc` over one (arrays: Part R).
4. **Variables** (`lint_fnptr_values`): cells are holders too, so a value loaded from a cell, passed through a call (a structure by value) or compared keeps the rule, on methods without a body as well; two suffixes in one flow are refused; a number that meets a dispatcher needs a branch.
5. **Node predicates** (`PL_`, which the encoder accepts over such a structure): a leaf with `acc(v)`, `acc(d)` and the flag, no range line, never read. Not the value clause (next commit).
- `lint_mutate.py`: classes `fn-cell-fact` (lower bound, upper bound, range under the flag, `!= -1`) and `fn-cell-literal` (`-1`).

## Tests
- `test_lint_viper.py`: `FnCellValueTests`, `FnCellFieldTests`, `FnCellSiteTests`, `FnCellUnitTests`, `FnCellFlowTests`. `test_lint_mutate.py`: `CellClassTests` (every mutant refused; an ablation shows that rule 3 is what refuses a fact on an assertion).
- `testdata/q76_cells/`: 8 `vir_*` units are the lowering's own text (equal to st-c13's). The others are **edited Viper**: stand-in C programs with the pointer as `unsigned long long`, emitted by `frozen/base1`, renamed and with that type's ranges taken out (`build/m4.7/s4/lint-owner/standin/`). `arrayed` must be refused.
- **Flipped test:** `FnptrMethodTests.test_a_cell_of_a_function_pointer_is_refused` (Part A: no cell built) is now `test_the_field_of_a_cell_of_a_function_pointer_has_its_type`: the four right fields lint clean, six wrong ones are refused. Please check this flip.

## Results (CERASTES_JOBS=1, no Silicon)
- [R] `test_lint_viper.py`, 6 shards: 2720 tests; the only failures were the 6 subtests of the flipped test. After the flip I reran `FnptrMethodTests` and the five `FnCell*` classes (70 tests, OK), not the whole suite. After the full run I changed that test and the lint's module docstring only.
- [R] `test_lint_mutate.py` 116 OK; `test_viper_tokens.py` 121 OK (1 skipped, as before); corpus `base1/st` + `base1/vpr` 0 problems.
- [R] `lint_mutate.py`, cell classes, on st-c13's 39 files: 1262 mutants, all refused at their line, 39 of 39 files clean.
- On st-c11 the lint refused 3 units (a `pf_..__wf` witness, base rule; `fnptr_cell_rule_c_apart`'s atoms, base rule). st-c13 is clean, so no action is left.

## What the lint cannot see
- **A range on a `__wf` method's ghost `hv_..` of a cell's value is accepted** [R: added `requires (0 <= hv_0_m0_pre) && (..)` to `vir_member_contract`, lint clean]. The lowering writes none (`no_range`); no operation on K has a definedness check that such a range could empty [I]. Closing it means typing ghosts from their names, which I did not build. Your call.
- A number is checked against a dispatcher's branches only where the value meets one; elsewhere any positive number passes.
- A variable of K that meets no cell and no dispatcher (Part A's limit).
- Rule (C)'s widening (743 (c)) has **no lint rule**: it is `vir.cpp`/`check.cpp`'s.
- The predicate's value clause (next commit) is not built; a user predicate over such a structure is refused.
