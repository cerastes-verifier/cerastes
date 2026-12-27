# harness-d report 1: Part D (check.sh keeps going after a time limit, question 813) and audit H1 finding A2

[R] = read or run by me in this session, [I] = inferred. Counsel calls: none. I committed nothing.
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci

## Behaviour as built (for the record 0016 item) [R]

### scripts/run_tests.py
- `--time-limit-report FILE` (also `=FILE`). FILE is removed first of all (a removal that fails, e.g. a directory: stderr line, exit 2,
  nothing run) and written at the end, atomically (temp file + os.replace), one line per time-limit run, named as its `FAIL` line
  (`<test> [<mode>]`). A run that ends early (usage error, crash, signal) leaves no FILE.
- A "time-limit run" (`time_limit_failure`): exit status 3; stdout empty; kind `verified` or `error` (never `rejected`); the LAST
  stderr line is exactly `cerastes: error: Silicon did not finish within <n> seconds (--timeout)`; nothing before it, or, for a test
  with `frontend-warning` lines, exactly those warnings (a listed warning that did not come is an ordinary failure). The harness had
  no existing classification of this; `classify`'s TIMEOUT reason is Silicon's per-assertion solver timeout, another thing.
- Exit status with the option: 75 (`TIME_LIMIT_STATUS`) when at least one run failed, every failed run is a time-limit run and
  `--expect-passed` was not given; otherwise as without it. Output is unchanged by the option. Never 75: the harness's own limit,
  a crash, a header error, a .vpr test's Silicon timeout (the harness's 1800 s), native runs, orphans, twins.
- `--vpr-dir DIR` (added: the harness had no way to move build/vpr): a directory named `vpr` under build/, anything else exit 2.
  Its lock is DIR.lock; the `build/vpr: run ...` line names DIR then, and is unchanged without the option. (The lock-error text still
  says build/vpr.)

### scripts/check_parts.py
`run-tests PART [--time-limit-report=FILE]` passes the option on; any other third argument, an empty FILE, or a fourth: exit 2.

### scripts/check.sh
- `CERASTES_CHECK_KEEP_GOING`: unset or `0`: today's commands, in order (DEFAULT_COMMANDS unchanged). Any other value, `""` included:
  `check.sh: CERASTES_CHECK_KEEP_GOING=<v> is not 0 or 1 (unset it, or set 1 to go on after tests lost to the Silicon time limit:
  decision 0016)`, exit 1, before anything runs.
- The tests stage's status is read by `if`/`else`. Without the variable any non-zero status (75 too) ends check.sh with that same
  status (pinned: 75 gives 75), as `set -e` did.
- With `1`: the tests run gets `--time-limit-report=build/check-time-limits.txt` (a stale one is also removed by check.sh).
  0: as today, `all green`. 75: if the report is empty or missing, `check.sh: the tests stage ended with status 75 and
  build/check-time-limits.txt is empty or missing`, exit 1; else `check.sh: N test run(s) lost to the Silicon time limit in the
  tests stage; the later stages run all the same, and the check will end red`. Any other status: exit with it at once.
- After a 75: the later stages and the two tree reports run as today (each still stops the check). Then
  `==== the tests lost to the time limit, alone`: `python3 scripts/run_tests.py -j 1 --vpr-dir build/check-alone/vpr <files> | tee
  build/check-time-limits-alone.log` (no --pr-base, no --long; a named long test runs). A lost run counts as passed only when its own
  `PASS  <test> [<mode>]` line is in that log. Then `check.sh: the run alone ended with status S`, a blank line, and
  `check.sh: NOT green: <scope>: N test run(s) reached the Silicon time limit in the tests stage, P passed alone and Q did not; every
  later stage was green`, scope = `the check` | `the check in the PR tier` | `part X` | `part X in the PR tier`; the time-scale line
  if set; the long-tier line (whole check only, as today); exit 1 ALWAYS.
- Part `static` runs no tests: the variable changes nothing. The VIR cases' run has no option: a time limit there stops the check.
- CI does not set the variable; ci.yml is unchanged by this part.
- A record could add: the alone run's output is piped, so it appears late (Python buffers it).

## Audit H1 finding A2 (a scaled check says so) [R]
- run_tests.py: with CERASTES_TIME_SCALE set (1 to 8), the summary line ends `, time scale <k>`; unset, unchanged. No script parses
  that line; `--expect-passed` uses the counts. Three assertions of TimeScaleRunTests updated; module docstring too.
- check.sh: `report_time_scale()`, called after every final line (NOT green, part green, green / PR-tier green): when the variable is
  non-empty, `check.sh: time scale <value> (CERASTES_TIME_SCALE): every time limit of the harness was multiplied by it`. It stands
  before the long-tier line, which stays last (the existing guard). check.sh does not validate the value.
- Guards: `check_sh_time_scale_problems`, pins CHECK_SH_TIME_SCALE_REPORT and CHECK_SH_PART_END, `report_time_scale` appended to
  CHECK_SH_GREEN; new TimeScaleReportWiringTests (10 mutants); sandbox test over part x tier x green/keep-going/lost x
  unset/""/4. The WiringCheckTests fixture gained the function and a part's end.
- README: a bullet and a short paragraph in "Time limits". doc/.../dev/testing.adoc may want the same sentence (not mine).

## Coordinator's two extra edits (rule (f)'s fixture header) [R]
- test_run_tests.py `SystemFixtureTests`: `sysfix_stdint_shapes.h` in the list, looked for in tests/scalar (others tests/memory);
  class docstring "tests/memory and tests/scalar hold". SystemFixtureTests: 5 tests, OK.
- tests/README.md: the "(each fixture header used by ...)" clause says the same.
- Part A's leftover: the CI section names CERASTES_TIME_SCALE (done; still unstaged).

## Guards changed, and why none is weaker
- CHECK_SH_TESTS_RUN now ends `${keep_going_flag:+"$keep_going_flag"}`; CHECK_SH_TESTS_LINE (`if ...; then`) is what is pinned where
  the bare command was (index, PR_BASE_USES, LONG_USES, fixtures, the bash probe of the flag, which now also shows the option).
- New `check_sh_keep_going_problems`: three blocks pinned whole and exactly once (reading, tests stage, end after lost tests); every
  line that names the mode stands exactly as often as the blocks hold it (my own mutant "a second `tests_status=0` before the end"
  passed a membership test, hence the count); order (read before the EDG guard, end after the reports and before the green lines);
  before the end only `exit 1` or `exit "$tests_status"`. KeepGoingWiringTests: 30 mutants of the fixture, all found.
- Robust by construction: the end is keyed on `tests_status != 0`, not on 75, so a wrong 75 comparison cannot reach a green line.
- test_check_parts.py: STUB_PYTHON gained SANDBOX_TESTS_STATUS/LOST/NO_REPORT/ALONE_PASS/ALONE_STATUS/FAIL_CMD (all off by
  default); KeepGoingSandboxTests runs the real check.sh: default and `0` with 75; keep-going with 0, 75 (0/1/3 passing alone),
  1/2/74/76/130/137; no/empty report; a later stage failing; part static; bad values; six mutants of the real script that must
  behave differently; check_parts forwarding.

## Commands and results [R]
- `bash -n`, `shellcheck scripts/check.sh`, `py_compile` of the changed files: clean.
- `python3 scripts/test_check_parts.py`: Ran 62 tests, OK (216 s; build/ci/s1/harness-d/parts.log).
- `test_run_tests.py` KeepGoingWiring, TimeScaleReportWiring, WiringCheck, LongTierWiring, TimeScaleRun/Limit/Native,
  TimeLimitReport, VprDirOption, CiGuard, HtmlCheck, RealDocTree, ScriptsNeverUpdateGoldens, Documentation, VerifyRun, LongTierRun,
  SystemFixture (memrun, CERASTES_REQUIRE_E2E=1), after the last code edit: Ran 188, OK (1 skipped).
- Before A2, the same kind of set plus VprDirectory, VprLock, EvaluateVerify, HermeticEnvironment and the whole RealDriverTests
  (which holds the new real-driver test of the classification, plain and with a listed warning): Ran 286, OK (1 skipped).
- `check_parts.py verify`: partition for N in 1..9; `run_tests.py --check-headers`: 14067 of 14067 ok.
- Weakened copies of run_tests.py: numbers from the COMPLETE final run after the last edit,
  build/ci/s1/harness-d/weaken/result.txt: 19 mutants, 18 killed, unmutated OK. Survivor "any line" (the limit line anywhere instead
  of last) is equivalent: a non-last line is in the text before the last one, which both branches then refuse.
  (An earlier run found "kind ignored" surviving; the rejected-test case was strengthened.)
- Real run of the option (memrun, -j 2, abs_value.c and negative/assert_fails.c, Viper in build/ci/s1/harness-d/vpr): no limit:
  exit 0, empty file. Through a wrapper (rt.VERIFY_COMMAND) adding a real `--timeout=1` to abs_value: exit 75, file
  `tests/scalar/abs_value.c [c23]` and `[c++20]`; the same without the option: exit 1. Then check.sh's own sed, alone run and awk
  by hand on that file: exit 0, count 2. build/vpr was not touched (mtime). Header verify-options cannot name silicon_timeout (closed
  list), hence the wrapper. The run left build/check-alone/.

## Incidents
- About 20:05Z my first weakened-copies run broke off: its directory `<shared scratchpad>/mut` was removed (by an auditor, per the
  orchestrator). That run counts for nothing; the worktree was checked intact. A second complete run in `.../harness-d-weaken` is
  superseded by the final one above. My old scratch is still there and can be deleted:
  /tmp/claude-1000/s/591324674112/scratchpad/harness-d-weaken and .../harness-d-real. Everything later is under build/ci/s1/harness-d/.
- A probe header `sysfix_probe_attack.h` in scripts/testdata/system_fixture/include made SystemFixtureTests fail once (gone a minute
  later). At the end of my run another, `sysfix_auditf_1.h` (15:22, untracked, not mine), is there: that class is red while it
  exists, and it must not be committed.

## Not run
scripts/check.sh itself (so the plan's "one real run with keep-going on a tree" of check.sh is owed), the whole test_run_tests.py,
run_selftests.py, macOS's bash 3.2, anything on GitHub.

## Unsure / to note
- `--time-limit-report` removes whatever file it is given: a mistyped path loses that file. I added no restriction.
- A run that reached the limit AND would have failed for another reason once it finished is indistinguishable; the check ends red
  either way and the alone run shows it.
- A lost run whose test is then run alone also runs the file's other modes and native compiles; only the lost names are counted, the
  alone run's status line shows the rest.

## Outside my files
Record 0016's new item (from "Behaviour as built" and A2); the A2 sentence in the dev testing page if wanted;
internal/pending/m4.7/s5/tools/box-rest.sh is replaced by this mode (the plan).

## Files (mine, unstaged against HEAD)
scripts/check.sh, scripts/check_parts.py, scripts/run_tests.py, scripts/test_run_tests.py, scripts/test_check_parts.py,
tests/README.md.
