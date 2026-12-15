# test-mutator-ci report 7 (2026-12-15)
Outcome: the four tests of report 6 PASS on frozen/x6, first run, no expect corrected (they were refused on x5, report 6).
Binary [R]: build/cerastes (0d775862...) and build/cerastes-fe (08a8471a...) equal frozen/x6 (sha256 checked).
Run [R]: `run_tests.py -v -j 2` on the four files: 14 passed, 0 failed (4 canaries; native-ok clang 4, GCC 4). `--check-headers`: 9378 of 9378 headers ok, 0 orphan golden files.
Files: tests/memory/lemma_seq_class_list_values.cpp, tests/memory/negative/lemma_seq_class_list_values_wrong.cpp (check @ L48), tests/annotations/seq_class_lemma_field_and_cond.cpp, tests/annotations/negative/seq_class_lemma_field_and_cond_wrong.cpp (check @ L20). Nothing committed; no processes left.
