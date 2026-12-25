# Audit H2 (Opus, soundness-auditor): Part D (keep-going) and Part B second form (rerun.yml)

[R] = run or read by me, [I] = inferred. Paths are relative to the frozen tree
`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci/build/ci/s1/audit-h2`.
My scripts and mutant diffs: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci/build/ci/s1/audit-h2-scratch`
(the scripts expect a copy of the frozen tree at `tree/` there; I removed mine).

## Verdict
- **Part D: commit after D1 to D5.** Nothing blocking. In the code as it is I found no path from a failed test to exit 0 or to a green line.
  What is weak is the guard of the new end block (D1, D2), one final line (D3), one false sentence in the record (D4), and one option that deletes files (D5).
- **Part B, second form: commit as it is.** B1 and B2 are closed. One question about GitHub's API is not determined (B-N1).

## Part D

**D1. SHOULD-FIX. The guard pins the end block's text but not where it stands.** `scripts/test_run_tests.py`, `check_sh_keep_going_problems`;
`scripts/test_check_parts.py`, `KeepGoingSandboxTests.scenarios`. [R]
An `if` around the pinned block passes every static rule. Three such mutants also pass `KeepGoingSandboxTests`, `SandboxTests` and `StageTests` (32 tests, OK):
- A: the block is skipped in the whole check with `CERASTES_LONG=1`. After a 75 this ends `check.sh: all green`, `long tier: ran`, **exit 0**. The sandbox never runs
  whole check + long tier + 75, which is the run sessions end with. (The unmutated script ends that case with exit 1 and `NOT green`.)
- B: the block is skipped when stdout is a terminal. C: it is skipped when `GITHUB_ACTIONS` is set.
Close: (1) require the last active lines to be exactly `edg_tree.py describe --verify-build`, `vlibc_tree.py describe`, `CHECK_SH_LOST_BLOCK`,
`CHECK_SH_PART_END`, `CHECK_SH_GREEN`, `CHECK_SH_LONG_REPORT`, and the line after `CHECK_SH_TESTS_STAGE` to be `step "viper lint"`. I tried this rule: the real script and
the fixture pass; A, B, C and two more wrappers fail. (2) Add the scenario (whole check, `CERASTES_LONG=1`) to the sandbox.

**D2. SHOULD-FIX. Four mutants do not test what they are named for.** `KeepGoingWiringTests.mutations` and
`KeepGoingSandboxTests.test_mutants_of_check_sh_behave_differently` cut the end block with `index("if (( tests_status != 0 )); then")`. The first match is inside the
tests stage's `elif (( tests_status != 0 )); then`, so the slice also holds the Viper lint, the VIR stage and the walker oracle. [R]
Affected: "the end removed", "the end after the green lines", "the NOT green branch swapped with the green one" (static), and the swap in the sandbox. They are caught because
the later stages went missing or moved. I built the removal and the swap correctly: both are caught, statically and in the sandbox, so no hole is hidden. Close: search for `"\nif (( tests_status"`.

**D3. SHOULD-FIX. The quoted line can read as "only the time limit is missing" when the run alone failed.** `scripts/check.sh:285-295`. [R]
With every lost run passing alone and the alone run ending 1 (a native-ok compile or the test's other mode failed), the line says "3 passed alone and 0 did not; every later
stage was green". Status 1 stands only on a separate line above. `tests/README.md` calls the final line "the evidence that the only thing missing is a time limit".
Close: put the alone run's status in the `NOT green` line, and let the README sentence hold only for "0 did not" and status 0.

**D4. SHOULD-FIX (record). Item 20 says the lost test's Viper is not in `build/vpr` and was not linted. The code says the opposite.**
`internal/decisions/0016-ci.md` item 20, last bullet. [R, read]
What is and is not checked for a lost test:
- The driver writes the `.vpr` and `.map` before it starts Silicon (`src/driver/pipeline.cpp:31-39`; `test_the_silicon_timeout_hook_is_exit_3_and_keeps_the_files` asserts it).
  So they are in `build/vpr`, the corpus lint reads them, and so does the token table where it runs on `build/vpr` (the whole check outside the PR tier).
- No gap is accepted: the run's `MANIFEST` lists the file, and a listed file that is missing fails the lint [R, run]. If the record were right, the mode would always stop at the lint.
- Not done in the tests stage: the harness's own check that the map has an entry in the test file (`vpr_problems`, only at exit 0 or 1). The alone run does it when it finishes.
- Not linted: the second copy in `build/check-alone/vpr`. The final line mentions none of this.
Close: correct the sentence.

**D5. SHOULD-FIX. `--time-limit-report FILE` deletes FILE before anything else, a test file included.** `scripts/run_tests.py`, start of `main`. [R]
In my copy, `run_tests.py --time-limit-report tests/scalar/abs_value.c --count-error-twins` removed the test and exited 0. With the FILE forgotten, the first path takes its place and
that test is gone from the run and the tree; only `git status` shows it. Close: accept only a path under `build/`, as `--vpr-dir` does.

**Notes**
- D-N1. Older gaps of the same guard, not opened by this patch: `if python3 scripts/run_contracts.py; then :; fi` (a red run-time contracts stage ends green) and
  `if [[ -t 1 ]]; then exec true; fi` (the check ends 0 without a green line) pass both guards [R]. `trap 'exec true' EXIT`, `set +o errexit` and a `python3()` function pass the static one [R].
  Close: refuse `exec`, `trap`, `eval` (the script uses none), and run the sandbox once per stage command with that command failing. I did the latter by hand: 290 runs in 18 s.
- D-N2. `--vpr-dir` accepts `build/vpr`, a `vpr` directory inside it, and a link that resolves to it [R]. `check.sh` passes a constant path after every reader of `build/vpr`, so nothing follows today;
  a run into a directory inside `build/vpr` makes the next lint fail (unlisted files) [I]. Refusing `build/vpr` and anything below it would match the option's purpose.
- D-N3. If the report vanished between the tests stage and the end, `lost_tests` would be empty and bash 4.4+ would run the whole tree with `-j 1`; the end is still red [I]. A test for an empty list costs one line.
- D-N4. `part-d.patch` holds hunks of Part F (`sysfix_stdint_shapes.h` in `SystemFixtureTests` and in `tests/README.md`). Committed before the header, that commit is red.
- D-N5. The lock's error text says `build/vpr` whatever `--vpr-dir` names. Record item 18 says the scale is printed after "its last line"; in the whole check the long-tier line follows it.

**Tried, held** [R]
- Unmodified suites in the frozen tree: `test_check_parts.py` 62 OK; the seven classes KeepGoingWiring, TimeScaleReportWiring, WiringCheck, LongTierWiring, TimeLimitReport, VprDirOption, CiGuard 67 OK.
- Every `python3` command of the check made to fail in turn, default mode and after a 75, for the whole check, whole + long, PR tier, `static`, a tests part, a tests part in the PR tier, and `long`: 290 runs, none ended 0 or printed a green line.
- The alone run ending 1 or 2 with nothing passing: exit 1. Report missing or empty: exit 1 before the lint (their test). A stale report is removed by `check.sh` and by the harness.
- The classification over 4 kinds of expectation x 9 statuses x 13 stderr forms x 4 stdout forms: true only for exit 3 with the driver's whole line last, no text on stdout, and exactly the listed warnings before it;
  never for a `rejected` test, a signal or the harness's own timeout; every such run is also a failure. A test cannot forge it: the driver prints its own reason last on every exit 3 of the pipeline (read).
- 75 needs every failed outcome to be of that kind. Header errors, orphans, twins, `.vpr` tests and native runs never are; an excluded run no longer counts as failed; `--expect-passed` rules it out (read; their tests).
- The VIR run never gets the option, in the whole check or in a part, so its 75 cannot be taken for the tests stage's.
- `DEFAULT_COMMANDS` is not touched by the patch, and the default run still matches it. A 75 without the variable ends the check with 75.
- Allowing the `if ...; then` form of the tests line is made up for by pinning the whole stage. I found no rule weakened; the new rule on `exit` is stricter than before.
- Scale lines: nothing is printed when the variable is unset; no script under `scripts/` or `.github/` parses the summary line or check.sh's last line.

## Part B, second form
**B1 is closed.** [R] The real step over all 784 ordered pairs of 28 job kinds (13 conclusions, unknown words, `null` and an empty one included, each with and without a runner; a never-acquired job with and
without the annotation): one POST exactly when at least one job is confirmed never-acquired and all others are `success` or `skipped`, otherwise none; no wrong case. An unknown conclusion counts as a real failure. A job without the key
`conclusion` fails the step. Seven unusual run conclusions beside a real failure: no POST.

**B2 is closed.** [R] 8,558 small edits of the file (comment-shaped lines at every place, trailing comments, tabs, document markers, anchors, extra keys, re-indentation, deleted and joined lines): 1,387 pass the guard. Compared
with the original by PyYAML, 1,186 are the same document, 200 hold a tab that PyYAML refuses, and 1 only drops the final newline of the script. None changes what would run.

**Read-again step and event list held** [R: their 42 tests, OK; the script read]: a moved attempt or a run not completed gives no POST; a failed or unreadable call fails the step; there is one POST and no loop around it. Between the last read and the
POST a person's re-run can still slip in; GitHub should then refuse the second one and the step fails red [I].

**Notes**
- B-N1, **not determined.** If a person re-runs a single job by hand, does `attempts/2/jobs` still list the real failure of attempt 1? If not, and that one job finds no runner, the step would see no failure and re-run the real one.
  What settles it: one read of that endpoint for a run with a hand-made single-job re-run. If it does not list them, act on attempt 1 only, or read attempt 1's jobs too.
- B-N2. A tab before a comment passes the guard but may make the file invalid for GitHub; the workflow would then not run, which is the safe side. Refusing tabs in this file closes it.

## Not looked at
Any verifier run, a real `check.sh`, `run_selftests.py`, the whole `test_run_tests.py`, `RealDriverTests`; macOS and bash 3.2; GitHub's real behaviour; the implementers' weakened-copy results (18 of 19, 37 of 37) and their real run with
`--timeout=1`, which I did not reproduce; the run counts in record item 19; the other parts. The `.sh` stages (format, EDG configuration, docs build, bootstrap) were not made to fail in the sandbox: its stub for them cannot; I read them as plain commands under `set -e`.
