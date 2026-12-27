# Audit H3, re-read of the fix of finding 1

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci (live). [R] = run or read by me; [I] = inferred.

## Verdict: closed. Commit it; one wording to correct (should-fix, below)

## 1. Can a later attempt still produce a matrix? No
- Every form that takes a turn is refused above attempt 1, with exit 1 and nothing on stdout [R]: `schedule`; a dispatch with an
  empty input, with only blanks, commas or newlines, or with a no-break space; attempts 2, 3 and 10.
- The refusal and the selection use the same function (`takes_a_turn`), so no input can take a turn and miss the refusal [R: code].
  A misspelt event (`Schedule`, `schedule `) or a stray character (`;`, a zero-width space) is refused as unknown.
- An empty `$CERASTES_CI_ATTEMPT` is refused on every event, pushes included: red, not a default of 1 [R].
- Without `--attempt` the script takes attempt 1 and would let a re-run through. Only the workflow guard stands against that; it
  pins the whole line and the env entry, and removing either is one of its cases [R].
- On the refusal the step's one command exits 1, so `profiles` fails. The three `check*` jobs need it, and their `if` has no
  `always()` or `failure()`, so they are skipped, although the empty outputs differ from `'[]'` [R: text; I: GitHub's rule].
  The run holds a failed job and ends as a failure, not green [I]. `rerun.yml` counts `profiles` as a real failure and leaves
  the run red [R: its script].

## 2. Is anything refused wrongly? No, beyond the cost already recorded
- Exit 0 with three lines [R]: attempt 2 of a push, of a dispatch of `all` and of a named dispatch; attempt 7 of a pull request.
- "Re-run failed jobs" of a night does not run `profiles` again when it succeeded, so it never meets the refusal [I].
- "Re-run all jobs" on the same day is refused too, though its turn would be the same. The script cannot know that; acceptable.

## 3. Do the tests pin it? Yes
- CiSelectionTests, CiGuardTests, CiProfileTests in the live tree: 80, OK, exit 0 [R].
- Six mutants of mine in a scratch copy, each one found by CiSelectionTests or CiGuardTests [R]: the refusal for the schedule only;
  only the last digit of the attempt read; the refusal with status 0; `profiles` skipped on a re-run (that run would end
  green); `run_attempt || 1`; `always()` on `check-linux`. The unchanged copy has one error of its own (CiProfileTests'
  set-up wants a test file I did not copy), so there I count only the failures of the other two classes.

## SHOULD-FIX: the advice in the message is wrong once it is shown
The message says "re-run the failed jobs, or dispatch the profile by name". That wording was my suggestion, and its first half
no longer works at that point: the failed job of the refused attempt is `profiles` itself, so "Re-run failed jobs" starts
attempt 3 and is refused again [I: GitHub re-runs the jobs of the latest attempt; R: attempt 3 is refused]. After one wrong
click the night's failed jobs can only be repeated by a dispatch. This is fail-closed (the run stays red), so it does not hold
the commit.
Smallest change, in the message (ci_profile.py:409-410, and `later_attempt` in test_run_tests.py:8702): "... the first attempt's
day; dispatch the profiles that failed by name (Re-run failed jobs works only before a re-run of all jobs)". The header comment
of ci.yml (lines 18-19) and 0016 item 21 need the same half sentence.

## Not looked at
GitHub itself; 0053 item 4 and testing.adoc (findings 2 and 3), which are outside this re-read. 0016 item 21 now carries the
sentences of findings 1, 3 and 5 correctly, apart from the wording above.
