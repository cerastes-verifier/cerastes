# test-mutator-m report 4 (the run on frozen/m)

**Outcome.** All 58 new `main_args_*` tests (13 positives, 45 in negative/) and the 3 S61 (e) fixtures PASS on frozen/m after 5 first-run source corrections (below), none an encoder finding.
Wrapper: `$S/test-mutator-m/rt.py` (copy of env.sh with CERASTES_VERIFY/CERASTES_FE -> `$S/frozen/m/`, `run_tests.ENV_SH` set, `main`; env `env-m.sh`), `-j 4`, one runner.
- Run 1 (57 files, 160 runs incl. 48 native): `150 passed, 10 failed`, 3 m 15 s wall [R: `$S/test-mutator-m/run1.out`]. The 10 = the 5 files below, both modes.
- Run 2 (those 5 + the new predicate-loop pin, 20 runs): `20 passed, 0 failed`, 32 s [R: run2.out]. Every other file passed in run 1 unchanged.
- The 3 fixtures: `3 passed` [R]. `--check-headers` on the 61 files (58 tests + 3 fixtures): `61 of 61 headers ok` [R].
- **Times**: each verifying run timed alone at `-j 4` (80 runs, `$S/test-mutator-m/times.txt`): slowest 18.2 s (`main_args_pass_plus_one.c` c23); **none over 60 s**; total 902 s of runs.
  No test at exit 3 / timeout; the expectations were all met by the first run except the five below.

## First-run corrections (question 160), none changes an `expect:` line; each reason is in the file's header (`FIRST-RUN CORRECTION`)
1. main_args_globals.c and negative/main_args_globals_wrong.c: EDG warning #550 (`total` set but never used) is a front-end diagnostic and fails a verify test; the result now reads `total` (`return (g - 7) + (total != argc);`). Expect lines and lines of the marked statement unchanged.
2. negative/main_args_cmp_heap.c, main_args_cmp_local.c, main_args_cmp_plus_one.c: my result `same + argc - argc` overflowed (`overflow` at the return, a second error); now `return same;`. The pointer-comparison expectation (the one cause) was met in run 1.
All other pre-registered verdicts held as written, including the predictions: unnamed parameters, `argv++` and its unguarded twin, the global reload and its twin (`lifetime`), `reads_range` pass-through, `register`, `offset_zero`/`offset_one`, the use-after-free/scope `lifetime`s, the four `pointer-comparison`s, both `invalid-free`s, the char store (`out-of-bounds` + `permission`), and all 25 rejected pins (the ensures-names-argv tag `unsupported_annotation` as edg-backend-m's report 2 says).

## New pin (item 2)
negative/main_args_reject_predicate_loop.c: a loop with an `unfold` in `main(int argc, char **argv)`; probed on frozen/m first: `#cerastes-unsupported_statement` at the `while` line (both modes), registered `rejected cerastes-unsupported_statement @ L35`, home M8 (the synthetic range counts as a permission atom, record 0071 item 11). Passes.

## Fixtures (item 3), regenerated with `scripts/regen_vpr.py --cerastes frozen/m/cerastes` (c23), headers as the s61_a_* ones plus a Part M line:
- tests/viper-smoke/memory/s61_e_main_argvlive.vpr <- tests/memory/main_args_count.c: verified.
- s61_e_main_argvlive_vacuity_fail.vpr <- negative/main_args_count_vacuity.c: `error assert:assertion.false @ L103` (the `assert false` of `check(false)`).
- s61_e_main_argvlive_read_fail.vpr <- negative/main_args_local_read_chars.c: `@ L135` (the bound row) and `@ L136` (the cell permission): the two rows the C test registers as out-of-bounds + permission.
(The other two fixtures are the mutation lane's, as agreed.) Their text embeds frozen/m's output: a later change to the lowering must regenerate them (a golden-like file: invariant 1 applies).

## Files
New: 58 tests under tests/memory and tests/memory/negative (generator `$S/test-mutator-m/gen.py`), 3 files in tests/viper-smoke/memory. Edited earlier: scripts/test_run_tests.py (CI patch, report 2).
Processes: none left (checked). Next: item 5, the viper_mutate.py lane (report 5).
