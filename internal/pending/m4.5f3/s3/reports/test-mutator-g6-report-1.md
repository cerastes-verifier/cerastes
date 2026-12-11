# test-mutator-g6 report 1 (interim, on g6; Audit G6 superseded g6 by g7)

**Outcome: the g6 run of everything in the briefing is clean: 657 passed, 0 failed, 0 skipped (native-ok runs clang 209, GCC 209), 2 m 42 s, `-j 5`, over 126 test files (files5.txt + the 4 Audit G5 tests + the 3 mutation-lane tests; list `test-mutator-g6/files-abs.txt`, output `test-mutator-g6/run.txt`). [R] sha256 of build/cerastes and build/cerastes-fe equalled frozen/g6 (3212ec2f..., 197db21...) before the run.** The full test_run_tests.py was started and killed on the orchestrator's word (partial, not counted); --check-headers not run on g6.

## Correction (question 160)
`tests/annotations/negative/pp_vaopt_raw_pragma.cpp`: expects were one error at L9; now four lines `rejected cerastes-preprocessor_state_change` at L12, L12, L13, L13. Reason (in its header): g6 reports two rules per `#define` line (the paste onto `__VA_OPT__` and the `_Pragma` in the raw string); the harness compares multisets of (tag, line) (tests/README.md: "a repeated line expects a repeated diagnostic"), so a repeated expect line; the three added expect lines moved the `#define F`/`#define G` lines from L9/L10 to L12/L13. Passed in the g6 run [R: run.txt].

## New pins from Audit G6 (pre-registered, UNSURE until g7)
- `tests/annotations/negative/pp_char_sep_relex.c` (mode c23) and `.cpp` (c++20): the auditor's x01 text; `rejected cerastes-preprocessor_state_change` at L9 (`#define F`) and L10 (`#define G`); no native-ok (gcc/clang refuse the paste). Twin: pp_char_sep_harmless.c.
- `tests/annotations/pp_char_sep_harmless.c` (both modes, native-ok, verified): `CAT3(L, , 'a')` (L ## 'a' = `L'a'`, one valid token) in the same macro layout.
- [R] Passed on the tree build as it stood at 19:12 UTC (build/cerastes 06397e63..., build/cerastes-fe 59c2d471...: both rebuilt at 19:10:53 UTC, NOT g6): the two relex tests refuse at L9 and L10, the harmless twin verifies (also verified on g6 for the harmless form, probes test-mutator-g6/p/h_{L,u8,u}.c). [R] On the same tree the auditor's x01 probe is refused at its lines 3 and 4 when run with that build; on g6 (audit worktree's build, same sha as frozen g6) it verified, as the auditor reported.
- Note [R]: the tree's build/ changed at 19:10 UTC while my full self-test was running, so that partial self-test run is on a mixed build and means nothing.

Files changed: the three new tests, pp_vaopt_raw_pragma.cpp. No process of mine is running. Owed on g7: files-abs.txt + the 3 new tests (-j 5), full test_run_tests.py, --check-headers.
