# test-mutator report 16: the full harness self-test (2026-12-10)

Outcome: **`python3 scripts/test_run_tests.py`: Ran 1320 tests in 528.5 s, OK (skipped=1)** [R, test-mutator/harness-selftest.log; real 8m48.7s, user 21m, started about 21:41 UTC after the mutation lane ended]. No failure. The one skip is the log's single `s` (a test that skips by its own condition, not examined by me [I]). One run, on build/cerastes = frozen/a4 (9b41de3d0922c6ef). `python3 scripts/run_tests.py --check-headers` afterwards: 8775 of 8775 headers ok, 0 orphan golden files (the wur twins present). No process left.
