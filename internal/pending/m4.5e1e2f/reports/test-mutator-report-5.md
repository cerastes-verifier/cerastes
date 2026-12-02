# test-mutator report 5 (Task 5: my share of the preflight, lane work at refs/tmp/e1e2f-j3q = b8c7c82c)

Lane work: HEAD b8c7c82cfc21bde9d2db4191bf7a21553008432f, `git status --short` empty (checked first and after the copy). No reship, no rebuild.
Window table (32 jobs; none of my commands carries a job count). Every command is
`. build/m4.5e1e2f/box.env && scripts/box_lane.sh run work <command>`, one at a time, driven by build/m4.5e1e2f/pre/run.sh
(23:56 to 00:12 UTC). Output files: build/m4.5e1e2f/pre/item<n>.out. Box load average during item 3: about 8 (1/5/15 min: 7.73, 8.25, 9.34 at 01:10 box clock).

| # | Command | Result | Time |
|---|---|---|---|
| 1 | `python3 scripts/run_tests.py --check-headers` | exit 0: `6824 of 6824 headers ok, 0 orphan golden files, 1 skipped` (the skip is tests/differential/verifast, as always) | 12 s |
| 2 | `python3 scripts/mutate.py --validate` | exit 0: `374 tests, 12864 mutants generated, 860 reviewed equivalents, 1433 in the safe-direction bucket if they survive (8 more files named by the list were generated too)` | 7 s |
| 3 | `python3 scripts/test_run_tests.py` | exit 0: `Ran 1287 tests in 956.421s`, `OK (skipped=1)` | 958 s (16 min) |
| 4 | `python3 scripts/run_tests.py --pr-base= --expect-passed 13 build/e1e2f-pre/vir` | exit 0: `13 passed, 0 failed, 0 skipped` | 17 s |

Item 4: the directory build/e1e2f-pre/vir in the lane holds exactly the 13 `e1e2w_*` cases (26 files: .vpr and .vpr.map, copied from
build/e1e2f-j3q/vir/; `ls | wc -l` = 26). The command is check.sh's "vir self-test" step's harness line
(`python3 scripts/run_tests.py --pr-base="$pr_base" --expect-passed "$vir_cases" build/vir-selftest`, line 116) with `$pr_base` empty, as in a full check
(CERASTES_CHECK_BASE unset), and 13 for `$vir_cases`. All 13 PASS: e1e2w_by_value_structure_pointer_leaf, _declared_ranges,
_declared_ranges_reversed, _defined_two_formals, _defined_two_formals_swapped, _defined_two_formals_wrong_claim_fail, _globals_mixed,
_no_entry_pointer_to_pointer, _result_and_formal, _static_local_and_global, _two_globals_a_then_b, _two_globals_b_then_a,
_two_globals_wrong_value_fail.

Note for the preflight's planning of the full check: item 3 alone is 16 minutes at this load (1287 tests). Nothing failed; nothing was edited.
Not run in this report: the six lint_two_types_* tests (already run, reports 3 and 4), format.sh, py_compile, the lint's self-tests (other roles').
