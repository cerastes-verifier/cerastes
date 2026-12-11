# test-mutator #3 (Part P), report 2, 2026-12-11

**Outcome: all 14 files pass on the first run, no mismatch, no expectation touched.** `run_tests.py -j 5` over
tests/memory/verifast/reverse.c, sum_full.c and the 12 twins (tests/memory/negative/reverse_*.c, sum_full_*.c):
"40 passed, 0 failed, 0 skipped, native-ok runs: clang 4, GCC 4" [R: build/m4.5f3/s2/test-mutator-p/run1.out]. Both
ports verify in C23 and C++20 and compile natively with clang and GCC; all 12 twins fail with exactly the pre-registered
error at the pre-registered line in both modes (harness: errors exactly as expected).

- Time: started 2026-12-11 03:03:09 UTC, ended 03:06:05 UTC (about 3 minutes, 28 verifier runs; `build/vpr: run
  20261211T030309Z-b109d38e, 28 files expected`) [R].
- Before: `ps` showed no other `run_tests.py` (only a `lint_viper.py` on b2/vpr) and no `cerastes verify`; after: another
  agent's `cerastes verify` processes were running (5), none mine; my runner had exited (exit 0).
- Build: `build/cerastes` sha256 c4c6acb656cd... = `frozen/b3/cerastes`, `build/cerastes-fe` 8464cc95eb7d... =
  `frozen/b3/cerastes-fe`, identical before the run and (`build/cerastes`) after [R: sha256sum].
- "Could not resolve expression": 0 lines in the run's output (`grep -ci "could not resolve" run1.out` = 0) [R]. The harness
  prints only PASS lines for a passing run, so Silicon warnings of a passing test are not shown by it [I]; I did not run
  `cerastes verify` by hand beyond this one runner.
- Mismatches: none, so no test mistake to correct and no tool finding. The UNSURE items of report 1 all resolved in the
  pre-registered direction: `stack_dispose`'s `check(head == NULL)` is provable from `stack_values(s) == empty` (the
  ports verify), `reverse_dispose_nonempty` fails once at that check, `sum_full_seq_sum_no_len_guard` gives exactly one
  `overflow` at the return, `reverse_measure_grows` gives one `termination`, the `main` twins give one error each (Silicon
  carries on after the failed check/call without a second error), `reverse_push_wrong_value` draws no warning, and the
  reverse.c loop's counted pair (item 10, now one assertion) verifies. The written steps' spelling (`_concat(_of, _empty)`),
  `nodes_get_sum` in VeriFast's `tailSum` form and `reverse.c`'s `main` without steps all verify as written, so none of the
  fallbacks in report 1 is needed.
- The harness wrote its Viper to build/vpr (the run's directory), not to my scratch.
- Files changed since report 1: none. Processes started: none left running.
