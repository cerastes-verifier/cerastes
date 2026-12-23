# edg-backend-679 report 1 (M4.6 session 11, question 679): `ambiguous_source_text`, on c2

**Outcome.** Built to the record's current "The rule for them" (parts (1) to (6), with the floor and the lone-`%` clause), frozen as
`build/m4.6/s11/frozen/c2` (README, SHA256SUMS), driver self-test 783/783, `format.sh --check` 141 files conform [R]. c1 is snapshot A;
c2 = c1 plus the `-D` macro-text fix, its diff `build/m4.6/s11/edg-backend-679/c2-vs-snapA.diff` (284 lines) [R]. No commit.
Marks: [R] produced by a command or read this session; [I] inferred.

## Need from you
1. **Question 684 (already with the owner):** `tests/scalar/negative/config_read_command_line_paste_gate_utf8.c` (c23, c++20) now gives
   `ambiguous_source_text` with no position instead of `config_macro_read @ L10` [R]. The one existing test that changes; untouched.
2. **test-mutator:** two new verify tests are refused, correctly per the floor [R]:
   `tests/scalar/source_include_forward_slash_skipped_group.c` L12 (a backslash in a line comment after `#include "a.h"`) and
   `tests/scalar/source_warning_comment_closed.c` L13 (`#warning hello // /*`). All other `tests/scalar/**/source_*` give their
   expected tag and line (hook runs, tags and lines only; warnings and `native-ok` not checked) [R].
3. **User page** (`verifying.adoc`, "Text that compilers read differently"), sentences the code does not make true [R]:
   - Missing, and a user will meet it: **a `-D` macro may hold only ASCII outside its literals** (the front end reads its bytes one
     at a time).
   - "a character that is not part of a name for all the compilers": the list is shorter than that. Also refused although all three
     may take them: combining marks (a decomposed `é`), digits outside ASCII, Devanagari vowel signs, Thai, polytonic Greek,
     fullwidth and supplementary-plane letters, emoji. Better: "a character outside ASCII that is not one of the letters cerastes
     lists (Latin, Greek, Cyrillic, Armenian, Hebrew, Arabic, Devanagari, Georgian letters, kana, CJK ideographs, Hangul)".
     Any universal character name is refused, not only `\u00e9`.
   - "a `/*` comment that does not close" / "also a backslash": the rule reads raw bytes, so a `/*` or `\` inside a `//` comment or
     a string on such a line is refused too (that is item 2).
   - "after the end of a comment that began further up": a raw string literal too.
4. **encoding.md:** one bullet added under the preprocessor scan section, after "The shared reader's digit separator" [R].

## Holes found while building (all fixed; each reached "verified" on frozen/base, older than session 11)
- Clang splits `\u00d7qqqq` (a UCN of no name character) from the name; EDG and gcc do not: computed `#include`, verified 1, clang
  returns 0 (`edg-backend-679/pr/h_uinc.c`). Now (4)(a).
- `#define CAT(a,b) a##b` with `#if CAT(%, :)cpu(x86_64)`: gcc true, EDG false (`pr2/p1.c`, three preprocessors). Now (6)'s lone `%`.
- **The front end reads a `-D` value's bytes one by one outside literals**: `-DX=ê` with `int Ãª = 1; int ê = 0; return X;`
  verified `r == 1`; gcc and clang return 0 (`pr2/dd.c`). Fixed in c2. Literals in `-D` values are read as the compilers read them
  (checked: `u'é'`, `L'é'` = 0xE9; `"é"`, `R"(é)"`, `U"é"` bytes and sizes; a computed `#include` of `é.h`) [R], so they stay
  accepted. `-Dé=1` (a name) was already refused by the driver.
- Also in c1, fixed in c2: the IL writes a source macro's `é` as `\u00e9`, so c1 refused `#define N größe`. An own-file macro is now
  left to the file scan; a system macro's `\uXXXX` is decoded and judged by the letter table.

## Built
- `src/backend/pp_scan.{h,cpp}`: `pp_ambiguities` (file) and `pp_macro_ambiguities` (macro text of no verified file): five
  `LineReading`s through one lexer (`read_line_ends`), states compared at each newline and at the end; `check_line_floor` on the
  spliced bytes, independent of the lexer; CR and NUL on the bytes as written; `name_letter` (26 ranges); one finding per line.
  `read_identifiers` and `pp_raw_scan` are byte-for-byte as at `c220ed2e`.
- `annotation_checks.cpp`: called in the own-file loop (both modes), `report_ambiguous_macros` for macro texts; the false "nothing
  is reported here" comment fixed. `diagnostics.def`: the tag. `selftest.cpp`: `test_ambiguous_source_text`.

## Choices you should know (mine, each fail closed or neutral)
- **Old (5), name splitting: removed** (subsumed by (4)(a); it was about 70 lines in the identifier reader).
- Parts (1) and (4) are reported only for a file whose identifiers were read and that has no unterminated literal (both already
  refusals), so a program refused today keeps exactly its errors. (2), (3), (5), (6) always.
- One error per line; where several apply: (3), floor, (6), (5), (4), (1).
- The floor takes a `#` for a directive after any `*/` on a line too (over-refusal only).
- The letter table is a curated subset of the sweep's (every entry: joined by all three in c23 and c++20, `-E`, and a valid first
  character of a name in all three, compile mode: 40,460 candidates, 0 errors; the table is a subset of them) [R].

## Proofs
- Repository sweep (9,854 files, the file scan): refused only the new `source_*` tests, the doc example and the two of item 2; the
  lone-`%` clause flips nothing [R]. (File scan unchanged from c1 to c2.)
- System headers: a C file with 38 standard and POSIX headers and a C++ file with 73 libc++ headers reach Viper on c2: no system
  macro is refused [R].
- Tests `tests/annotations/negative/pp_*`, `tests/scalar/negative/config_read_*`: 207 runs, base and c2 equal except item 1 [R].
- `#pragma GCC/clang dependency` (not covered; verify refuses the line). The front end's errors under `verify` (frozen/base) [R]:
  `"h_dep.c", line 1: error #161-D: unrecognized #pragma` (`#pragma clang dependency <a//b> /*`) and
  `"h_gdep.c", line 1: error #1675-D: unrecognized GCC pragma` (`#pragma GCC dependency <a//b> /*`). The system-header marker and a
  linemarker, which would hide them, are refused in verified files.
- Not run: `scripts/check.sh`, `run_tests.py`, the harness self-test, the vir and walk/checks self-tests, `build_docs.sh`.
- `ninja` prints "premature end of file; recovering" on every build of `build/cmake` (its log or deps file was cut off at some point
  before; every build ended rc 0) [R].

## Probe outcomes, before and after (hook runs; VIPER = reached Viper; AMB = ambiguous_source_text; TAG@LINE)
The files still at VIPER read alike in the three compilers or need a `-D` not given here (q01, q06, q07a-d/g/h/k, the controls:
`return` value compared with three `-E` runs) [R].

| file (under build/m4.6/s11/) | before (frozen/base) | after (frozen/c2) |
|---|---|---|
| probes-a3/p/cr1_comment.c | VIPER | AMB@2 AMB@3 AMB@4 |
| probes-a3/p/cr2.cpp | VIPER | AMB@2 |
| probes-a3/p/cr2_nomacro.c | VIPER | AMB@2 |
| probes-a3/p/cr2s_assert.c | VIPER | AMB@2 |
| probes-a3/p/cr3_counter.c | VIPER | AMB@2 |
| probes-a3/p/g1_cr_splice.c | #14-D@3 #52-D@2 #7@3 | #14-D@3 #52-D@2 #7@3 |
| probes-a3/p/k1_hdr.c | VIPER | AMB@3 |
| probes-a3/p/k2_digsep.c | VIPER | AMB@3 |
| probes-a3/p/k2_digsep.cpp | VIPER | AMB@3 |
| probes-a3/p/k3_control_visible.c | #20@9 | #20@9 |
| probes-a3/p/q01_triple_quote.c | VIPER | VIPER |
| probes-a3/p/q01c_control.c | VIPER | VIPER |
| probes-a3/p/q02.cpp | VIPER | AMB@3 |
| probes-a3/p/q02_skipped_include.c | VIPER | AMB@3 |
| probes-a3/p/q02e.cpp | VIPER | AMB@3 |
| probes-a3/p/q02e_edg_reading.c | VIPER | AMB@3 |
| probes-a3/p/q02k2_counter_live.c | preprocessor_state_change@10 | AMB@3 preprocessor_state_change@10 |
| probes-a3/p/q02k3_counter_hdr.c | VIPER | AMB@3 |
| probes-a3/p/q02k_counter.c | VIPER | AMB@3 |
| probes-a3/p/q03a_raw_c.c | #20@2 #65@2 #8@2 | #20@2 #65@2 #8@2 |
| probes-a3/p/q04_undef_sys_paste.c | config_macro_read@3 | config_macro_read@3 |
| probes-a3/p/q04c_control.c | config_macro_read@3 | config_macro_read@3 |
| probes-a3/p/q05_cmdline_undef.c | #59@2 | #59@2 |
| probes-a3/p/q05c_control.c | #59@2 | #59@2 |
| probes-a3/p/q06_cmdline_body.c | VIPER | VIPER |
| probes-a3/p/q06k_counter_body.c | #20@3 | #20@3 |
| probes-a3/p/q07a.c | VIPER | VIPER |
| probes-a3/p/q07b.c | VIPER | VIPER |
| probes-a3/p/q07c.c | VIPER | VIPER |
| probes-a3/p/q07d.c | VIPER | VIPER |
| probes-a3/p/q07e.c | #1574@12 | #1574@12 |
| probes-a3/p/q07e.cpp | #1574@12 | #1574@12 |
| probes-a3/p/q07ek.cpp | VIPER | AMB@3 |
| probes-a3/p/q07ek_counter_digsep.c | VIPER | AMB@3 |
| probes-a3/p/q07ekc_control.c | VIPER | VIPER |
| probes-a3/p/q07f.c | VIPER | AMB@3 |
| probes-a3/p/q07g.c | VIPER | VIPER |
| probes-a3/p/q07h.c | VIPER | VIPER |
| probes-a3/p/q07i.c | VIPER | AMB@3 |
| probes-a3/p/q07j.c | #37@2 | #37@2 |
| probes-a3/p/q07k.c | VIPER | VIPER |
| probes-a3/p/q07l.c | #1574@12 | #1574@12 |
| probes-a3/p/q07m.c | #1574@12 | #1574@12 |
| probes-a3/p/q07n.c | #1574@12 | #1574@12 |
| probes-a3/p/q07o.c | #37@2 | #37@2 |
| probes-a3/p/q07v_value.c | VIPER | AMB@3 |
| probes-a3/w/k4_qheader.c | VIPER | AMB@2 |
| probes-a3/w/w1_warning.c | #36@10 | #36@10 |
| probes-a3/w/w1b_warning.c | VIPER | AMB@2 |
| probes-a3/w/w2_qheader.c | VIPER | AMB@2 |
| probes-a3/w/w2_qheader.cpp | VIPER | AMB@2 |
| probes-a3/w/w3_pragma_once.c | #36@10 | #36@10 |
| probes-a3/w/w4_warning_apos.c | preprocessor_state_change@2 | AMB@2 preprocessor_state_change@2 |
| probes-a3/inc/i1.cpp | VIPER | AMB@4 |
| probes-a3/inc/i1_times_direct.c | VIPER | AMB@4 |
| probes-a3/inc/i1c_control.c | config_macro_read@4 | config_macro_read@4 |
| probes-a3/inc/i1s_assert.c | VIPER | AMB@4 |
| probes-a3/inc/i2_times_counter.c | VIPER | AMB@4 |
| probes-a3/inc/i2c_control.c | preprocessor_state_change@4 | preprocessor_state_change@4 |
| probes-a3/inc/i2s_assert.c | VIPER | AMB@4 |
| probes-a3/inc/i3.cpp | config_macro_read@5 | AMB@5 |
| probes-a3/inc/i3_times_gate.c | config_macro_read@5 | AMB@5 |
| probes-a3/inc/i3c_control.c | config_macro_read@5 | config_macro_read@5 |
| probes-a3/inc/i3g_gate_open.c | config_macro_read@6 | AMB@6 |
| probes-a3/inc/i4_trailing.c | VIPER | AMB@4 |
| il-analyst-679/probe/h1.c | VIPER | AMB@2 |
| il-analyst-679/probe/h10.c | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/h11.c | #1675-D@1 | #1675-D@1 |
| il-analyst-679/probe/h2.c | VIPER | AMB@2 |
| il-analyst-679/probe/h9.c | VIPER | AMB@1 |
| il-analyst-679/probe/hb00.c | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb01.c | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb02.c | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb03.c | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb04.c | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb05.c | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb06.c | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb07.c | preprocessor_scan_incomplete@1 | preprocessor_scan_incomplete@1 |
| il-analyst-679/probe/hb08.c | no diagnostic (nothing to verify) | no diagnostic (nothing to verify) |
| il-analyst-679/probe/hb09.c | no diagnostic (nothing to verify) | no diagnostic (nothing to verify) |
| il-analyst-679/probe/hb10.c | no diagnostic (nothing to verify) | no diagnostic (nothing to verify) |
| il-analyst-679/probe/hb11.c | no diagnostic (nothing to verify) | no diagnostic (nothing to verify) |
| il-analyst-679/probe/h1.cpp | VIPER | AMB@2 |
| il-analyst-679/probe/h3.cpp | VIPER | AMB@2 |
| il-analyst-679/probe/h4.cpp | VIPER | AMB@1 |
| il-analyst-679/probe/h5.cpp | VIPER | AMB@2 |
| il-analyst-679/probe/h6.cpp | VIPER | AMB@2 |
| il-analyst-679/probe/h7.cpp | #20@3 | #20@3 |
| il-analyst-679/probe/h8.cpp | VIPER | AMB@6 |
| il-analyst-679/probe/h9.cpp | error #1696 | error #1696 |
| il-analyst-679/probe/h9.cpp.min.cpp | error #1696 | error #1696 |
| il-analyst-679/probe/hb00.cpp | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb01.cpp | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb02.cpp | #37@1 | #37@1 |
| il-analyst-679/probe/hb03.cpp | #37@1 | #37@1 |
| il-analyst-679/probe/hb04.cpp | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb05.cpp | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb06.cpp | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hb07.cpp | preprocessor_scan_incomplete@1 | preprocessor_scan_incomplete@1 |
| il-analyst-679/probe/hb08.cpp | no diagnostic (nothing to verify) | no diagnostic (nothing to verify) |
| il-analyst-679/probe/hb09.cpp | no diagnostic (nothing to verify) | no diagnostic (nothing to verify) |
| il-analyst-679/probe/hb10.cpp | no diagnostic (nothing to verify) | no diagnostic (nothing to verify) |
| il-analyst-679/probe/hb11.cpp | no diagnostic (nothing to verify) | no diagnostic (nothing to verify) |
| il-analyst-679/probe/hr00.cpp | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hr01.cpp | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hr02.cpp | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hr03.cpp | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hr04.cpp | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hr05.cpp | no diagnostic (nothing to verify) | AMB@2 |
| il-analyst-679/probe/hr06.cpp | no diagnostic (nothing to verify) | AMB@2 |
| orch-probe/f1.c | no diagnostic (nothing to verify) | AMB@3 |
| orch-probe/f1b.c | no diagnostic (nothing to verify) | AMB@3 |
| orch-probe/f1c.c | no diagnostic (nothing to verify) | AMB@2 |
| orch-probe/f1d.c | no diagnostic (nothing to verify) | no diagnostic (nothing to verify) |
| orch-probe/f2.c | no diagnostic (nothing to verify) | AMB@2 |
| orch-probe/f2b.c | no diagnostic (nothing to verify) | AMB@2 |
| orch-probe/f3.c | error #1696 | error #1696 |
| orch-probe/f3b.c | no diagnostic (nothing to verify) | AMB@2 |
| orch-probe/f3c.c | error #1696 | error #1696 |
| orch-probe/f3d.c | #36@5 | #36@5 |
| orch-probe/f5.c | no diagnostic (nothing to verify) | AMB@1 |
| orch-probe/v1.c | VIPER | AMB@4 |
| orch-probe/v2.c | #36@6 | #36@6 |
| orch-probe/v3.c | error #1696 | error #1696 |
| orch-probe/f1.cpp | no diagnostic (nothing to verify) | AMB@3 |
| orch-probe/f2.cpp | no diagnostic (nothing to verify) | AMB@2 |
| orch-probe/f4.cpp | no diagnostic (nothing to verify) | AMB@2 |
| orch-probe/f4b.cpp | no diagnostic (nothing to verify) | AMB@2 |
| orch-probe/f4c.cpp | no diagnostic (nothing to verify) | AMB@2 |
| orch-probe/f8.cpp | no diagnostic (nothing to verify) | no diagnostic (nothing to verify) |
| orch-probe/f8b.cpp | no diagnostic (nothing to verify) | no diagnostic (nothing to verify) |
