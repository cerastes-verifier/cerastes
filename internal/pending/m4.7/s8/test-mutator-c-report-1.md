# test-mutator-c report 1: Part 1 (Audit Q3, should-fix 3, and the owed vacuity probe)

Outcome: done. 11 new test files in S/test-mutator/Q3/tests/memory, all as expected on S/frozen/cq3 (checkout S/tmb-cq3):
`run_tests.py -v -j 4`: 38 passed, 0 failed, native-ok runs clang 6, GCC 6 [R, S/test-mutator-c/part1.log, 20 s wall].
Lint over their Viper (W/scripts/lint_viper.py, the working tree's, --jobs 1): 14 files clean [R].
Vacuity probes: every `CERASTES_CHECK(1 == 2)` fails as `error check` at its own line, both modes [R, S/test-mutator-c/out/*_probe*].
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8. All modes are c23, c++20. Seconds are one verify, c23 / c++20 [R, S/test-mutator-c/times.txt, 4 at a time].

| file (all `fnptr_pred_getter_cb_` + name + `.c`) | expectation | s |
|---|---|---|
| (a) arms | verified, native-ok | 4.8 / 4.9 |
| negative/arms_wrong | error check @ L57 | 5.1 / 5.3 |
| negative/reject_arm_type (k5) | rejected cerastes-unsupported_expression @ L30 | 0.1 / 0.2 |
| negative/reject_arm_type_first (k6) | rejected cerastes-unsupported_expression @ L30 | 0.1 / 0.2 |
| negative/reject_arm_type_null (k7) | rejected cerastes-unsupported_expression @ L29 | 0.1 / 0.2 |
| (b) static_local | verified, native-ok | 4.4 / 4.5 |
| negative/static_local_escapes (b28) | error check @ L37 | 5.0 / 5.3 |
| no_recursion | verified, native-ok | 4.3 / 4.6 |
| negative/no_recursion_strong | error postcondition @ L46 | 4.7 / 4.7 |
| negative/reject_recursion (n1b) | rejected cerastes-function_pointer_recursion @ L36 | 0.2 / 0.3 |
| (c) negative/nullable_unguarded (d7) | error null-dereference @ L26 | 5.1 / 5.6 |

Vacuity of `fnptr_pred_getter_cb_is_null.c` (not seen by the audit): the file verifies (4.0 / 4.3 s); the probe in `look` fails at its line, both modes [R]. Not vacuous.
Probes in arms (end of main), static_local (counted, main) and no_recursion (call_it, loop): all fail [R].

Notes:
- Three positives are more than asked: each new `rejected` or `error` needed a positive to be its twin, and a positive under tests/memory needs an `error` twin (hence arms_wrong and no_recursion_strong) [R, the runner said so].
- Each (b) pair differs in one token: the function the getter compares with (`plain` to `counted`; `zero` to `loop`).
- The recursion refusal is reported at the converting comparison in the getter (L36), not at the call through the member; its message names `call_it`, `loop` and "converted to that type here" [R].
- For the page sentence of Audit Q3 note 4 ("write the getter `static` too"): a `static` getter used only in annotations is `-Werror=unused-function` under clang-21 (not GCC 16), because `CERASTES_PURE` is `inline`; static_local writes `[[maybe_unused]] CERASTES_PURE static` [R, clang-21 on a two-function file; include/cerastes.h].
- Existing drafts and DELETE.txt are unchanged. No tree file edited; nothing under tests/ of W. S/tmb-cq3/tests/memory got copies of the 11 files (and of the nullable and is_null drafts). No process left [R, ps].

Part 2 (question 841) is not started; the coordinator's message released it, to begin after this hand-back.
