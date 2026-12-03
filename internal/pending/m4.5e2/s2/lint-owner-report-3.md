# lint-owner report 3 (M4.5e2 session 2, Task 3: Part X's admissions pinned as tests), 2026-12-03

No change to `scripts/lint_viper.py` (md5 aa1469078ea236105ae3cf3144f5f195, ran in the worktree and in lane lint). Files changed: `scripts/test_lint_viper.py` (class `PartXRowTests`, +181 lines)
and new `scripts/testdata/part_x/` (4 real files with their maps, all text of the VIR self-test of refs/tmp/e2-il25, copied unedited from lane lint `build/e2s2-lintref/x3`):
`e2x_pass_first_element_ok` (a plain call row), `e2x_return_first_element_ok` (a plain return row, subject `res`), `e2x_pass_matrix_member_ok` (the quantified row, two bindings),
`e1e2d_heap_array_member` (a plain row of a unit that allocates a structure with an array member).

## The tests (8; ran on the workstation 0.6 s, then in lane lint)
1. `test_the_real_fixtures_are_clean_and_hold_the_rows`: the 3 `e2x_*` files lint clean; the row counts (1, 1, 2); each quantified row is on the line after `b__<n> := loc(block_of(v_v__0), offset_of(v_v__0) + 0|1)` and the declarations are `var b__0: Ref`, `var b__1: Ref`.
2. `test_every_row_needs_its_map_entry` (refusing twin): each row's map entry dropped gives exactly one problem, "has no entry in the position map", at the row's line.
3. `test_a_formula_mutant_of_the_quantified_row_is_refused` (refusing twin, 8 subtests): null test flipped, strict upper bound, dropped lower bound, false guard, `true ||` conclusion, wrong row count, wrong range, wrong column count: each refused.
4. `test_a_changed_length_count_in_a_plain_row_is_refused` (refusing twin): on real `e1e2d_heap_array_member`, `len(member(p, 0)) == 9` is refused ("no allocation of the unit states 9 elements for a member 0"). Finding while writing it: this rule fires only in a unit that allocates a structure with an array member; the `e2x_*` units allocate none (so the count of their rows is NOT read: pinned as the next admission).
5. `test_listed_admission_a_changed_length_count_is_not_read_in_a_unit_that_allocates_no_array_member`.
6. `test_listed_admission_a_plain_row_missing_altogether_is_not_noticed`: a plain call row and a plain return row replaced by a comment (map entry dropped), by `assert true`, and moved one line: all clean.
7. `test_listed_admission_a_quantified_row_over_a_different_local_is_not_noticed`: the row about `b__0` rewritten about `b__1`: clean.
8. `test_listed_admission_a_dropped_or_reassigned_binding_is_not_noticed`: assignment dropped, right-hand side `null`, `b__0 := null` between the binding and its row, binding moved after its row: all clean.
Each admission's docstring says what is not noticed and that Silicon's own check of the callee's precondition (the function's postcondition) still asserts the same formula, and that S9 turns the test into a refusal.

## Proof (ran)
- Snapshot `refs/tmp/e2-lint20` (`box_lane.sh snap e2-lint20 refs/tmp/e2-il25 -- scripts/test_lint_viper.py scripts/testdata/part_x`, TMPDIR=$PWD/build/m4.5e2/tmp; parent e2-il25 = 5bf1cbf4; the diff against it is exactly those 9 files, 954 insertions), shipped to lane lint (HEAD 1681101a51..., `git status --short` empty, lint_viper.py md5 as above).
- `python3 scripts/test_lint_viper.py` in lane lint (6-job lane, 147 s): **1,498 tests OK. Before: 1,490** (session 1's count, and the count Part W closed with at base). Difference: the 8 new tests.
- `PartXRowTests` alone in lane lint, verbose: 8 tests OK.
- Not run: `test_lint_mutate.py`, `test_lintcmp.py` (no change to what they read).

## State
Waiting for the path of the flipped regeneration (edg-backend's `build/e2s2-x25/regen` in lane work). Lane lint is now at e2-lint20 (detached, a snapshot of e2-il25 plus these files), git status empty; lane copies under `build/e2s2-lintref/` (base, ref.*, x3, x3c, xb, scratch tools) stay. Tokens: about 230,000 (estimate).
