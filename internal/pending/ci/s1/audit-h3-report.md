# Audit H3: CI Part G (12/12/6 parts, the `rotating` cadence)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci; B = W/build/ci/s1/audit-h2.
[R] = run or read by me; [I] = inferred. The five files of the change that matter (ci_profile.py, ci_toolchains.toml,
check_parts.py, ci.yml, rerun.yml) are byte-identical in B and in the live worktree [R].

## Verdict: commit after the listed changes
- Code: finding 1 (one refusal in ci_profile.py, one argument in ci.yml). If the owner prefers to keep it as a limit, the
  text of finding 1 goes in the record instead.
- Record and docs: findings 2 and 3 (sentences only).
The partition is sound: no test and no VIR case falls out of the jobs, and N cannot differ between the matrix and
check_parts.py. The rotation computes what it says.

## BLOCKING (by the brief's definition: a red can turn green)
1. **"Re-run all jobs" of a failed nightly can end green without running the toolchain that failed.**
   B/scripts/ci_profile.py:395-399 (the day is the clock's), B/.github/workflows/ci.yml, step "Select the toolchains".
   - What happens: attempt 2 runs `profiles` again and takes the turn of the day it runs on [R: the code]. The failed
     toolchain's 13 jobs are not in the new matrix, and the run then shows the last attempt's conclusion [I: GitHub]. The
     same holds for a dispatch with no names. Before this change "Re-run all jobs" ran the same profiles again.
   - "On a later day" is the usual case, not the rare one: a night starts at 07:00 UTC or up to eight hours later and is
     expected to take 9 to 11 h or more, so whoever looks the next morning is on another UTC day [I, from the figures of
     the implementer's report].
   - Bounds: it needs a person; attempt 1 stays in the history; the toolchain's own turn comes back (finding 2).
     `rerun.yml` cannot cause it: it only asks for `rerun-failed-jobs` [R: rerun.yml:156].
   - The record (0016 item 21, last sentence) is right but incomplete: it says the jobs are replaced, not that the run can
     then end green, nor that a dispatch without names does the same.
   - Smallest change: append `--attempt "$GITHUB_RUN_ATTEMPT"` to the selection line, and let `matrix` refuse (exit 1) when the
     attempt is above 1 and the run takes a turn: "re-run the failed jobs, or dispatch the profile by name". The attempt
     then stays red. It touches ci_profile.py, the line in ci.yml, its two pins (test_run_tests.py:6189 and :6559) and one
     test. Pass it as an argument, not read from the environment: the self-tests call `matrix` inside CI jobs, where a
     re-run has GITHUB_RUN_ATTEMPT=2 and would turn them red.
   - Its cost: if no runner ever takes the `profiles` job itself, rerun.yml's second attempt is refused, and the night stays
     red until someone dispatches it. The record says no Linux job has been dropped so far.

## SHOULD-FIX
2. **The longest wait is six nights, not five, and it falls at the end of a leap year.**
   W/internal/decisions/0053-ci-toolchain-profiles.md, item 4 ("a fifth at the turn of a year that is not a leap year").
   Computed over the turns 2026/27 to 2029/30 [R], the longest gap in nights by index in the file:
   | turn | clang20-gcc15 (0) | clang22-gcc14 (1) | gcc15-build (2) | ubuntu-24.04 (3) |
   |---|---|---|---|---|
   | ordinary year | 5 | 4 | 5 | 5 |
   | leap year (2028/29) | 6 | 4 | 4 | 6 |
   The sentence implies that a leap year has no longer wait. The harness-g report (point 2) says five at most, also wrong.
   One dropped night on a toolchain's turn makes the wait eight nights in mid-year.
   Smallest change: "every fourth night; up to five nights at the turn of an ordinary year and six after a leap year; a
   night that GitHub drops on its turn adds four more".
3. **A red night is followed by green nights that did not run the toolchain that failed.** 0016 item 21, 0053 item 4,
   doc/modules/ROOT/pages/dev/testing.adoc (the nightly bullet).
   Until now each nightly covered all four toolchains, so a green night cleared an earlier red. Now a failure of
   `ubuntu-24.04` on its night is followed by three nights that can be green with nothing fixed [R: the matrices]. This
   follows from the owner's decision 1702, so it is no defect of the code, but neither the record nor the page says it.
   Smallest change, in all three places: "a green nightly speaks for the references and that night's toolchain only; a red
   rotating toolchain is cleared by its own next turn or by a dispatch that names it".

## NOTE
4. **Nothing notices a toolchain that never ran.** Nothing in B/scripts or B/.github compares past runs with the rotating list
   [R: grep of `cadence` and `nightly`]. The only traces are the line in the log of `profiles` and the job names. A dropped
   schedule loses that toolchain's turn without a red. 0053 states the drop, not that nobody is told; one clause does it.
5. **A dispatch of `all` is now beyond rerun.yml.** It makes 105 check jobs and `profiles`, 106 in all [R]; it was 74 with
   eight parts. rerun.yml:90 refuses more than 100 jobs, so the "Re-run CI" step fails and a run that only lost runners
   stays red. Fail-closed. One sentence in 0016 item 19 or 21; reading a second page is not worth it now. A nightly is 41.
6. **The day is the one on which `profiles` starts, not the one on which the night was due.** It is read once per attempt, in that job
   only [R], so jobs that start after midnight keep their matrix. If `profiles` itself starts after 00:00 UTC (17 h after
   the cron), that day's turn is lost and the next one runs twice. With delays of up to eight hours there is a margin of nine.
7. **More macOS jobs wait at once** (13 at 5 a time, before 9), so more may be dropped by GitHub. rerun.yml repeats them up to
   the third attempt, and after that the run stays red: visible, not silent [I].
8. **Older than this change:** the 48 tests of tests/long are in no CI job (`long = false`) [R], and the fields of the four
   rotating profiles (compilers, exclusions) are not pinned by a self-test, as when they were `nightly`; their names, order
   and cadence now are.

## What I tried that held
- **Partition** [R]. With my own hash check: 14052 files, 48 long; every other file is in exactly one part for 12 (1122 to
  1219 a part), 6 (2304 to 2384) and 4 (3448 to 3558). `check_parts.py verify`: N in 1 to 9 and 12, exit 0.
- **N** [R]. A job reads K and N from the part's name in the matrix, and nothing else in check.sh or check_parts.py holds a
  count. ci_profile.py makes the names from a range, so none can be missing; no matrix exceeds 78 entries.
- **Empty part** [R: code]. A part with no test file or no VIR case ends with status 1; each part checks the whole
  partition before it runs.
- **Matrices** [R]. 40 jobs for the schedule and an empty dispatch on days 1 to 4, 365 and 366, and by today's clock (day
  359, ubuntu-24.04); 13 for push and pull_request; 105 for `all`. The implementer's table is right for these.
- **stdout** [R]. Exactly the three `name=json` lines in every call; the chosen profile goes to stderr. The guard pins the
  workflow's line whole, so a `2>&1`, a fixed `--day` or a second command there is refused.
- **Selection** [R: code and tests]. None, one or several rotating profiles; a blank input or only commas counts as empty;
  names, `all`, push and pull_request do not rotate. A reordered list or a lost rotating profile fails `REAL_ROTATING`.
- **References** [R]. 25 single changes of a reference's fields, each other cadence included (`rotating` too): all found by
  `ci_reference_problems`. No rule of the guards was weakened: the changes to old tests are the new numbers, and the
  tests of the real file are stricter than before.
- **"Re-run failed jobs"** keeps the matrix, since `profiles` succeeded and is not run again [I: GitHub's behaviour].
- **Required checks:** renamed or added jobs cannot slip past one, because none names them [R: 0016 item 15; I did not
  check the repository's settings].
- **Self-tests** [R]. CiProfileTests, CiSelectionTests, CiGuardTests: 74, OK. test_check_parts.py: 62, OK, exit 0.

## Not looked at
GitHub itself (re-run behaviour, `run_attempt`, the ruleset); a real run of any part, so the part times stay unmeasured; the
shares of the real VIR cases (no generated set on disk; the code and its self-tests only); the implementer's 22 weakened
copies (not repeated); ci.sh, ci-linux.sh, ci-wsl.sh; the other changes in the frozen tree.
