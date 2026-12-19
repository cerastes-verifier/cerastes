# go-ci (M4.6 session 7, orchestrator): build the design of edg-backend-ci-report-1.md as written

Decisions (section 5 of the report): (1) N = 4 and 4 (`pr_macos = 4`, `pr_linux = 4`); (2) the token table stays out of
the PR tier's `static` (the unsplit PR tier's stage set, no more); (3) an empty share is red, as the nightly's; (4) you
write `check.sh`'s header comment; the orchestrator updates `doc/modules/ROOT/pages/dev/testing.adoc` from your report 2
(say there exactly what changed for a reader of that page); (5) `forall_not_loop_allsame_inverted.c` is not yours.
Every test of section 4, then the proofs of section 4 item 7 and the briefing's step 3; report 2 with the numbers and
the list of files changed. If a guard in `scripts/test_run_tests.py` pins a line you change, stop and report it (that
file is the test-mutator's). Machine share 1; no build of cerastes.
