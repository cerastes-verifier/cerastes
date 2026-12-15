# test-mutator-a state (s5)
- Steps 1 and 2 DONE (files written, no run_tests.py run, no process of mine running). Report 1 written: test-mutator-a-report-1.md.
- NEXT (step 3, only on the orchestrator's go once frozen/a is in place and live build/ equals it): `scripts/run_tests.py -j 4` once, timed, on the 4 re-expected files and the 17 new files listed in report 1; then `scripts/run_tests.py --check-headers`. Report; do not fix unexplained failures.
- Generator (scratch): build/m4.5f3/s5/test-mutator-a/gen.py writes the new files (do not rerun: it overwrites; hand edits go in the files).
- Files changed: see report 1 (4 re-expected, 4 twin: relinks, 17 new).
