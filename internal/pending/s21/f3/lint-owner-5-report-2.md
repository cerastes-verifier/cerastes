# lint-owner-5, report 2: the three `abp_` changes are in, tested and measured

## Outcome
Done. The three `owning_field_loop_root_array` shapes lint with 0 findings. Files copied to `lint-2L` (SHA256SUMS renewed).

## The three changes
- (a) `abp := <owning local's member>` before the loop, under the loop's own tie antecedent `.. && E != null`, the cell held under `v != null`.
- (b) the retake `u := G`, `t := E`, `if (u && t != null) { abp := t }`. Tightened by me: for an owning local's member the whole guard is required
  wherever the retake stands (before, a retake inside a nested loop accepted `!(E == null)` alone).
- (c) `held_flag_guard`: a row guard may hold `loc(member(v, k), 0).d_ptr_X` (v a `Ref` local) only where the same guard null-tests that cell's
  `v_ptr_X` and the row's loop holds the cell under `v != null`. Passed as `held_flags=False` to the two row functions from
  `lint_quantified_rows`. Like the null tests it builds on, it covers structure-pointer fields only (`v_ptr_struct_N_*`).

## Lines touched in lint_viper.py, base 6a648313a2 numbers
| function (base lines) | what |
|---|---|
| new, after base 4231 (now 4232-4308) | `ABP_LOCAL_RE`, `_abp_loop_ties`, `_abp_local_problem`, `HELD_FLAG_RE`, `_null_tested_load`, `held_flag_guard` |
| `lint_abp_ghosts` 4232-4285 | insertions after 4241, 4250, 4263, 4277; line 4285 replaced |
| `range_atom_row_problem` 16813-16892 | 16814 (signature), 16829 (condition) |
| `carrier_row_problem` 22564-22580 | 22565 (signature), 22570 (docstring), 22571 (condition) |
| `lint_quantified_rows` 23566-24062 | 23940 (range-atom call), 23989 (carrier call, now 2 lines) |

**For the join:** the plan's table lists "23566" in S20's column, which is the first line of `lint_quantified_rows`.
Unchanged: `_guard_has_only_null_tests` (16222-16228), `index_row_problem` (14606-14695).
`lint_mutate.py`: 15 class names, `ABL_CLASSES`, `abl_mutants` (before `_HD_ASSIGN`), one dispatch in `generate`.
Tests: `HELD_FLAG_VPR` + `OwningBlockGhostTests`, `OwningBlockGhostClassTests`, appended. No existing assertion or fixture changed.

## Could a mistake in the emitted text now pass and make a wrong program verify?
- (a) No: the ghost is taken only under the antecedent of the tie `G ==> E == abp`, which Silicon proves at entry and back edge; a missing or
  weaker tie is refused, so a wrong value is a failed proof.
- (b) No: same tie. A missing retake where the loop has no `lpb_`, or `u`/`t` assigned after the retake, is not seen by the lint and fails that proof.
- (c) Not that I can find, but it is the weakest: the flag makes a guard false more often. A carried row then carries less (the body lacks the
  permission); an `assert` row is then skipped, only where that pointer was never written. The lint does not check that such a skipped row had
  nothing to check, nor that its guard is an invariant's.

## Measured
| what | how | result |
|---|---|---|
| root_array c23, c++20 | `lint_vpr` | 5 findings each before (c), 0 after |
| all `p4/vpr` files with a ghost (352) + self-test files with one (76) | `lint-owner-5/corpus.sh`, 6 jobs | 428 files, 0 findings |
| mutants, fixture | `lint-owner-5/mut.py fixture` | 27, 0 survivors |
| mutants, 6 emitted root_array files (positive, leak, use) | `mut.py <files>` | 37 each, 222, 0 survivors |
| loop owners', `abp_` and row-function classes, one at a time | `classes.sh`, `CERASTES_JOBS=1` | 33 classes, 402 tests, all OK |
| each of 5 conditions of `held_flag_guard` removed | `ablate.py` | each fails a test |
| the older condition of (b) put back | by hand | the nested-loop case fails |
| `index_row_problem` with a flag in its guard | unit test | refused; accepted with the null test alone |

The mutants cover: another pointer in the ghost, guard without the null test or the held test, weaker retake guard, retake missing, tie missing or
under `false`, held invariant missing or under `false`, flag of another member or local, value cell in its place, null test gone or of another cell.

## Not run
The two whole suites, `check.sh`, `run_tests.py`, Silicon; the 19747 `p4/vpr` files without a ghost (last run by lint-owner-4: 0 findings).
No counsel call. Nothing of mine is running.
