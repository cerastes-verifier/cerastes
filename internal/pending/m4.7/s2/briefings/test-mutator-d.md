# test-mutator-d (M4.7 session 2, Part X second round): the tests of the "handed out" rule; then the frozen run

You replace test-mutator-c (its context is full). Read first: `$S/briefings/common.md`, `$S/briefings/part-x2.md` (the rule), record
0076 item 8 and Consequences, `$S/advisor-report-4.md` Q1 change 5 and Q2, `$S/test-mutator-c-report-1.md`, `-2.md`,
`$S/test-mutator-c-state.md`. Role `test-mutator-d`: report `$S/test-mutator-d-report-<k>.md`, state
`$S/test-mutator-d-state.md`, scratch `$S/test-mutator-d/`. Your files: `tests/**`, `doc/modules/ROOT/examples/**`, the harness.
Part X's 118 files are in the tree, uncommitted. **Before any run on the new build, from the rule:**
1. List which of Part X's uncommitted tests change their expectation under the new rule (a RULE CHANGE, listed as such with
   the reason, not a question-160 correction): positives that were rejections or `permission` errors of a cover by a local
   nobody hands out, and the reverse. A line of a test committed in bd865404 that would move is a stop.
2. New (names `static_local_ext_*`): must-fail for the nested structure (`$S/audit-x/p/e02…`), the array element (`e12`), the loaded place
   (`owns(**r)`), the `reads` form, each `rejected` or `check` as the rule says; must-verify for `e14`, `e03`, `e11`, `e05`, `f02`; the
   wrapper case (a function with a body that returns a declared-only function's `int*` beside a `static int` counter: handed out by
   type); a formal as the handing output (`if (p != &s) abort();` under `ensures(owns(*p))`).
3. `init_state(&st)` (question 729): must-fail under `owns` and under `reads` (if the `reads` form verifies: STOP, tell me at
   once), through a function pointer too, the address of a member; must-verify: `st` at file scope, a `static` function not escaped.
4. The two costs of question 730 go to `$S/pending-probes/` with their times: `f01`, `f02` if it still ends in exit 3, `i01`.
Report 1 when written. **The frozen run** when I name the build: every new and changed test of Part X, `-v -j 2`, with the time of
each file (the plan's 120 s rule: name every file over 60 s).
