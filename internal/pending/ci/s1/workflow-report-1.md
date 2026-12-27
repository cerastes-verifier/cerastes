# Part B (the re-run workflow): report of the agent `workflow`

[R] = read or run by me in this session; [I] = inferred.

## One decision for you, before the commit

The rule as briefed re-runs a run that a person or a newer push has cancelled, if any one of its jobs was never
acquired. "Cancelled runs carry no such annotation" holds for the jobs the cancel stopped, not for a job GitHub had
already given up on in the same run.

- A person cancels a nightly (for example to free the pool) in which some macOS jobs were already given up: the run is
  re-run, and "re-run failed jobs" takes the cancelled jobs with it [I]. The cancel is undone.
- A pull request's run A is superseded by run B: A's re-run joins `ci-pr-N`, where `cancel-in-progress` is true [R:
  ci.yml], and cancels B. A re-run keeps the original GITHUB_REF and SHA [R: GitHub docs]. The same happens when A
  ended `failure` and B is pushed while the re-run job still waits for a runner (same hosted pool).

Nothing turns green by this; the newest commit's run shows `cancelled`.

Recommendation: leave alone (a) every run whose conclusion is `cancelled` and (b) every run of a pull request
(one more env line, `RUN_EVENT: ${{ github.event.workflow_run.event }}`). Cost: no automatic retry for pull requests;
none for a run that has both a cancelled job at its time limit and a never-acquired one (it concludes `cancelled`
[I]). (a) costs nothing seen so far: all 5 past runs whose only bad jobs were never acquired concluded `failure` [R].
Alternative: (a) alone keeps pull-request retries and leaves the second pull-request case open. A dispatch on a
non-main ref keeps a smaller form (its re-run replaces a pending newer dispatch of that ref) under either.
Ready and tested, NOT applied: `build/ci/s1/workflow/variant-leave-cancelled-and-pr.patch` (both files; `git apply
--check` passes; 31 tests OK here and under bash 3.2; shellcheck clean) [R].

## The rule as built (for record 0016)

`.github/workflows/rerun.yml` runs on `workflow_run` of the workflow `CI`, type `completed`; permissions
`actions: write` and `checks: read`; one job on ubuntu-26.04, 5 minutes, no checkout, no action, one `run:` step fed
only through `env`. In order: it refuses a run id or attempt that is not a positive decimal number without a leading
zero (stricter than "all digits": `08` would make bash's `-ge` error out and fall through) and a repository that is not
`owner/name` of `[A-Za-z0-9_.-]`; a run that ended `success` is left; a run at attempt 3 or more is left; the jobs of
that attempt are listed (one page; `total_count` above 100 fails); candidates are `cancelled` jobs with no steps and no
runner name; a candidate counts when one of its check run's annotations contains `was not acquired by Runner`; if one
counts, `rerun-failed-jobs` of the run is posted. Any failing `gh` call or unreadable answer fails the step.
So: at most three attempts in all; real failures of such a run are re-run too, and an intermittent real failure (a test
hovering at its time limit) can then pass on the re-run and leave the run green. That is the accepted cost of 1701; the
record should say it.

Guard: `scripts/test_ci_rerun.py` (30 tests): the active text pinned whole; named rules (trigger, permissions, `uses:`,
`${{` in the script's RAW text, strict mode, `continue-on-error`/`||`/`; true`/`set +e`, `if:`, printable ASCII), each
against a mutant of the real text; the real step run under `bash -e` against a stub `gh`. The `${{` rule reads the raw
block because GitHub expands expressions inside bash comments, which the pin ("comments aside") would not see.

## The workflow

See `.github/workflows/rerun.yml` (sha256 8dc3b601...); its whole text is in the hand-back.

## Files

- new `.github/workflows/rerun.yml`, new `scripts/test_ci_rerun.py` (both `git add -N`)
- `scripts/run_selftests.py`: `"test_ci_rerun",` added to SUITES before `test_run_selftests`
- `scripts/test_run_selftests.py`: no change needed. Nothing pins the list or its count: the guards compare SUITES with
  the files on disk [R]. Nothing in `test_run_tests.py` or `test_check_parts.py` needs a change.
- No guard refuses a third file in `.github/workflows/` [R]: the workflow guards read `ci.yml` and `docs.yml` by name;
  `ScriptsNeverUpdateGoldensTests` globs every `*.yml` and passes. No guard reads `rerun.yml` but the new one.

## Commands and results [R]

- `python3 scripts/test_ci_rerun.py -v`: Ran 30, OK (one earlier failure was my own mutant's anchor, fixed).
- The same under bash 3.2.57 (docker `bash:3.2`, python3 added, worktree read-only, `--rm --init`, image removed
  after): Ran 30, OK.
- 19 weakened copies of the script against the behaviour tests alone (no pin): all 19 caught.
- PyYAML 6.0.3 parse: `on`, `permissions`, `env` as intended; its `run` block equals the test's extractor. The suite
  itself uses the repository's small reader (`ci_yml_tree`, imported), so it needs no PyYAML.
- shellcheck of the extracted block: clean (exit 0). With `--enable=all`: only the env names "not assigned" and
  brace style.
- `python3 -m py_compile scripts/*.py`: exit 0. `python3 scripts/check_paths.py`: exit 0, nothing refused.
  Non-ASCII grep of both new files: none.
- `test_run_selftests.py` GreenTests RedTests TallyTests OneResultTests CommandLineTests StopTests ProcessTests
  TheRealTableTests: Ran 46, OK.
- `test_run_tests.py WiringCheckTests.test_the_self_tests_runner_holds_every_suite ScriptsNeverUpdateGoldensTests`:
  Ran 2, OK. `test_check_parts.py SandboxTests.test_the_part_static_runs_the_self_tests_with_the_front_end_required`
  (in memrun): OK.
- The new suite listed and run through `run_selftests`' own functions: 30 ids, units FileTests 11 and StepTests 19, ok.
- Read-only GETs with `gh api` on cerastes-verifier/cerastes (workflows, runs, jobs, annotations). Seen: a
  never-acquired job has `steps: []`, `runner_name: ""`, `conclusion: cancelled`, one annotation "The job was not
  acquired by Runner of type hosted even after multiple attempts"; job id works as check-run id; of the last 100 CI
  runs, 17 held such jobs, all concluded `failure`; all 45 candidates had the annotation; the 15 `cancelled` runs held
  only jobs cancelled with steps.
- Four pages of docs.github.com fetched with curl into the scratchpad.

Not run: `run_selftests.py` whole, the whole `test_run_tests.py`, `check.sh`, `run_tests.py --check-headers`,
`check_parts.py verify` (nothing of mine reaches them). No POST to GitHub; nothing tried on GitHub. No counsel call.

## Uncertain about GitHub

1. Does `rerun-failed-jobs` re-run CANCELLED jobs? The docs say "all of the failed jobs and their dependent jobs" and
   do not mention cancelled [R]. I assume it does [I]; the plan's `gh run rerun --failed` rests on the same. If not,
   the POST fails or re-runs only real failures.
2. Will attempt 2's completion start this workflow again? The docs say events triggered by `GITHUB_TOKEN` start no new
   run except `workflow_dispatch`, `repository_dispatch` and some pull-request types [R]; they do not say whether
   that covers the completion of a re-run it asked for. If it does, there is ONE automatic re-run, never a second (fails
   closed).
3. `gh` and `python3` are preinstalled on the ubuntu-26.04 image [I].
4. The annotation text is GitHub's own wording. If it changes, the step ends green saying "nothing is re-run".
5. The re-run job uses the same hosted pool: it can wait for hours behind the nightly, or itself get no runner, and
   then nothing retries it.
6. `workflows: [CI]` matches by name. A fork's pull request can add another workflow of that name; it could at most
   have its own never-acquired jobs re-run. Job code cannot make a candidate (a job that ran has steps) [I].

## First real use (only once the file is on main)

Check: the workflow appears and runs after each CI run (a green one says "ended in success"); on a run with a
never-acquired job the log names it and attempt 2 of CI exists; attempt 2 holds the never-acquired jobs, running (1);
the step's POST returns without a 403 or 422; whether the workflow runs again after attempt 2 (2), and at attempt 3
leaves the run; how long the re-run job itself waited (5).
