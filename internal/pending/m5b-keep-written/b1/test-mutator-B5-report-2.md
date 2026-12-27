# test-mutator-B5 report 2 (M5b keep-written b1): Commit 2 assembled in W
**STOP: an EXISTING self-test fails with Commit 2's build.** `TwoReadingsDriverTests.test_a_macro_that_reads_the_same_is_accepted_when_stringized` (scripts/test_run_tests.py ~23590),
3 subtests: `sizeof(XSTR(x))` with `#define STR(...) #__VA_ARGS__` / `#define XSTR(...) STR(__VA_ARGS__)`, x = `cerastes_old(a)`, `cerastes_seq_len(s)`, `CERASTES_UNKNOWN(1)`.
base, c1, dev17 accept; dev20 refuses (C3's 2025 rule). Causes: `#__VA_ARGS__` alone (XSTR(abc) is refused too); and, for cerastes_old through `#x`, a cerastes.h macro expanded in the
stringized text (`XS(cerastes_old(a))` refused on dev20 too; `XS(CERASTES_UNKNOWN(1))` accepted). C3's report listed `#__VA_ARGS__` as refused-though-correct.
W set: nothing of drafts/commit2 is missing or differs. Kept my two struct-copy tests (supersets), C3's two not added.
run_tests (W/build): 171 files, 316 runs passed, 1 failed (warning line missing in the new pin; added, passes). check-headers 15023 ok; format.sh --check, check_paths ok.
run_selftests (once, 8 jobs): 2 units failed: the one above (test_run_tests 1579 run, 3 failures) and test_mutate.ValidateTests, caused by MY set and fixed
(constant_written_forms.cpp:25 `no_pointer` had no mutation target: added a check; rerun 5 passed, class OK). All other suites 0 failures (lint_viper 3302, lint_mutate 207, ...).
Added since report 1: tests/scalar/negative/reject_constant_prefixed_length_wrong.cpp (L"ab", u8"ab", R"(ab)", "??="; warning trigraph_ignored; base accepts all four).
Changed since: tests/scalar/constant_written_forms.cpp L25. Both also in drafts/commit2/. Nothing for `"%"PRId64` (2029 open).
Note, not mine: W shows `D internal/pending/m5b-keep-written/b1/drafts/commit2-e1.diff.xz`. Counsel 0 of 3. Nothing of mine is running.

## Addendum (dev21 source in W, W/build of 17:00): the widened rule
134 runs of the constant_* and reject_constant_* files: 0 failed. TwoReadingsDriverTests 5 of 5; --check-headers 15023 ok. The prefixed-literal file holds.
Added to constant_written_string_lengths.c (+ twin, 4 marked claims): STR(a, b) 5, XSTR(abc, d) 7, XSTR(cerastes_old(a)) 39 (gcc 16, clang 21, C and C++).
Must-fail: XSTR(+EMPTY +) and `, ##__VA_ARGS__` in reject_constant_stringized_space_wrong.c; XSTR(NULL) in reject_constant_system_macro_length_wrong.c.
Copied to drafts/commit2/. No test for 2032. Not run again: run_selftests.
