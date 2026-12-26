# Briefing: harness, Part D: `check.sh` keeps going after a time limit (question 813)

You are the agent "harness" of the CI side session of cerastes, role name `harness-d` for your state and report files.
First read `build/ci/s1/briefings/common.md` in this worktree (the rules for every agent; they bind you), then in the plan
`.claude/plans/ci-side-green-ci.md` the sections "Part D" and "Agents and files", then the report of the instance before
you, `build/ci/s1/harness-a-report-1.md` (Part A changed `scripts/run_tests.py` and its self-test: build on that state).

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci

## Why
A full check on the test server runs under heavy load, and now and then one test reaches the driver's Silicon time limit
there though it passes alone. `check.sh` stops at the red tests stage, so the lint, the VIR self-test, the token table, the
walker oracle, the run-time contracts and the docs never ran, and each recent session ran them from a patched copy of
`check.sh` (read `internal/pending/m4.7/s5/tools/box-rest.sh`: it is the behaviour to replace, with its two lessons in
its comments). Read `internal/notes/m4.8.md` near line 473 ("A keep-going mode of `check.sh`") and
`internal/questions.md`, question 813.

**The danger of this part is its whole point:** a change that lets `check.sh` continue after a failure is one slip away
from a check that ends green with a failed test. Every line you add must be unable to turn a red into exit status 0 or
into the words "all green" or "green". The self-tests you add must show that with mutants of your own lines.

## What to build
1. **`scripts/run_tests.py`: `--time-limit-report FILE`.** At the end of a run the harness writes FILE: one line per run
   (test and mode, as the `FAIL` line names them) that failed **only** because `cerastes verify` ended with the driver's
   Silicon time limit (exit status 3 with the message `Silicon did not finish within <n> seconds`; find how the harness
   classifies that today and reuse it, do not match the text a second time if a classification exists). With the option
   given, the exit status is **75** when at least one run failed and every failed run is of that kind; otherwise it is
   exactly what it is today (0 when nothing failed, 1 when anything else failed, FILE still written and then holding only
   the time-limit runs). Without the option nothing changes: same output, same status. A harness-level stop (its own
   limit, a signal, a crash, a header error, `--expect-passed` not met, a test that did not run) is never 75. FILE is
   written atomically and is removed at the start of the run, so that a stale one cannot be read.
2. **`scripts/check.sh`: `CERASTES_CHECK_KEEP_GOING`.** Unset or `0`: the check is exactly today's, command for command
   (the sandbox tests of `scripts/test_check_parts.py` pin "every command check.sh runs, in order": the default list
   must not change). Any value but unset, `0` and `1`, the empty string included, is an error like `CERASTES_LONG`'s.
   With `1`:
   - the tests stage passes `--time-limit-report build/check-time-limits.txt` (and the part's test run does the same
     through `scripts/check_parts.py run-tests`, which forwards it);
   - status 0: as today. Status 75: `check.sh` remembers it, prints one line saying how many runs were lost to the time
     limit and that the later stages run all the same, and goes on. Any other status: stop at once with that status, as
     today;
   - the later stages run as today, each still stopping the check when it fails;
   - then, last of all, after the docs stage: the lost tests run alone, `python3 scripts/run_tests.py -j 1 <the test
     files of the report>` with their Viper in a directory of their own so that `build/vpr` stays what the tests stage
     left (find out how the harness can be given another Viper directory; if it cannot, the run goes last anyway and you
     say so: the lint has read `build/vpr` by then); its result is printed;
   - the last lines: never "all green", never "green in the PR tier", never "part ... green". Instead one line that
     starts with `check.sh: NOT green:` and says how many runs reached the time limit in the tests stage, how many of
     them passed alone and how many did not, and that every later stage was green; then the long-tier line as today.
     **Exit status 1, always, when the tests stage returned 75**, whatever the run alone gave.
   - The PR tier and the parts behave the same way with their own wording.
   - Write it without `||`, without `; true`, without `set +e`, without `&`: an `if` whose `else` branch reads `$?` is
     the form. `shellcheck scripts/check.sh` must stay clean.
3. **The guards.** `scripts/test_run_tests.py` pins lines of `check.sh` (`CHECK_SH_TESTS_RUN`, `CHECK_SH_PR_BASE`, the
   evasion rules near lines 4296 to 4420, and more: grep for `check_sh_problems` and `CHECK_SH_`). Change a pin only as
   far as the new form needs, and add to the guard: the tests run is still present and still receives `--pr-base` and
   the long flag; the keep-going branch exists only behind the variable; the final "all green" lines cannot be reached
   when the remembered status is set (pin the lines). Add mutation cases in the style the file uses (`with_line`,
   `sub`, `sub_each`): the status compared with another number than 75; the `exit 1` at the end removed; the final
   line's `NOT green` branch swapped with the green one; the variable's test inverted; the report option dropped. Each
   must be caught by a guard or by a sandbox run.
   `scripts/test_check_parts.py` runs `check.sh` in a sandbox whose commands are stubs: add stubs' behaviours and cases:
   default mode with a stub tests run that returns 75: the check stops with 75's failure as a plain failure (no later
   stage runs: without the variable 75 is just a failure; say which status `check.sh` then ends with and pin it);
   keep-going with 0: the command list is the default's plus the option, ends "all green"; keep-going with 75: every
   later stage runs, then the run alone, the last lines as specified, status 1; keep-going with 1: stops at the tests
   stage; keep-going with 75 and a later stage failing: stops there with a failure; the same four for a part
   (`tests-1-of-8`) and for the PR tier; `static` part with the variable set (it runs no tests: nothing changes).
   And for `run_tests.py`'s option: unit tests with canned outcomes (only time limits: 75 and the file's lines; a time
   limit and another failure: 1; none: 0 and an empty file; the harness's own limit: not 75).
4. `tests/README.md`: where it describes `check.sh`'s variables or the time limits, a short paragraph on the option and
   the variable. One `Edit` call on that place; another agent edits the platform paragraph near line 470.

## Yours to edit
`scripts/check.sh`, `scripts/check_parts.py`, `scripts/run_tests.py`, `scripts/test_run_tests.py`,
`scripts/test_check_parts.py`, `tests/README.md` (the paragraph named). In `check.sh` leave the two floors
(`VIR_CASES_MIN`, `VIR_REJECTIONS_MIN`) exactly as they are; in `scripts/test_run_tests.py` leave
`TwoReadingsDriverTests` alone. `.github/workflows/ci.yml` is not changed in this part (CI does not set the variable).
The record (decision 0016, a new item) is the orchestrator's, written from your report: state the behaviour as built.

## Checks you run (your share: 2 verifier runs at once)
- `bash -n` and `shellcheck` on `check.sh`; `python3 -m py_compile` on what you changed.
- `python3 $W/scripts/test_check_parts.py` whole; the classes of `scripts/test_run_tests.py` that read `check.sh` or
  that you changed, by name (at least the class with `test_check_sh_runs_the_lint_the_build_and_the_html_check`, the
  one with the `check_sh_problems` mutants, and your new ones).
- **One real run of the option**, through `$W/build/ci/s1/memrun`, `-j 2`: `python3 $W/scripts/run_tests.py
  --time-limit-report $W/build/ci/s1/harness-d/tl.txt <a few cheap tests of tests/scalar>` (status 0, empty file);
  then make a time limit happen without editing a tracked test: copy one cheap verify test that takes a few seconds
  into a scratch directory under `tests/long/scalar/` is NOT allowed (tracked tree); instead use the driver's own
  self-test hook if the harness has a way to force the limit (`grep -n "silicon_timeout" $W/scripts/*.py
  $W/src/driver/*.cpp`: `--cerastes_verify_selftest=silicon_timeout` makes the driver report the limit without running
  Silicon), in a scratch test file outside the repository's `tests/` named on the command line if the harness accepts
  such a path, and show status 75 and the file. If neither works, say exactly what you tried; the sandbox tests then
  carry the proof and the report says the real run is owed.
- Do not run `scripts/check.sh` itself.

## Report
`$W/build/ci/s1/harness-d-report-1.md` and the hand-back: the behaviour as built (each status, each line printed, each
variable value), every file and function changed, the guards changed and why each change does not weaken them, every
command with its result, what you did not run, what you are unsure of. Keep `$W/build/ci/s1/harness-d-state.md` current.
