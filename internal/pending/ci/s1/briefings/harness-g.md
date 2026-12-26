# Briefing: harness, Part G: the nightly's size (decision 1702)

You are the agent "harness" of the CI side session of cerastes, role name `harness-g` for your state and report files.
First read `build/ci/s1/briefings/common.md` in this worktree (the rules for every agent; they bind you), then in the plan
`.claude/plans/ci-side-green-ci.md` the sections "Context" (rows 2 and 5), decision 1702, "Part G" and "Agents and
files", then the reports of the instances before you, `build/ci/s1/harness-a-report-1.md` and
`build/ci/s1/harness-d-report-1.md` (they changed the files you edit: build on that state). Your share of verifier runs
is 0: this part needs none.

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci

## Why
Two facts from the CI runs of 2026-12-17 to 12-25. (1) The organization is on GitHub's free plan: 20 jobs at once. The
nightly run asks for 55 jobs of about four hours each and holds every slot for eleven hours or more; pushes wait for
hours behind it and macOS jobs are given up by GitHub while they queue. (2) Each of the nightly's eight test parts
already takes 4.6 to 5.0 hours on macOS and up to 5 h 15 min on Linux, against the six hours GitHub allows a job, and
several hundred new tests are about to land. The owner decided: twelve parts instead of eight, and the four Linux
toolchains that are not the reference take turns, one a night.

## What to build
1. **`scripts/ci_toolchains.toml`, `[parts]`:** `macos = 12`, `linux = 12`, and **`pr_linux = 6`** (the owner, question 1712,
   answer (a), 2026-12-25: since the check runs in parts, the one job that reached the six hours was a Linux part of the
   pull-request tier on a large merge push, `ubuntu-26.04-tests-3-of-4` of `3452b1b6`, 6.1 h; Linux only, because GitHub
   drops macOS jobs and has not dropped a Linux one). `pr_macos` and `long` stay. Say so in the comment of the PR tier's
   parts. Rewrite
   the comment above the table with the measured facts above (ASCII only): why twelve, what a part is expected to take
   (roughly: the tests of a part shrink by a third; each part still pays the fixed stages), that it is unmeasured until
   the first nightly.
2. **A cadence `rotating`** in `scripts/ci_profile.py` and the toml: the four profiles `ubuntu-26.04-clang20-gcc15`,
   `ubuntu-26.04-clang22-gcc14`, `ubuntu-26.04-gcc15-build` and `ubuntu-24.04` change from `nightly` to `rotating`.
   - The schedule event, and a dispatch with an empty `profiles` input, run every `every` profile, every `nightly`
     profile (none is left today, the value stays valid), and **exactly one** `rotating` profile: the one whose index
     among the `rotating` profiles, in the file's order, equals the UTC day of the year (1 to 366) modulo their number.
     With no `rotating` profile nothing is added.
   - A dispatch that names profiles, or `all`, is unchanged: any profile can still be run on demand, and `all` runs
     every one.
   - Pull requests and pushes are unchanged (`every` only).
   - The day comes from the clock (`datetime` in UTC) and can be given for tests: an option `--day N` on the `matrix`
     subcommand (1 to 366, refused otherwise). `ci.yml`'s command line is NOT changed (it passes no `--day`); the
     pattern tree of the workflow therefore does not change in this part.
   - The script prints, on stderr or as a comment line that does not enter `$GITHUB_OUTPUT` (find out how its output is
     consumed: `.github/workflows/ci.yml` appends its stdout to `$GITHUB_OUTPUT`, so stdout must stay exactly the three
     `name=json` lines), which rotating profile the day selected, so that a run's log says it.
   - The toml's header comment documents the new value; the rule "a new toolchain starts as `dispatch` and becomes
     `nightly` once a full check on it is green" becomes "... becomes `rotating` ...".
3. **The self-tests** (`scripts/test_run_tests.py`: the classes that test `ci_profile` and the toolchains file; find them
   by grep for `ci_profile` and `cadence`): the schema admits `rotating`; for each day 1 to 8 the schedule's matrix
   holds the two references' jobs, Windows, and exactly one rotating profile, each of the four chosen on two of the
   eight days and in file order; a dispatch with names and with `all` is as before; push and pull request as before;
   `--day 0`, `--day 367` and `--day x` are refused; with the real file, the number of jobs of a nightly is 13 (macOS)
   + 13 + 13 (Linux) + 1 (Windows) = 40 and of a push 5 (macOS) + 7 (Linux) + 1 = 13. Wherever the old numbers are pinned (8 parts,
   55 jobs, `tests-K-of-8` names in real-tree tests of `scripts/test_check_parts.py`), update them and list each in the
   report. `python3 scripts/check_parts.py verify` must hold for the new count (every test file in exactly one part).
4. The header comment of `.github/workflows/ci.yml` describes the profiles and the parts ("Pull requests and pushes run
   the `every` profiles ... The nightly run adds the `nightly` profiles"): correct those sentences (comment lines only;
   the pattern tree reads active lines, but run its guard to be sure).

## Yours to edit
`scripts/ci_toolchains.toml`, `scripts/ci_profile.py`, `scripts/test_run_tests.py`, `scripts/test_check_parts.py`,
`scripts/check_parts.py` (only if the parts' count needs it), the comment lines at the top of
`.github/workflows/ci.yml`. The records (decisions 0053 and 0016) are the orchestrator's, written from your report.

## Checks you run
- `python3 -m py_compile`; the self-test classes that read the toolchains file, `ci_profile.py`, the workflow's guard
  and the parts, each by name; `python3 $W/scripts/test_check_parts.py` whole; `python3 $W/scripts/check_parts.py
  verify`; `python3 $W/scripts/run_tests.py --check-headers`.
- `python3 -I $W/scripts/ci_profile.py matrix --event schedule --select "" --day 1` and `--day 2`, `--event push
  --select ""`, `--event workflow_dispatch --select all`, and one with names: paste the profile names and the job
  counts of each, and the exact stdout shape of one.
- For each of the 12 parts on Linux, the number of test files it gets (`check_parts.py` can say; or count
  `select_tests`), smallest and largest, to show the split is even enough.

## Report
`$W/build/ci/s1/harness-g-report-1.md` and the hand-back: the rule as built, every pinned number changed, every command
with its result, what you did not run, what you are unsure of. Keep `$W/build/ci/s1/harness-g-state.md` current.
