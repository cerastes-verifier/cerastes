# Part B (the re-run workflow): report 3 of the agent `workflow`: the audit's B1 to B7 closed

[R] = read or run by me in this session; [I] = inferred. This replaces report 2's "rule as built".

## The rule as built (for record 0016's new item)

`.github/workflows/rerun.yml`: on `workflow_run` of `CI`, `completed`; `actions: write` and `checks: read`; one job on
ubuntu-26.04, 5 minutes, no checkout, no action, one `run:` step fed only through `env`. In order:

1. Refused (red), before any `gh` call: a run id or attempt that is not a positive number without a leading zero; a
   repository that is not `owner/name` of `[A-Za-z0-9_.-]`; an event that is empty or has a character outside `[a-z_]`.
2. Left, before any `gh` call: conclusion `success`; conclusion `cancelled`; an event other than `push`, `schedule` or
   `workflow_dispatch` (an allow-list; the line names the event and `gh run rerun <id> --failed`); attempt 3 or more.
3. The attempt's jobs, one page. Red when `total_count` is above 100 or differs from the number of jobs the page holds.
4. Every job whose conclusion is neither `success` nor `skipped` is looked at. It COUNTS when it is `cancelled`, has no
   steps and no runner name, and an annotation of its check run contains `was not acquired by Runner`.
5. The failed jobs are re-run only when every job looked at counts, and there is at least one. Otherwise nothing is
   re-run, every job looked at is named with its conclusion, and the step ends green with one of:
   "it holds real failures" (a job that is not a candidate: a failure, a cancelled job with steps or a runner, any
   other conclusion) or "not every cancelled job is known to have found no runner" (only candidates without the
   annotation stand in the way; each is named with "GitHub's wording may have changed").
6. Before the POST, the run is read again: nothing is re-run unless its `run_attempt` is the event's and its `status`
   is `completed`.
7. POST `rerun-failed-jobs`. A failing `gh` call or an unreadable answer fails the step at every point.

Consequences to state in the record:
- Real failures are never re-run, so an intermittent one cannot turn green by this workflow. The price: a run with both
  a never-acquired job and a real failure stays red, its never-acquired jobs unrun until someone re-runs it by hand. Of
  the 17 past runs with a never-acquired job that I classified, 5 had no other job that was not green [R]; the workflow
  would have acted on those (the auditor's window: 15 runs, 11 with real failures).
- A person's cancel: report 2's open point (a cancelled run that concludes `failure`) is closed by item 5 [I]: any job
  the cancel stopped is either one with steps or one without the annotation, and either stops the re-run.
- Still open, small: a dispatch on a ref other than main can, when re-run, replace a pending newer dispatch of that
  ref (ci.yml's concurrency group) [I].

## The audit's points

- B1: item 5. Tests: a real failure beside a never-acquired job (both orders), every other conclusion beside one, a
  job at its time limit beside one, one unannotated candidate beside one: no POST. Only never-acquired jobs, also
  beside green and skipped ones: one POST.
- B2: I pin the RAW text of the `run:` block, every character, comments included (`PINNED_BLOCK`), and the rest of the
  file with comments and blank lines aside (`PINNED_REST`). The comments stay in the block. Tests: the auditor's line
  as a line of its own and trailing, at all three inline Python programs; a comment line before, and a trailing
  comment on, every line of the block; an indented line appended after it. I reproduced the finding [R]: with the line
  in the script the step ends 0 and writes the token to `$HOME/pwned` (the stub's token), both forms; both are now
  refused. With the block pinned comments aside again, `FileTests` fails (117 failures, subtests counted).
- B3: item 5's second message. "no job ... was left without a runner" now appears only when every job is green or
  skipped.
- B4: item 6. Tests: attempt moved on (completed, in progress, queued), same attempt in progress, queued or waiting:
  no POST; a failing or unreadable answer: red.
- B5: item 3. Tests: a short page, a long one, an empty one, 101 jobs, 100 of 101; a full page of 100 is read.
- B6: item 2. Tests: the three events give one POST each; `pull_request`, `pull_request_target`, `merge_group`,
  `release`, `repository_dispatch`, `workflow_run`, `workflow_call`, `pushx`, `push_`, `schedul`, `dispatch`, `_`
  give no call at all.
- B7: `.github/workflows/` holds exactly `ci.yml`, `docs.yml`, `rerun.yml` (every entry of the directory, so a stray
  file there fails it too); shown to refuse a fourth file, a missing one and a renamed one.

## Commands and results [R]

- `python3 scripts/test_ci_rerun.py`: Ran 42, OK (once FAILED on my own test, which appended a comment after the
  file's last newline, outside the block; fixed).
- The same under bash 3.2.57 (docker `bash:3.2`, read-only mount; the image was not there before and is removed):
  Ran 42, OK. Run before my last edit, one sentence of the header comment.
- `build/ci/s1/workflow/mutants.py`: 37 weakened copies of the script against the behaviour cases alone, 0 survived.
- shellcheck of the extracted block: exit 0; PyYAML reads the same block as the test's extractor.
- `run_tests.py --check-headers`: 14067 of 14067 ok, 0 orphan goldens, 1 skipped, exit 0.
- `check_parts.py verify`: 14067 test files, 48 long, a partition for N in 1..9, exit 0.
- `py_compile scripts/*.py` and `check_paths.py`: exit 0. Non-ASCII in the two files: none.
- `test_run_selftests.py TheRealTableTests`: 2 OK. `test_run_tests.py
  WiringCheckTests.test_the_self_tests_runner_holds_every_suite ScriptsNeverUpdateGoldensTests`: 2 OK.
- sha256: rerun.yml 99cdde7b..., test_ci_rerun.py 830a4700... .

Not run: `run_selftests.py` whole, the whole `test_run_tests.py`, `check.sh`. Nothing tried on GitHub, no POST. No
counsel call, no commit. Files: the two, plus the one line of `run_selftests.py` from report 1.

## Scratch files

`mutants.py` and `edit2.py` of the shared scratchpad are gone, so report 2's "25 weakened copies" cannot be re-run as
run then; the 37 of the new `build/ci/s1/workflow/mutants.py` replace it. The read-only scripts behind the run data
(`classify.py`, `mix.py`, `who.py`) survived and are copied into my directory; their answers depend on GitHub's live
data. My own two `rm -rf` in the shared scratchpad were of subdirectories I had made (`variant/`, `ghdocs/`).

## What the first real use must show (only once the file is on main)

1. A run whose only non-green jobs are never-acquired ones: the POST returns without 403 or 422 and attempt 2 runs
   those jobs (that `rerun-failed-jobs` takes `cancelled` jobs; the docs do not say).
2. Whether `Re-run CI` runs again when attempt 2 completes (GitHub starts no run for most events caused by
   `GITHUB_TOKEN`); if not, one automatic re-run, never two.
3. The step runs to its end: `gh` and `python3` on ubuntu-26.04; the token reads jobs, annotations and the run.
4. A never-acquired job is named as such; "GitHub's wording may have changed" means it did.
5. How long the `Re-run CI` job waited for a runner, and that it got one: nothing retries it.
6. It runs after `CI` only (not `Docs`); a pull request's run and a run with a real failure are logged as left.
7. A run a person cancels is not re-run.
