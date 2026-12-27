# harness-d2 report 1: findings of audit H2 on Part D (CI side session)

[R] = run or read by me in this session, [I] = inferred. Counsel calls: none. Nothing committed, nothing staged.
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci

## Per finding

- **D1** [R] Guard (`scripts/test_run_tests.py`, `check_sh_keep_going_problems`, new `CHECK_SH_TAIL`): the last active lines of check.sh must be
  exactly the two tree reports, the lost-tests block, the part's end, the green lines and the long-tier report; the line after the tests stage must be
  `step "viper lint"`. Caught by: `KeepGoingWiringTests.mutations` (A, B, C, "never run", "in a group in the background", "the end and the green
  lines skipped together", "the tests stage never run") and `test_each_of_the_guards_rules_fires_by_itself` (each new rule alone, on a `:` line).
  Sandbox: `KeepGoingSandboxTests.test_the_whole_check_with_the_long_tier` (+0 and +75, keep-going and default; and a block skipped under the
  long tier ends green there). B and C cannot show in the sandbox (no terminal, no CI variable): the static rule holds them.
- **D2** [R] The slices now start at `"\nif (( tests_status"`. The three mutants are three different texts: removed; moved between the green lines
  and the long-tier report; swapped with the whole check's green lines. `KeepGoingWiringTests.test_the_moved_end_mutants_are_found_for_their_own_reason`
  (the stages before are byte-identical, the rule about the end fires, no rule about a later stage does) and
  `KeepGoingSandboxTests.test_moving_or_removing_the_end_block_is_caught_for_its_own_reason` (whole check and a tests part; lint still runs in each).
- **D3** [R] The alone run's status is in the NOT green line; the separate `the run alone ended with status` line is gone. README: the line is
  evidence only with `0 did not` and status 0. Tests: the keep-going sandbox test now has 3-of-3 passing with alone status 1 and 2; static mutant
  "the alone status left out of the last line".
- **D5** [R] `run_tests.py`: `time_limit_report_path` (with `path_under_build`, shared with `--vpr-dir`); links and `..` resolved, must be below
  build/, else exit 2 before anything is removed. Tests: `TimeLimitReportTests.test_a_report_outside_build_is_refused_before_anything_is_removed`
  (absolute path, test file, FILE forgotten, `..`, link to a file, link to a directory, `build`, empty) and
  `test_a_report_below_build_is_taken_relative_to_the_root`. The class's report now lives in a temporary directory under the real build/.
- **D-N1** [R] Static: `exec`, `trap`, `eval` refused as words (`CHECK_SH_REFUSED_WORDS`); the `set +e` rule widened to any `set +` (my addition:
  `set +o errexit` was the audit's example). Test `test_exec_trap_eval_and_options_switched_off_are_refused_wherever_they_stand`.
  Sandbox: `test_each_python_command_that_fails_ends_the_check_red` (290 runs, 0 wrong, 12 s): fails each python3 command in turn in the 7
  configurations, default and after a 75; wrong = status 0, a green line, the command not run, or (after a 75, other than the alone run) reaching
  `NOT green:`, which would claim every later stage green. `test_a_swallowed_failure_is_found_by_the_failing_commands`: the run_contracts mutant,
  a `python3()` function, `set +o errexit`, each found in both modes. The exec mutant is held statically (the sandbox is no terminal).
- **D-N2** [R] `--vpr-dir` refuses build/vpr, anything below it, and a link resolving there. `VprDirOptionTests.test_build_vpr_and_what_is_below_it_are_refused`;
  `build/vpr` moved out of the accepted list.
- **D-N3** [R] The present code would have run the whole tree (and awk would have failed on a removed report, ending with no NOT green line). Now:
  empty names are skipped, an empty list runs nothing and the last line says so, status 1. `test_a_report_lost_before_the_end_runs_nothing_alone`
  (removed, empty, blank line; whole check and a part; and the unguarded mutant does start the harness on no path); static mutants.
- **D-N5** [R] The lock's error names `rel(VPR_DIR)` (`build/vpr` as before without the option).
  `VprLockTests.test_the_lock_s_text_names_the_directory_of_the_run`; the existing assertion there, which expected the text `build/vpr` for a
  temporary directory, now expects that directory (a self-test assertion, not an `expect:` line).

## Behaviour as built where it differs from harness-d report 1 (for record 0016 item 20)
- Last line: `check.sh: NOT green: <scope>: N test run(s) reached the Silicon time limit in the tests stage, P passed alone and Q did not; every
  later stage was green; the run alone ended with status S`. With no test left in the report at the end: `...; every later stage was green; nothing
  was run alone: build/check-time-limits.txt names no test` (P = 0, Q = N). Exit 1 in both.
- `--time-limit-report FILE`: FILE must resolve below build/ (relative paths are against the repository root, no longer the current directory), else
  `run_tests.py: --time-limit-report <v>: not a file under build/`, exit 2, nothing removed, nothing run.
- `--vpr-dir DIR`: `run_tests.py: --vpr-dir <v>: not a directory named `vpr` under build/ other than build/vpr and what is below it`, exit 2.
- The lock error names the run's directory.
- Unchanged: the default check is command for command as before (`DEFAULT_COMMANDS` untouched and green); `check_parts.py` untouched;
  `VIR_CASES_MIN`/`VIR_REJECTIONS_MIN` untouched; ci.yml untouched by me.

## Commands and results [R]
- `bash -n`, `shellcheck scripts/check.sh`, `py_compile` of the four Python files: clean (after the last edit).
- `python3 scripts/test_check_parts.py`: Ran 67 tests, OK, 228 s (harness-d2/parts.log).
- `test_run_tests.py` KeepGoingWiring, TimeScaleReportWiring, WiringCheck, LongTierWiring, TimeLimitReport, VprDirOption, VprLock: Ran 50, OK
  (after the last edit, a two-clause rewrite of main's error handling in run_tests.py).
- HtmlCheck, CiGuard, RealDocTree, ScriptsNeverUpdateGoldens, HermeticEnvironment, EvaluateVerify, VprDirectory, VerifyRun, LongTierRun,
  TimeScaleLimit/Run/Native, Documentation, SystemFixture (memrun, CERASTES_REQUIRE_E2E=1, CERASTES_JOBS=1): Ran 215, 1 FAILURE, 1 skipped
  (before that rewrite). The failure: `SystemFixtureTests.test_the_fixture_headers_exist_and_each_is_used_by_a_test`, because of the untracked
  `scripts/testdata/system_fixture/include/sysfix_own_condition.h` (another agent's, not in the list yet).
- `RealDriverTests.test_the_harness_reads_the_real_time_limit_output_as_a_time_limit`: OK.
- The audit's mutants rebuilt on the live check.sh (harness-d2/audit_mutants.py): all caught, the unmutated one passes.
- `run_tests.py --check-headers`: 14076 of 14077 ok; the bad one is another agent's draft `tests/scalar/negative/pp_paste_forms_unseen_c.c`
  (a .c test without the second mode or `c-only`).
- `check_parts.py verify`: a partition for N in 1..9 and 12. `git diff --check` clean.
- Real runs (memrun, -j 1): `--time-limit-report build/ci/s1/harness-d2/run/tl.txt` with abs_value.c: 10 passed, exit 0, empty file.
  A path outside build/ and `build/../x`: exit 2, `not a file under build/`. `--vpr-dir build/vpr`: exit 2.

## Not run
scripts/check.sh itself, the whole test_run_tests.py, run_selftests.py, the rest of RealDriverTests, macOS / bash 3.2, anything on GitHub. No real
run that ends 75 this time (harness-d's stands; I did not change the classification).

## Unsure / to note
- bash 3.2: `${#lost_tests[@]}` on a declared empty array under `set -u` gives 0 [I]; not run there.
- The refused words are matched as text: a message in check.sh that holds the word `eval`, `exec` or `trap` would fail the guard (the safe side).
- The `.sh` stages and the VIR tool are still not made to fail in the sandbox (the finding asked for the python3 commands).

## Outside my files
Record 0016 item 20 (the orchestrator's): the text above, and audit D4 (its sentence about the lost test's Viper), which I did not touch.
SystemFixtureTests' list needs `sysfix_own_condition.h` when the tests agent reports it.

## Files changed by me (unstaged)
scripts/check.sh, scripts/run_tests.py, scripts/test_run_tests.py, scripts/test_check_parts.py, tests/README.md.
Copies from before my edits: build/ci/s1/harness-d2/orig/.

---

## Part G, audit H3 finding 1: a later attempt of a run that takes a turn of the rotation (coordinator's addition)

**The workflow line** (.github/workflows/ci.yml, step "Select the toolchains") [R]:

          CERASTES_CI_ATTEMPT: ${{ github.run_attempt }}
        run: python3 -I scripts/ci_profile.py matrix --event "$CERASTES_CI_EVENT" --select "$CERASTES_CI_SELECT" --attempt "$CERASTES_CI_ATTEMPT" >> "$GITHUB_OUTPUT"

**The message** (stderr, nothing on stdout, exit 1) [R]:

    ci_profile.py: attempt N of a run that takes a turn of the rotation: the turn belongs to the first attempt's day; re-run the failed jobs, or dispatch the profile by name

**A value that is no attempt** (exit 1) [R]: ci_profile.py: `--attempt <v>` is not an attempt of a run (a positive integer)

Behaviour [R]: `--attempt N` defaults to 1. Refused only when N > 1 and the run takes a turn (schedule, or a dispatch with no names) and the file has a
rotating profile. Pushes, pull requests, named and `all` dispatches, and a file with no rotating profile are as at attempt 1. `ci_profile.py` reads
no environment variable for it. An empty CERASTES_CI_ATTEMPT would be refused, so `profiles` fails red.

Changed: scripts/ci_profile.py (`main`, module docstring); ci.yml (the env line, the run line, two header comment lines); scripts/test_run_tests.py
(`CI_YML_SELECT_RUN`, the pattern tree's env of the step, `CiGuardTests.SELECT_RUN`, one more removed-line case "its attempt", six `sub` mutants;
six new tests in `CiSelectionTests`; `import types`). Mutants asked for: the argument dropped and the env line dropped are in CiGuardTests; the
condition inverted (and never / every run / the first too / from the third) in `CiSelectionTests.test_mutants_of_the_refusal_behave_differently`.

Commands [R]:
- `test_run_tests.py` CiProfileTests CiSelectionTests CiGuardTests ProfileExclusionTests DocumentationTests HermeticEnvironmentTests: Ran 97, OK.
- `test_check_parts.py`: Ran 67, OK. `test_ci_rerun.py`: Ran 42, OK.
- `python3 -I scripts/ci_profile.py matrix --event schedule --select "" --attempt 2 --day 1`: exit 1, the message above, nothing on stdout;
  with `--attempt 1`: exit 0, the three lines (ubuntu-26.04-clang22-gcc14's turn).
- `ci_profile.py check` 0; py_compile; `git diff --check`; ci.yml and ci_profile.py printable ASCII; ci.yml parses as YAML.

Not run: anything on GitHub; whether `github.run_attempt` and "Re-run all jobs" behave as the audit says is its [I], not checked here.
Outside my files: record 0016 item 21 / 0053 item 4 and doc/modules/ROOT/pages/dev/testing.adoc (the nightly bullet) do not yet say this; the
audit's findings 2 to 8 are record and page sentences, not touched. The audit's cost note stands: if no runner ever takes the `profiles` job itself,
rerun.yml's second attempt of a nightly is now refused and the night stays red until someone dispatches it.

## Wording fix after the re-read (audit H3 report-2): this replaces "The message" above
ci_profile.py: attempt N of a run that takes a turn of the rotation: the turn belongs to the first attempt's day; dispatch the profiles that failed by name (Re-run failed jobs works only before a re-run of all jobs)
Changed: ci_profile.py, `later_attempt` in test_run_tests.py, the header comment of ci.yml.
