# test-mutator-g6 report 2 (g7, final)

**Outcome: everything green on g7.** [R] sha256 of build/cerastes (4372e6a574f4) and build/cerastes-fe (4f6a025dbb6a) equal frozen/g7's before the run.
- `run_tests.py -j 5` over test-mutator-g6/files7.txt (129 files: the 126 of report 1 plus pp_char_sep_relex.c, pp_char_sep_relex.cpp, pp_char_sep_harmless.c): 665 passed, 0 failed, 0 skipped, native-ok clang 211, GCC 211; 2 m 45 s (run7.txt). The three new pins and the corrected pp_vaopt_raw_pragma.cpp pass with the expectations as pre-registered/corrected (relex pins: L9 and L10, no correction needed).
- Full `python3 scripts/test_run_tests.py`: Ran 1332 tests in 623 s, OK (skipped=1) (self7.txt).
- `run_tests.py --check-headers`: 8992 of 8992 headers ok, 0 orphan golden files, 1 skipped.
Corrections in this run: none. Corrections of the session: pp_vaopt_raw_pragma.cpp (L12 x2, L13 x2; reason in its header, report 1). Files changed: that test and the three new tests. No process of mine running; nothing committed.
