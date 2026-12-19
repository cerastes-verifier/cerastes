# edg-backend-ci (M4.6 session 7): the push and pull-request jobs in parts (question 656)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `edg-backend-ci`: report
`$S/edg-backend-ci-report-<k>.md`, state `$S/edg-backend-ci-state.md`, scratch `$S/edg-backend-ci/`. **Machine share: 1
verifier run; no build of cerastes is needed (stub sandboxes as session 6 used).** Your files: `.github/workflows/ci.yml`,
`scripts/ci_profile.py`, `scripts/check_parts.py`, `scripts/test_check_parts.py`, `scripts/ci_toolchains.toml`, the CI
guard tests that pin them (wherever session 6 pinned the workflow: find them), `scripts/check.sh` only if the part
selection needs it, and decision 0016's item 15 text (`internal/decisions/0016-*.md`) for the amendment. If the harness
self-test (`scripts/test_run_tests.py`) pins a line you change, say so: it is the test-mutator's file, and the
orchestrator arranges the edit.

**Why.** GitHub cancels a job at six hours (`timeout-minutes: 360`), and a cancelled job reports nothing. CI run
50332903393's Linux job, which runs the PR tier (`CERASTES_CHECK_BASE` set: every static stage, and Silicon only on a
1-in-8 sample of the tests plus every test the push changed), took 5 h 57 min and failed on one 300 s timeout. Session
6 split the **nightly** full check into parts (`b0c98f71`, decision 0016 item 15: `CERASTES_CHECK_PART` = `static`,
`tests-K-of-N`, `long`; the `[parts]` table of `scripts/ci_toolchains.toml`; 9 jobs per macOS and Linux profile on
`schedule` and `workflow_dispatch` only). The owner's answer (a) to question 656 (`internal/questions.md`): give the push
and pull-request jobs the same parts (`tests-K-of-N` of the PR tier beside `static`). Read
`internal/pending/m4.6/s6/ci/` (session 6's reports and both audit reports: Audit CI's blocking B1 was a fail-open part,
`check.sh:58`'s `runs()`) and `git show b0c98f71 --stat`.

**The work:**
1. Design first, in your report 1 (no edit until the orchestrator's go file `$S/go-ci.md`): how a push or pull-request
   job runs `static` plus `tests-K-of-N` with `CERASTES_CHECK_BASE` set; how many parts on push/PR per platform (from
   the measured job time: a part should end well under 4 h; you may add a field to `[parts]`, validated as the others);
   the job count per push; what does not change (the default `check.sh` with no variables, byte-identical stage list;
   the nightly's parts; Windows).
2. **Every part's union is the unsplit run's set, and no part can end green having skipped what it owns** (fail closed:
   a helper error stops the job red, as Audit CI's B1 fix does). A test changed by the push is in exactly one part and
   is run there with Silicon. Prove both with tests in `test_check_parts.py` (the PR-tier selection with parts: union
   equals the unsplit selection, the parts are disjoint, a changed file lands in one part, an empty part is green only
   when it really owns nothing) and the stub-sandbox comparison session 6 used for the default path.
3. Proofs: `test_check_parts.py`; `ci_profile.py matrix --event push|pull_request|schedule|workflow_dispatch` output
   before and after (only push and pull_request change); the CI guard tests; `check.sh` default stage list unchanged
   (stub sandbox, as session 6). Report 2 with the numbers; the orchestrator has it read (20 minutes) before its commit.
