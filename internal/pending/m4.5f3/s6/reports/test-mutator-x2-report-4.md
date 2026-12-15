# test-mutator-x2 report 4: two doc examples for the class (annotations "Ghost sequences")

2026-12-15 (about 14:35 UTC). [R] throughout. build/cerastes still equals frozen/x3 (sha256 daaaf7d7...). No process left.

## Files (both new, under doc/modules/ROOT/examples/annotations/; nothing else edited)
1. `seq_class.cpp` (35 lines): `// expect: verified`, `// expect: native-ok`, `// mode: c++20`; tag `source` around the whole program (include, `seq_sum` over `cerastes::seq<int>` with `s.empty()`, `s.front()`, `s.subseq(1)`, `CERASTES_DECREASES(s.size())`; `split_joins` with `first(n)`, `+`, `==`, `subseq(n)`; `sum_of_c(cerastes_seq(int) c)` calling `seq_sum(c)`, the implicit conversion in; `same_length` with `cerastes_seq_len(s.c_seq())`, the conversion out). Derived from tests/annotations/seq_sum_class.cpp, seq_take_drop_cat_class.cpp and seq_class_mixed_spelling.cpp. The tagged region is 29 lines (a few over ~30 would be the include lines; drop `same_length` if the page wants it shorter, nothing else depends on it).
2. `seq_class_back_error.cpp`: `// expect: error overflow @ L11`, `// mode: c++20`; tag `source` around the include and `last_element(s)` with `requires(s.size() < 1000000)` and `return s.back();` (line 11; no `// <- here`, as the existing `seq_at_out_of_bounds_error.c` has none). Derived from tests/annotations/negative/seq_class_back_empty.cpp. No `native-ok` (the C error example has none).

## Checks
- Native: both compile in g++-16 and clang++-21 with the harness flags against the real include/cerastes.h [R].
- `python3 scripts/run_tests.py -j 2` on the two files: `6 passed, 0 failed` (seq_class.cpp verified, native-ok clang and GCC; seq_class_back_error.cpp the one error) [R].
- `python3 scripts/check_doc_examples.py` (no --html): the only two problems are `orphan example: no page includes it` for these two files, to be cleared when the page includes them (`include::example$annotations/seq_class.cpp[tag=source]` and `...seq_class_back_error.cpp[tag=source]`); 29 pages, 545 source blocks, 494 examples otherwise clean [R].

## The error text for the page (`build/cerastes verify doc/modules/ROOT/examples/annotations/seq_class_back_error.cpp --std=c++20`, exit 1)
```
doc/modules/ROOT/examples/annotations/seq_class_back_error.cpp:11: error: overflow: unsigned `unsigned long` subtraction may overflow (cerastes does not wrap)
```
(The path is the one the run prints; the page's convention for the path in quoted output is the orchestrator's.) The success run prints nothing.
