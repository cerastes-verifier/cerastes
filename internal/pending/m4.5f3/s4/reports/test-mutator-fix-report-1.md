# test-mutator-fix report 1
PASS. tests/annotations/negative/seq_macro_define_lemma.c: L10 now `#define CERASTES_LEMMA(...) CERASTES_LEMMA_ANCHOR_`; L6 comment updated; no expect line touched.
run_tests.py on the file: 10 passed, 0 failed (c23 and c++20; native-ok clang 2, GCC 2).
run_tests.py --check-headers: 9195 of 9195 headers ok, 0 orphan golden files.
Other files in tests/ or doc/ that #define/#undef CERASTES_LEMMA or CERASTES_LEMMA_ANCHOR_: none.
