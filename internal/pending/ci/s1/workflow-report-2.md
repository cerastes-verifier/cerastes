# Part B (the re-run workflow): report 2 of the agent `workflow`, the rule in its final form

[R] = read or run by me in this session; [I] = inferred. Report 1 holds the first build's evidence.

## The rule as built (for record 0016's new item)

`.github/workflows/rerun.yml` runs on `workflow_run` of the workflow `CI`, type `completed`. Permissions: `actions:
write`, `checks: read`. One job on ubuntu-26.04, 5 minutes, no checkout, no action, one `run:` step; what it needs comes
through `env` only (token, repository, the run's id, attempt, conclusion and event). The step, in order:

1. Refuses (red), before any `gh` call: a run id or attempt that is not a positive number without a leading zero; a
   repository that is not `owner/name` of `[A-Za-z0-9_.-]`; an event that is empty or holds a character outside
   `[a-z_]`.
2. Leaves the run, before any `gh` call, when its conclusion is `success`; when it is `cancelled`; when its event is
   `pull_request` (re-run by hand: `gh run rerun <id> --failed`); when its attempt is 3 or more.
3. Lists the jobs of that attempt (one page; `total_count` above 100 fails).
4. A job counts when it is `cancelled`, has no steps and no runner name, and an annotation of its check run contains
   `was not acquired by Runner`.
5. When one counts: POST `rerun-failed-jobs` of the run. Otherwise nothing.

A failing `gh` call or an unreadable answer fails the step. Accepted cost (1701), to be stated: the real failures of
such a run are re-run too, so an intermittent one can pass on the re-run and leave the run green. At most three attempts.

Guard: `scripts/test_ci_rerun.py`, 33 tests (the file pinned whole, comments aside; named rules each against a mutant;
the real step against a stub `gh`).

## What the record must not overstate

`cancelled` is GitHub's conclusion for the run, not a record of who cancelled. A failed job outranks cancelled ones: 12
past runs with a failed job and cancelled jobs, and 1 with only time-limit and never-acquired jobs, concluded
`failure`; all of their cancellations with steps were time limits [R]. The 5 superseded pull-request runs concluded
`cancelled` [R]. No run in the last 200 was cancelled BY A PERSON [R: no "canceled by" annotation], so what GitHub
concludes for a person's cancel of a run in which a job had already failed or been given up is NOT KNOWN. If it is
`failure`, such a cancel is re-run. Write "leaves every run that ended `cancelled`", not "never undoes a cancel". If the
first real use shows otherwise, the further guard would be to leave a run in which any cancelled job's annotation says
the run was canceled by someone (a rule change; not built, wording unverified). A dispatch on a non-main ref: its
re-run still replaces a pending newer dispatch of that ref (ci.yml's group) [I].

Correction of report 1: I said a run with both a time-limit cancel and a never-acquired job concludes `cancelled`. The
one such run seen (47367567095) concluded `failure` [R], so the `cancelled` exclusion costs less than I said; in such a
run the re-run would take the time-limit jobs too [I].

## Changes since report 1

- The patch `build/ci/s1/workflow/variant-leave-cancelled-and-pr.patch` applied (`git apply -p1`), the two files being
  unchanged since report 1 [R: sha256].
- The refusal of a malformed event; the header comment says both exclusions, why, and the hand re-run.
- Self-test: a case for each exclusion (no `gh` call at all, the cheapest: the step exits before the first), one for
  `push`/`schedule`/`workflow_dispatch` (one POST each), the event values in the refusal case (also under `success`
  and `cancelled`), four more pin mutants.

## Commands and results, on the final files [R]

- `python3 scripts/test_ci_rerun.py`: Ran 33, OK. Under bash 3.2.57 (docker `bash:3.2`, read-only mount, image removed
  after): Ran 33, OK (before the last edit, which changed one header comment only).
- `python3 scripts/run_tests.py --check-headers`: 14060 of 14060 headers ok, 0 orphan golden files, 1 skipped; exit 0.
- `python3 scripts/check_parts.py verify`: 14060 test files, 48 long, a partition for N in 1..9; exit 0.
- shellcheck of the extracted block: exit 0 (the block equals the final one; PyYAML reads the same block as the test).
- `python3 -m py_compile scripts/*.py`: exit 0. `check_paths.py`: exit 0. Non-ASCII in the two files: none.
- 25 weakened copies of the script against the behaviour tests alone (no pin): all caught.
- `test_run_selftests.py TheRealTableTests`: 2 OK. `test_run_tests.py
  WiringCheckTests.test_the_self_tests_runner_holds_every_suite ScriptsNeverUpdateGoldensTests`: 2 OK.
- Read-only `gh api` GETs on the repository's runs, jobs and annotations.
- sha256: rerun.yml fabb8949..., test_ci_rerun.py 79a6cb5c... .

Not run: `run_selftests.py` whole, the whole `test_run_tests.py`, `check.sh`. Nothing tried on GitHub; no POST. No
counsel call. Files: as in report 1 (the two new ones, one line of `run_selftests.py`); no commit.

## What the first real use must show (once the file is on main)

1. After a run with a never-acquired job, the POST returns without 403 or 422 and attempt 2 of CI runs that job: that
   `rerun-failed-jobs` takes `cancelled` jobs (the docs say "all of the failed jobs", not cancelled).
2. Whether `Re-run CI` runs again when attempt 2 completes. GitHub starts no run for most events caused by
   `GITHUB_TOKEN`; if this is one of them, there is one automatic re-run, never two.
3. The step runs to its end on ubuntu-26.04: `gh` and `python3` are there, and the token reads jobs and annotations.
4. On a run with a never-acquired job the log names it. "nothing is re-run" there means GitHub reworded the annotation.
5. How long the `Re-run CI` job waited for a runner, and that it got one: it uses the same pool, and nothing retries it.
6. It runs after `CI` runs only (not `Docs`); a pull request's run is logged as left alone.
7. (New.) A run a person cancels ends `cancelled` and is left alone, also when a job of it had failed or been given up.

## The workflow, final text

```yaml
# Re-runs the failed jobs of a run of the workflow `CI` (ci.yml) when GitHub's hosted pool never gave one of its jobs a
# runner.  Such a job ends `cancelled` with no steps and no runner name, and its check run carries the annotation "The
# job was not acquired by Runner of type hosted even after multiple attempts": the run is red although nothing failed.
# Only a run with such a job is re-run, and only below its third attempt.  A job cancelled at its time limit has steps
# and does not count.  Re-running the failed jobs re-runs the real failures of that run too.
#
# Left alone, every run that ended `cancelled`: a run that a person or a newer push cancelled ends so, and a re-run
# would undo the cancel.
# Left alone, every run of a pull request: a re-run of an older one would cancel the newer one (ci.yml's concurrency
# group).  Such a run is re-run by hand: `gh run rerun <id> --failed`.  The rule is in internal/decisions/0016-ci.md.
#
# This workflow can write to Actions, so it is as small and as closed as it can be: no checkout, no action, one step,
# and nothing from the event enters the script except through environment variables.  It takes effect only once it is
# on the default branch.  Guard: scripts/test_ci_rerun.py pins this file whole and runs the step against a stub `gh`.
name: Re-run CI

on:
  workflow_run:
    workflows: [CI]
    types: [completed]

permissions:
  actions: write
  checks: read

jobs:
  rerun:
    name: rerun
    runs-on: ubuntu-26.04
    timeout-minutes: 5
    steps:
      - name: Re-run the jobs that found no runner
        env:
          GH_TOKEN: ${{ github.token }}
          REPO: ${{ github.repository }}
          RUN_ID: ${{ github.event.workflow_run.id }}
          RUN_ATTEMPT: ${{ github.event.workflow_run.run_attempt }}
          RUN_CONCLUSION: ${{ github.event.workflow_run.conclusion }}
          RUN_EVENT: ${{ github.event.workflow_run.event }}
        run: |
          set -euo pipefail
          if [[ ! "$RUN_ID" =~ ^[1-9][0-9]*$ ]]; then
            echo "rerun: refused: the run id is not a number" >&2
            exit 1
          fi
          if [[ ! "$RUN_ATTEMPT" =~ ^[1-9][0-9]*$ ]]; then
            echo "rerun: refused: the run attempt is not a number" >&2
            exit 1
          fi
          if [[ ! "$REPO" =~ ^[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+$ ]]; then
            echo "rerun: refused: the repository is not owner/name" >&2
            exit 1
          fi
          if [[ ! "$RUN_EVENT" =~ ^[a-z_]+$ ]]; then
            echo "rerun: refused: the event of the run is not a plain name" >&2
            exit 1
          fi
          if [[ "$RUN_CONCLUSION" == success ]]; then
            echo "rerun: run $RUN_ID ended in success: nothing to do"
            exit 0
          fi
          if [[ "$RUN_CONCLUSION" == cancelled ]]; then
            echo "rerun: run $RUN_ID was cancelled: it is left as it is"
            exit 0
          fi
          if [[ "$RUN_EVENT" == pull_request ]]; then
            echo "rerun: run $RUN_ID is of a pull request: it is left as it is"
            exit 0
          fi
          if [[ "$RUN_ATTEMPT" -ge 3 ]]; then
            echo "rerun: run $RUN_ID is at attempt $RUN_ATTEMPT: it is left as it is"
            exit 0
          fi

          # one page of 100 jobs; a run with more is refused, never read in part
          jobs="$(gh api "repos/$REPO/actions/runs/$RUN_ID/attempts/$RUN_ATTEMPT/jobs?per_page=100")"
          # the candidates, as `id name`: cancelled, no steps and no runner
          candidates="$(python3 -I -c '
          import json, sys
          page = json.load(sys.stdin)
          if page["total_count"] > 100:
              sys.exit("rerun: the attempt has more than 100 jobs: one page does not hold them")
          for job in page["jobs"]:
              if job["conclusion"] == "cancelled" and not job.get("steps") and not job.get("runner_name"):
                  print(int(job["id"]), "".join(c if " " <= c <= "~" else "?" for c in job["name"]))
          ' <<< "$jobs")"

          # a candidate counts only when GitHub says that no runner took it
          count=0
          while read -r id name <&3; do
            if [[ -z "$id" ]]; then
              continue
            fi
            notes="$(gh api "repos/$REPO/check-runs/$id/annotations")"
            counted="$(python3 -I -c '
          import json, sys
          notes = json.load(sys.stdin)
          print("yes" if any("was not acquired by Runner" in note["message"] for note in notes) else "no")
          ' <<< "$notes")"
            if [[ "$counted" == yes ]]; then
              echo "rerun: never picked up by a runner: $name"
              count=$((count + 1))
            fi
          done 3<<< "$candidates"

          if [[ "$count" -eq 0 ]]; then
            echo "rerun: no job of attempt $RUN_ATTEMPT was left without a runner: nothing is re-run"
            exit 0
          fi
          gh api -X POST "repos/$REPO/actions/runs/$RUN_ID/rerun-failed-jobs"
          echo "rerun: the failed jobs of run $RUN_ID are re-run"
```
