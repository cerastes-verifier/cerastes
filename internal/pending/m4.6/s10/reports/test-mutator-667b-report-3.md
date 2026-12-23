# test-mutator-667b report 3: the wider gate (c6) predicted, Audit A2's pins written, the reader generator prepared (no runner, no Silicon)

**Outcome.**
1. **One predicted flip of an existing test, the owner's: `tests/annotations/pp_paste_ident_outer_harmless.c`** (expects `verified`, `native-ok`, both modes)
   becomes `rejected cerastes-config_macro_read` under c6 if the reach is rooted in the raw runs of comments too. [I: model of the rule, not a run]
   See section 1. Nothing else flips.
2. Ten pins written (section 2), `--check-headers` green; the three controls were probed on c5 (hook) and are refused as the audit says.
3. The generator of job 3 is written and was previewed on c5: 1336 shapes x 4 (name, language), 2224 live shapes, **exactly the audit's 8 cases pass c5**
   (the e01/e02 shape and e03, C and C++, both names); no other passed. A second, larger random sample (7000 shapes) is generating; see section 3 for what is in.

## 1. Job 1 again, with the wider gate [I]
Model (`$S/test-mutator-667b/predict.py`, `PREDICT_RAW=1 PREDICT_LM=1`): the gate opens when `##` or `%:%:` occurs in the spliced raw text of the file or a
quoted include (comments, literals, skipped groups included), in a `-D` body, or in the text of a macro the fixpoint reaches; the pool is every raw run of
`[A-Za-z_0-9$ bytes>=0x80]` of that text **including comments and strings**; reachable = a name in the pool or a concatenation of >= 2 pool tokens; a reached
macro adds its body's runs. **The macro table is now per file, not the union**: `cerastes-fe --list_macros` of the frozen c5 over the file's own
`#include <...>` set (100 distinct sets; `$S/test-mutator-667b/lm/`), which removes the false reach of the union table (the earlier union run made the
closed-gate must-verify look open through ncurses and glibc names). Targets: the 213 names and the tainted names of that table.
Result (`predict-raw-all.txt`): 9747 files, **65 gates open** (c5-model: 58). Newly open: the files whose comments or literals hold `##`/`%:%:`
(`pp_dquote_alone.c`, `pp_lone_quote_alone.c`, `pp_nonlone_quote_alone.c`, `pp_prefixed_quote_alone.c`, `lit_reject_has_include*.c` x5, `reject_has_include.c`):
none forms a name, or all are rejected earlier by another tag.
Files with a formed name, by expectation:
* **FLIP: `tests/annotations/pp_paste_ident_outer_harmless.c`** (`verified`): forms `__EDG__` (`__` + `EDG` + `__`), `__clang__` (`__` + `clang` + `__`), `__cpp_exceptions`
  (`__`, `c`, `pp_`, `exception`, `s`), `fromfp` (`from`, `f`, `p`). Every piece is a run in the file's own **comments** (L4 and L5 of the header: "`__ ## f ## _alias`",
  "EDG checks the pastes", "the pool", ...) or in its macro text (`pre`, `post`, `p`). The file has `##` in its own `#define`s (L11 to L14), so its gate was open under c5 too and
  formed nothing: the flip is caused by rooting the pool in comment words. If c6 roots the reach in raw runs outside comments (or only in the runs of text and
  literals the reader may have misread), the flip does not happen: **question for you: are comment runs roots?** If they are, the owner decides this test
  (the pieces sit in comments, so the error line would be a comment line, L4: an odd error line for a user), and so any ordinary program with a paste macro
  and a comment that holds `__` and `EDG` is refused.
* Already refused by an earlier check (config reports last, so no change): the `pp_*` negatives of the preprocessor channel (`preprocessor_state_change`): `pp_counter_paste*.c`,
  `pp_formed_quote_relex.c`, `pp_has_attr_pragma.cpp`, `pp_lone_quote_relex.cpp`, `pp_paste_chain_params.c`, `pp_paste_middle_*.c`, `pp_pragma_paste.c`,
  `pp_system_abs_path.c`, `pp_system_regex_paste.c`; `lit_reject_has_include_next{,_pasted}.c`, `lit_reject_has_include_pasted_code.c` (`unsupported_expression`).
* This item's own: `lit_has_paste_not_a_file_query{,_wrong}.c` (adds `__has_attribute`, same lines, already refused), the `config_read_paste_*`, `config_read_command_line_paste_*`
  and `config_read_paste_one_letter_names.c` pins (all expected refused). The closed-gate must-verify `config_no_paste_one_letter_names.c` and every doc example: gate closed.
* vlibc's 3 sources: gate closed.
Limits: the per-file table is c5's front end's, one include set per file (not `-D` flags); a raw run of a user header named in `#include "..."` is followed, one found
through `-I` is not; over-approximate on the include set, so a gate seen open may be closed.

## 2. Job 2: Audit A2's pins [R: files written, `--check-headers` 11013 of 11013; the three controls probed on c5 by the hook]
Generator `$S/test-mutator-667b/gen2.py` (do not rerun after hand edits). All `twin:` to `tests/scalar/config_own_macro_ifdef.c` (C++: `tests/annotations/config_own_macro_cpp.cpp`;
the `__COUNTER__` pair: `tests/annotations/pp_counter_in_comment_string.c`); `mode: c23, c++20` and `native-ok` except the `.cpp` (`c++20`). Expected lines count the 6 header lines.
| file | audit probe | expected | reading |
|---|---|---|---|
| `tests/scalar/negative/config_read_hidden_paste_dollar_digsep.c` | d01 | `config_macro_read @ L10` | route (b) at the `#if` (pieces `__OPTI`, `MIZE__`) |
| `tests/scalar/negative/config_read_hidden_paste_utf8_digsep.c` | d02 | `config_macro_read @ L10` | same, `0'<U+00E9>'` |
| `tests/scalar/negative/config_read_hidden_paste_value_dollar.c` | d03 | `config_macro_read @ L10` | `a ## b` value form: route (b), (c) at the same line: one error |
| `tests/annotations/negative/config_read_hidden_paste_dollar_digsep.cpp` | d01.cpp | `config_macro_read @ L10` | C++20 |
| `tests/scalar/negative/config_read_hidden_paste_control.c` | d00 | `config_macro_read @ L10` | control, blanks; **c5: refused L10 [R]** |
| `tests/scalar/negative/config_read_hidden_direct_digsep.c` | e01 | `config_macro_read @ L9` | direct read of `__OPTIMIZE__` |
| `tests/scalar/negative/config_read_hidden_direct_control.c` | e00 | `config_macro_read @ L9` | control; **c5: refused L9 [R]** |
| `tests/scalar/negative/config_read_hidden_direct_dollar_number.c` | e03 | `config_macro_read @ L9` | **UNSURE of the tag**: both readings -> direct read; a refusal of the unfixable shape -> `preprocessor_scan_incomplete`. First run on c6 decides; correction with the reason in the header (question 160) |
| `tests/annotations/negative/pp_counter_hidden_digsep.c` | e02 | `preprocessor_state_change @ L9` | the line of `__COUNTER__` |
| `tests/annotations/negative/pp_counter_hidden_control.c` | e02c | `preprocessor_state_change @ L9` | control; **c5: refused L9 [R]** |
On c5 the hidden d01 reproduces the audit's hole (passes the gates) [R: hook]. The five report-5 pins and the other files are unchanged. Not written: a reader self-test for `0'$'` (the harness-free driver self-test is edg-backend's).

## 3. Job 3: the generated reader check [R for the c5 preview]
`$S/test-mutator-667b/readergen.py`. `gen N seed` writes the shapes whose name some native shows live; `check <cerastes binary> <tag>` runs each through the hook
(`--cerastes_verify_selftest=silicon_timeout`, no Silicon, 3 workers) and records PASSED / `refused:<tag>`. Shapes: `DROP(A) NAME DROP(B)` with A a piece or a pair of pieces and B likewise, around
`int a = ... __COUNTER__ ...;` and `#if ... __OPTIMIZE__ ... + 0`; 36 pieces: `'`, `"`, `'$'`, `'"'`, `"'"`, `$`, UTF-8 `é`, `\u00e9`, `\U000000e9`, `'é'`, `0'$'`, `0'é'`, `'x'`, `"x"`,
`R"(`, `)"`, `R"x(`, `)x"`, `u8"`, `L'`, `1e+`, `.`, `0x1'`, `1'`, `_`, `'_'`, `/*`, `*/`, backslash-newline, `0'`, `'9`, `0$`, `1$`, ... Live: counter -> the `-E` output holds `int a = 0 ;`
(gcc-16 / clang-21 -std=c23, g++-16 / clang++-21 -std=c++20); `__OPTIMIZE__` -> the `-E` outputs at -O0 and -O2 differ. **A shape is a miss when any native shows the name live and the gates pass.**
* Preview on c5, seed 1 (the 1332 pairs of single pieces, the audit's shapes): 5344 jobs, 2224 live, 928 refused `config_macro_read`, 1288 `preprocessor_state_change`, **8 passed**: the audit's
  e01/e02 shape `0'$' '"'` / `'"' '9'9` (both natives live; both names; both languages) and e03 `0$'x' '"'` (clang only; both names; both languages). No other shape passes c5 [R: `gen3/result1.c5.txt`].
* Seed 2, 7000 shapes: SEE THE APPENDIX BELOW if it finished; against c6 when its README exists (`readergen.py check <c6>/cerastes c6`, with `GENTAG=2` for the larger set).

## Appendix (seed 2 finished) [R: gen3/result2.c5.txt]
7000 random shapes (pairs of pieces for A and B) + the 1332 single-piece pairs and the audit's: 28000 native jobs, **7002 live shapes**, run on c5: 8 pass the gates, and they are
again only the audit's e01/e02 and e03 shapes. So the generator finds the known holes (a check that it is not blind) and no new one on c5 in 8300 shapes. Limit [I]: A and B are drawn
from 36 pieces in sequences of one or two, around one name; three-piece openers, shapes across lines, shapes with the name inside a macro argument and `_Pragma`/`#embed` are not covered.
Next on c6: `GENTAG=2 python3 $S/test-mutator-667b/readergen.py check $S/frozen/c6/cerastes c6` (and with no GENTAG for seed 1); every `PASSED` line is a shape where a native shows the name live and c6 does not refuse it.
Nothing of mine is running. Files written this report: the ten tests of section 2, `$S/test-mutator-667b/{predict.py,gen2.py,readergen.py}`, `gen3/`, `lm/`.
