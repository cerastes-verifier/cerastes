# test-mutator-g6 state (M4.5f3 s3)
Done on g6: run_tests -j5 over files-abs.txt (126 files, 657 passed 0 failed, 2m42s, 19:02-19:05 UTC; build verified = frozen g6 at start). pp_vaopt_raw_pragma.cpp corrected (4 expects: L12 x2, L13 x2; reason in header).
Orchestrator word (Audit G6, g7 coming): stopped my self-test (killed, g6 half-run, not counted). New tests written: negative/pp_char_sep_relex.c (c23), .cpp (c++20) (expect @ L9, L10, pre-registered, UNSURE), annotations/pp_char_sep_harmless.c (CAT3(L, , 'a'), verified; passes on g6 and on the in-progress tree build).
NOTE: build/cerastes(-fe) changed at 19:10 UTC (not g6 any more: cerastes 06397e63..., fe 59c2d471...); runs after that are on the in-progress g7 tree.
Next: on the orchestrator's word that g7 is cut: sha check vs frozen/g7, run_tests -j5 over test-mutator-g6/files-abs.txt + 3 new tests, full test_run_tests.py, --check-headers, write report test-mutator-g6-report-2.md.
Files changed: tests/annotations/negative/pp_vaopt_raw_pragma.cpp (expects+header), new tests/annotations/negative/pp_char_sep_relex.{c,cpp}, tests/annotations/pp_char_sep_harmless.c. No process running of mine.
frozen/g7 appeared 19:15 UTC (cerastes 4372e6a574f4, fe 4f6a025dbb6a) but no word that it is cut: nothing run on g7. Handed back 19:25 UTC; a fresh run starts from this file.
g7 run done, report 2 written; nothing running.
