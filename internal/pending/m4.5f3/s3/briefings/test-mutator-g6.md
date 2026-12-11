# test-mutator (a fresh instance), M4.5f3 session 3: the last test run before Commit 5, on the frozen build `g6`

Read first: `build/m4.5f3/s3/briefings/common.md` (rules for every agent; never call the `advisor` tool; never
commit); `tests/README.md`; your predecessor's state `build/m4.5f3/s3/test-mutator-g-state.md` and its reports 7 and 8
(`build/m4.5f3/s3/test-mutator-g-report-7.md`, `-8.md`: the file lists `build/m4.5f3/s3/test-mutator-g/files5.txt`, the
four Audit G5 tests, the three mutation-lane tests); the edg-backend's report on `g6`
(`build/m4.5f3/s3/edg-backend-p5-report-1.md`). Your files: `tests/` (new tests of this session only: a correction of a
new test's `expect:` form or line under question 160, with its reason in the header), the harness only with the
orchestrator's word. **Machine share: 5 verifier runs.** Role name `test-mutator`: report
`build/m4.5f3/s3/test-mutator-g6-report-1.md`, state `build/m4.5f3/s3/test-mutator-g6-state.md`.

**The run (the orchestrator has started no other runner; nobody builds):** check that `build/cerastes` and
`build/cerastes-fe` equal `build/m4.5f3/s3/frozen/g6/`'s (sha256), then once, `-j 5`: `python3 scripts/run_tests.py`
over `files5.txt`, the four Audit G5 tests (`tests/annotations/negative/pp_vaopt_raw_pragma.cpp`,
`tests/annotations/pp_raw_string_harmless.cpp`, `tests/annotations/pp_gnu_comma_paste.c`,
`tests/annotations/negative/pp_gnu_comma_paste_precondition.c`), the three mutation-lane tests
(`tests/annotations/negative/ghost_init_element_range_low.c`, `tests/memory/negative/ghost_getter_check_wrong.c`,
`tests/annotations/negative/ghost_loop_havoc_check.c`) and any pin the edg-backend's report names as new; then the full
`python3 scripts/test_run_tests.py` to its end; `run_tests.py --check-headers`. **A verify test that fails or a
must-fail test that verifies: report at once, correct nothing.** Write the report (counts, time, every correction with
its reason) and hand back.
