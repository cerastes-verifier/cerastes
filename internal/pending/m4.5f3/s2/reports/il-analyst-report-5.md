# il-analyst report 5 (M4.5f3 session 2): one expectation corrected; cerastes itself unchanged

Outcome: only `src/viper/selftest_cases62.inc` changed. `seqb_pair_alias_fails_at_the_pair_row` now expects ONE error (`// expect: error assert:assertion.false @ L96` in its
emitted .vpr: the header is one line shorter, so L97 became L96), corrected after its first run (question 160): both conjuncts of the combined row fail in that state, but Silicon
reports one raw error at the one line (run 3, b3: "missing error ... @ L97" when two were expected). The reason is written beside the expectation in the case and its description now says "(both of its conjuncts do; Silicon reports one error at its line)", "two checks in the map".
- `build/cerastes` is still **c4c6acb656cd** (and `cerastes-fe` 8464cc95eb7d): cerastes itself does not change. New `build/cerastes-vir-selftest` sha **bf4b70ee9c47** (built with flock).
- VIR self-test (`il-analyst/st6`): 4384 lowering / 1086 rejection cases, 0 problems; `diff -rq base/selftest st6` shows only `Only in ...st6: seqb_*` (old outputs identical); `diff -rq st5 st6`: only that case's .vpr and .vpr.map differ.
- `scripts/format.sh --check`: 119 files conform. Not run: Silicon, run_tests.py. Nothing running.
