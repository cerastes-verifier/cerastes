# test-mutator-a report 2 (M4.5f3 session 5, rule R10 tests, step 3)

Written 2026-12-15. **Outcome: everything passes, with no question-160 correction. No expect line of any test was changed after the run.** No process of mine is running.

## The run [R: build/m4.5f3/s5/test-mutator-a/run1.txt]
`python3 scripts/run_tests.py -j 4` once, on 25 files (the 4 re-expected, the 17 new, the 4 relinked `lemma_reject_dropped_semicolon_*`), on the live build equal to `frozen/a`: **103 passed, 0 failed, 0 skipped, native-ok runs: clang 26, GCC 26. Wall time 31.4 s (user 3m59s).**
- The 4 re-expected files PASS in both modes: `lemma_raw_spelling.c` (rejected cerastes-ghost @ L8, native-ok clang and GCC), `lemma_file_scope_ghost.c` (@ L9, native-ok), `negative/lemma_raw_spelling_wrong_ensures.c` (@ L9), `negative/lemma_file_scope_ghost_wrong_ensures.c` (@ L10).
- The 9 `negative/lemma_reject_unanchored_*` files PASS at the registered lines (raw L8, ghost_macro L9 native-ok, hand_assert/_extension/_deprecated L14, hand_assert_extern_c.cpp L10, hand_anchor L8, define_static_assert L10 (c23), define_static_assert_cpp L10 (c++20)). The C++ `#define static_assert` expectation stood (edg-backend's s3.cpp agrees); the UNSURE about the `extern "C"` single-declaration form and about the prefixed forms in the unmeasured mode resolved as registered (one error, `ghost`, at the line).
- The 4 must-verify (`lemma_wrapped_define_l/w/id.c`, `lemma_prefix_extension.c`) PASS in both modes with native-ok on clang and GCC; their 4 `negative/*_wrong_ensures.c` twins PASS (`error postcondition` at the closing `})` line L15/L15/L15/L14): the line through the wrapper macros was right as registered.
- The 4 relinked `lemma_reject_dropped_semicolon_*` PASS (expect lines unchanged).

## Question-160 corrections: none.

## `scripts/run_tests.py --check-headers` [R]
`9236 of 9236 headers ok, 0 orphan golden files, 1 skipped` (the skipped is `tests/differential/verifast`, as before). Green.

## The orchestrator's pre-run items
- (3) The Pins prose of the four `lemma_reject_dropped_semicolon_*` files was rewritten in place (one line each, line counts unchanged: 13, 13, 12, 12; no expect line moved): "with the `;` the spelling is still refused, `ghost`, since the owner's answer of 2026-12-15 (record 0074 item 13 ...); the must-verify control is `lemma_wrapped_define_l.c` (raw files) / `lemma_wrapped_define_w.c` (macro files)".
- (4) `tests/README.md` line 229 corrected (one line): "(`-D` marks a discretionary diagnostic; it is compared like any other: `scripts/run_tests.py` stores the flag (`FeDiag.discretionary`) and never reads it, so an unlisted `#177-D`, `#550-D` or `#951-D` warning needs a `frontend-warning` line.)". Confirmed by reading run_tests.py: `_FE_DIAG_RE` captures `-D` (1561-1565), `FeDiag(..., bool(m.group("disc")))` stores it (1625-1628), and `grep -n discretionary scripts/run_tests.py` finds only the field definition (line 1587); `compare_diags` (1648-1688) filters by severity, tag, line and file only.

## Files (all under tests/; nothing committed)
Changed since report 1: `tests/README.md`; `tests/annotations/negative/lemma_reject_dropped_semicolon_{raw,raw_prefix,macro_prefix,macro_gnu_prefix}.c` (Pins prose, in place). Everything else as in report 1 (4 re-expected, 4 twin relinks, 17 new).
