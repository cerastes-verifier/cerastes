# test-mutator-c report 1 (M4.7 session 3): the split of the slow test, and the mutation lane of question 736's and Part B's must-fail tests

## Outcome
**Done. No wrong program found, and no row that nobody needs.** 4 NEW (class, row shape) groups stay unkilled, each with a reason below; three of
them are on dispatcher rows. The slow test is split into three files. One twin pair was added for a dispatcher row that no test exercised.
`run_tests.py --check-headers`: 11525 of 11525 ok, 0 orphan goldens [R].

## Dispatcher rows first
- **NEW, `function_type_error.c` V62** (`assert-dropped`, the conversion's postcondition row): equivalent in this twin. The implementer's
  precondition row at the same conversion fails first and is assumed after that, and `r == (x < 10)` then cannot break `keep_if`'s `ensures`.
  The row family is killed elsewhere (`function-type:postcondition` mutants, 18 `assert-dropped`). [R counts; I implication]
- **NEW, `fnptr_ct_forall_impl_needs_positive.c` V178** (`bound-widened`, 2 mutants; `guard-true`, 1: the dispatcher's `forall` precondition row):
  the row itself is exercised (`assert-dropped` loses the expected error [R]). The three survivors make the row **stronger** (they widen or drop a
  guard, a premise), so no wrong program can pass through them, and a must-fail test cannot see a stronger row. [I]
- **A row nothing tested, now tested (not a NEW group):** no test in the tree expected `function-type:uninitialized` [R: grep of the expect lines].
  It is reachable and the verifier reports it (an implementer marked `ref_to_uninit` behind a type that returns `owns_block`), so there is no hole.
  New pair `tests/memory/fnptr_ct_result_values.c` and `negative/fnptr_ct_result_values_unwritten.c` (L38); dropping that row's `assert` loses the
  error [R, `slices/05.jsonl`].
- The trusted method's clauses got no mutant (no `clause-dropped` row in any slice [R]): no expected error of these tests maps to them. The lint
  and `check.cpp` compare them with the dispatcher's. [I]
- Older-shaped survivors on dispatcher and call rows remain (M4.8's list), mostly several rows of one atom behind one expected error. Every
  `function-type:<row>` category that has a test now has at least one killed mutant (permission, postcondition, precondition, leak, uninitialized). [R]

## Counts [R]
| | tests | valid mutants | survivors | killed | invalid |
|---|---|---|---|---|---|
| the lane | 42 | 425 | 287 | 138 | 1 (`fnptr_ct_impl_no_block.c` V75 `conjunct-dropped`, unmapped) |
| the added twin | 1 | 14 | 13 | 1 | 1 (V96 `conjunct-dropped`, unmapped) |
- The lane: 150 groups, 101 unkilled: **4 NEW**, 97 old. The added twin: 0 NEW. No base differs.
- The list: every `expect: error` file added since `8d1a8f55` (re-checked at the end). The 37 `rejected` and 2 `frontend-error` tests have no rows.
- "Old" is against a regeneration of the tests of `8d1a8f55` with `frozen/head` (13376 files, 0 missing). Binaries of the lane: `frozen/b1` (its
  `src` and `include` equal W's at the start of the lane).

## The fourth NEW group
- `fnptr_ct_values_needs_more.c` V73 (`bound-widened`): the row is the test's own wrong `check` (`x < 50`), not an encoding rule; `x < 51` is
  still false for the values the type allows.
The four groups are V62, the two V178 groups (one per class) and this one.

## Step 0: the split [R]
- `fnptr_ct_static_not_handed.c` (now the `static` pointer, `cell_fn`), new `..._owning.c` (`buf_fn`), new `..._nested.c` (`pair_fn`), new twins
  `negative/..._owning_stale.c` (L29) and `..._nested_stale.c` (L30); the old `..._stale.c` is unchanged.
- Through `run_tests.py` on `frozen/b1` (both modes per file, native-ok included, beside 4 mutation runs): `not_handed` 35 s, `_owning` 66 s,
  `_nested` 29 s, `_stale` 22 s, `_owning_stale` 58 s, `_nested_stale` 28 s. All passed, all under 120 s. One run alone: 6 to 27 s. The original
  took 187 s here for one c23 run (beside 5 other runs of mine).
- **What is no longer in one unit:** a `static` of one type beside another type's method (the cross pairs, all accepted before). Each `static`
  keeps the method of its own type, which is what the old `Pins:` line names. Keeping all three `static` locals in each file took 75 to 176 s a
  run (under 4 parallel runs), so I did not.

## The advisor's additions
1. `tests/memory/negative/fnptr_ct_reject_merged_spelled.cpp`: both cases (`word`/`const word`, and `extern "C"`), refused at L17 and L41
   (`cerastes-unsupported_declaration`); passes through `run_tests.py` on `frozen/b1`.
2. Times above. **For lint-owner-b:** Viper of the split files is in `build/m4.7/s3/test-mutator-c/split-vpr/` (12 files, `frozen/b1`), and of the
   added pair in `test-mutator-c/vpr-added/` (4 files). I linted nothing.

## Also
- No-Silicon hook: the split (12 of 12 written), the added pair (4 of 4), the merged pins (both refused as expected). The new positive and the
  three new twins of the split and pair compile with gcc-16 and clang-21 `-Wall -Wextra -Werror`, C23 and C++20.
- A safety check blocked one `rm` of mine that used shell variables (nothing ran); I redid it with literal paths, as its message suggests. I had
  copied tests into `audit-b-wt` for the harness runs: they are restored (`git status` of its `tests/` clean); its `build/vpr/` from those runs stays.
- Not run: the lint, `test_run_tests.py`, `build_docs.sh`, `check.sh`. No process of mine is left.
- Data: `build/m4.7/s3/test-mutator-c/` (`slices/*.jsonl`, `mutate-owed.md`, `mutate-added.md`, `where.py`).
