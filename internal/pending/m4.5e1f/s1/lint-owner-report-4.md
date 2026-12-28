# lint-owner report 4 (M4.5e1f s1): Part D's lint, record 0081 item 7 (4)

Built in S/d2-wt/scripts (W/scripts untouched). S = W/build/m4.5e1f/s1; work files S/lint-owner/d2/. Files: lint_viper.py, lint_mutate.py, test_lint_viper.py, test_lint_mutate.py,
testdata/orderd/ (new: README.md, element.c/.vpr/.map, ranges.vpr/.map, two_calls.vpr/.map; `git add -N` in d2-wt); S/tools/lint_battery.py (LINT_TREE, orderd rows; copy before: d2/lint_battery.before.py).

## The rule
- `_offset_owned_leaf_ranges`: a range is read as order D only if the callee's `requires` holds, for that (formal, K, N), a permission row WITHOUT an amount over a leaf (`loc(member(..), ..)`, or with
  inner binders). Every other range is a cell range or a read one.
- `lint_offset_calls`, order D range: the group starts at the first row of the contiguous run of owned rows over the base (bare or in `if (..) {` `}`) right above the shape row. No owned row of (A,T,N)
  outside that run (behind the shape row, above the run); the base is not assigned from the run to the call; the offset and sum-form readers start at the run.
- Every other range: no owned marked row over the base in front of the shape row.
- "Base, offset, count assigned before that line": an assignment ends the run, so the rows above it are outside and refused. The existing T/N test (before the shape row) is unchanged.
- "This call's rows" begin behind the last call before the SHAPE ROW, not before the call: the calls of one full expression stand behind all their rows (found by the battery, 22 clean mutants on
  e2c3b5_seq_struct_two_calls_*; fixture two_calls + test).
- lint_mutate: class `orderd-row-behind-shape` (ORDERD_CLASSES by prefix, outside every slice); the call classes mutate from the run's first row (`_rows_in_front`).

## A fixture that must change (NOT changed: your word needed)
testdata/part_c/e2c3b2_struct_sep_ranges_ok.vpr(.map): the only testdata file with an owned structure range at an offset in the old order. With the new lint 2 tests fail on it, nothing else:
PartCCallTests.test_the_real_call_fixtures_are_clean(name=struct_sep_ranges) and .test_listed_admission_the_length_facts_of_a_structure_shape_row_are_not_read.
Proposed: replace both files by the Part D self-test's (copies: testdata/orderd/ranges.vpr/.map; the same 8 rows moved, map lines moved along; no other line differs). Verified on a copy (d2/alt): see Checks.
(CallClassTests passes with either: its run mutates only files that lint clean.)

## Found, not changed (before order D, in W and base alike)
A guarded range at an offset passed to a call (`c ? owns_range(p + 1, n) : true`, d2/probes/guarded.c) is refused by `lint_offset_calls`: its shape row is `g ==> (..)`, which the pattern does not take.
Fail closed; no test has the shape. So the `if (..) {` form of the run has no emitted example the whole lint accepts (unit test only). Rows-type bases (`int (*m)[3]`, `m + 1`) are rejected by the front end.

## Checks (CERASTES_JOBS=1; 2026-12-27Z)
| check | result | log (S/lint-owner/d2/) |
|---|---|---|
| test_lint_viper.py whole, d2-wt | 3205 run, 2 failures: exactly the two of the fixture above | test_lint_viper.log |
| test_viper_tokens.py whole, d2-wt | 126 OK, 1 skipped (before the floor fix in lint_offset_calls, which it does not read) | tok.log |
| test_lint_mutate.py CallClassTests, OrderDClassTests, LeastClassTests | 10 OK, with the old fixture and with the replacement | mutate-classes-old.log, mutate-classes.log |
| PartCCall/StructShape/StructAmount/KGrammar with the replaced fixture (copy d2/alt) | 37 OK | alt-partc.log |
| lint over the Part D self-test's files | 5555 clean | lint-st-d.log |
| battery, 109 files (self-test's offset calls, testdata/orderd, the 8 C tests of d2-wt at an offset over structures) | 97 controls clean, 2458 mutants, 0 clean (12 files skipped: no statement, group or map) | battery-orderd.log |
| weakenings of the new reading (d2/weaken_d.py, 18) | all killed | weak-all.log |

Also: test_lint_mutate.py whole on W (Part A, Commit 1): 182 OK, exit 0, 02:26:36Z to 03:05:41Z (S/lint-owner/test_lint_mutate-fix3.log).
The whole test_lint_mutate.py of Part D: not run (after Commit 1, as you said). Counsel calls: 0.
