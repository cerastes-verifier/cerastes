# auditor-a3 report 1 (M4.6 session 10): re-read of the c6 fixes after Audit A2, snapshot 5dd13e4d, build c6

Marks: [R] read in code or produced by a command this session; [I] inferred. S = build/m4.6/s10 of the worktree, A = $S/audit-a3
(its build/cerastes has the sha256 of $S/frozen/c6/cerastes [R]; `sha256sum -c` of frozen/c6 OK [R]).
P = /tmp/claude-1000/s/010937932428/scratchpad/a3 (every probe; runner P/bin/run.sh; nothing written in the repository, so no
state file under $S and this report is not under $S: copy it if you want it there).
Probes: the frozen binaries with --cerastes_verify_selftest=silicon_timeout, one at a time; REACHED-VIPER = every gate let the
program through. Natives: gcc-16, clang-21, -std=c23 (g++-16, clang++-21, -std=c++20), -I A/include.
Full verifier runs: 3 of 3, all on c6 (B1, B3a, X1). Wall clock 22:04Z to 22:28Z. Advisor never called. No process of mine is left [R: ps].

## VERDICT: BLOCKING

One regression that c6 itself introduces (B1, both channels, the base does not share it), and holes of the rule that c6 does
not close (B2, B3, B4). Two findings outside the rule, older than the session, where a wrong program verifies with no macro
at all (X1, X2).

## 1. Blocking

**B1 (NEW IN c6; job 5 and job 3; the base does NOT share it). A macro text that holds a number with `$` (a high byte, a UCN)
and then a quote is read only up to that quote.** read_identifiers returns false at the quote (pp_scan.cpp:561-568), in each of
the four readings, and pp_macro_definitions discards the verdict (annotation_checks.cpp:2138, `(void)pp_identifiers(...)`), so
the rest of the replacement list is never read: no direct read, no taint, no piece, no `__COUNTER__`.
- P/p/q06_cmdline_body.c (`#if X + 0` / `#define SEEN 1` / `#else` / `#define SEEN 0`, `ensures r == 0`, `return SEEN;`) with
  `-D"$(cat P/p/def_a.txt)"`, that is the definition `X=DROP(0$'"') __OPTIMIZE__`:
  **c6, full run: `verified (1 function; ...)`, exit 0** [R]. c5: refused, 2 `config_macro_read` [R]. Control with blanks
  (`0 $ '"'`): refused on c6 [R]. gcc-16 and clang-21: -O2 `return 1;`, -O0 `return 0;` [R]. All three lexers read the name live
  (the number ends before `'"'`), so this is no gcc/clang disagreement: the reader's refusal fires and is thrown away.
- `__COUNTER__` channel: P/p/q06k_counter_body.c (`int a = X;`) with body `DROP(0$'"') __COUNTER__` (def_k.txt): **c6
  REACHED-VIPER; base and c5: refused `preprocessor_state_change`, line 3** [R]. A regression of record 0074 item 18 against the
  base. The c6 differential cannot see it (no test has such a body).
- The e03 shape in a body (`DROP(0$'x' '"') __OPTIMIZE__ DROP('"' '9'9)`, def_e.txt): c6 and c5 REACHED-VIPER, clang-21 -O2
  `return 1;` (gcc 0, 0) [R]; with `__COUNTER__`: c6 and base REACHED-VIPER [R] (base shares this one; the front end reads it as
  gcc does [I]). The file form is refused (`preprocessor_scan_incomplete`); the body form is not.
- A system macro's IL text goes through the same call [I, no pinned header searched for the shape].

**B2 (the rule since c3; the gate since c5; the `__COUNTER__` channel: THE BASE SHARES IT). A byte from 0x80 is an identifier
character for the reader and for the raw runs (pp_scan.cpp:108-117, 1009-1030); the front end, gcc and clang split a
character that is no identifier character (U+00D7) from the name that follows.** Vehicle: a computed include (a stringized
string in code is refused by another rule, so `sizeof(XSTR(..))` and `XSTR(..)[2]` are fail closed [R]).
- Direct read: P/inc/i1_times_direct.c: `#include XSTR(×__OPTIMIZE__.h)`, files `×__OPTIMIZE__.h` (`#define SEEN 0`) and `×1.h`
  (`#define SEEN 1`), `ensures r == 0`, `return SEEN;`. **c6 REACHED-VIPER** (c3, c5 too) [R]; with
  `static_assert(SEEN == 0)` added it still reaches Viper (i1s), so the postcondition holds for the front end [R hook; the
  verified outcome is I: no run left]. gcc-16 and clang-21 (-Wall -Wextra -c, no error): -O0 `return 0;`, -O2 `return 1;` [R].
  Control `+__OPTIMIZE__.h`: refused, line 4 [R]. C++20 (i1.cpp): c6 REACHED-VIPER, clang++-21 0/1, g++-16 rejects the character [R].
  Trailing form `__OPTIMIZE__×.h` (i4): c6 REACHED-VIPER, gcc-16 0/1 [R].
- **Job 1, the gate:** P/inc/i3_times_gate.c: `#include <sys/cdefs.h>`, `#include XSTR(×__CONCAT(__OPTI, MIZE__).h)`: **c6
  REACHED-VIPER** (c5 too; c3 refused) [R]; gcc-16, clang-21 0/1; clang++-21 0/1 [R]. The same file with `// a ## b` in a comment
  is refused (i3g, route (b), `"__OPTI", "MIZE__"`) [R]: the raw run is `×__CONCAT`, it names no macro, the gate stays closed
  (annotation_checks.cpp:2925-2951). Control `+__CONCAT(..)`: refused [R].
- `__COUNTER__`: P/inc/i2_times_counter.c, i2s_assert.c (`#include XSTR(×__COUNTER__.h)`, `static_assert(SEEN == 7)` = the file
  `×0.h`): **c6 and base REACHED-VIPER**, the front end expanded `__COUNTER__` [R]; control `+__COUNTER__.h` refused on both [R].
- Not a hole: `$` (front end, gcc, clang read `$__COUNTER__` as one identifier, P/u/d1) [R]; U+00A0 in `#if` (front end
  error #7) [R]. A raw-string form (`×R"x(")x" NAME R"y(")y"`, C++) follows from the same reading [I, not probed].

**B3 (reader against the front end itself; the `__COUNTER__` channel: THE BASE SHARES IT). Header names.**
- (a) In a skipped group the reader takes `<a//b>` after `#include` for a header name and the `/*` after it for a comment
  opener (pp_scan.cpp:474-487, 739; it does not know skipped groups); the front end and clang read `//b> /*` as a line comment
  (front end: P/p/q02e, `static_assert(LIVE == 1)` passes [R]). P/p/q02_skipped_include.c (`#if 0` / `#include <a//b> /*` /
  `#endif` / `#if __OPTIMIZE__ + 0` ... / `#if 0` / `*/` / `#endif` / `#ifndef SEEN` ...): **c6, full run: verified, exit 0**
  [R]; clang-21 -O2 `return 1;`, -O0 `return 0;`; gcc-16 0, 0 (gcc reads as the reader) [R]. C++20 the same (clang++-21 0/1) [R].
  `#include_next`, `#import`, `#embed` lines: the front end reads them the same way (P/p/q07l, m, n) [R].
  `__COUNTER__`: P/p/k1_hdr.c (`enum { K0 = __COUNTER__, K1 = __COUNTER__ };` in the hidden lines,
  `static_assert(K0 == 0 && K1 == 1)` after): **c6 and base REACHED-VIPER** [R]; control k3: K0 undefined [R].
- (b) An active `#include "a\"b" /*` with a file named `a\` beside the source: the reader reads the string `"a\"b"` and then a
  comment; the front end reads the header name `"a\"` (warning #14-D at `b`) and no comment, gcc the same. P/w/w2_qheader.c:
  **c6 REACHED-VIPER**; gcc-16 and g++-16 -O2 `return 1;`, -O0 `return 0;`; clang rejects [R]. `__COUNTER__`: P/w/k4_qheader.c:
  **c6 and base REACHED-VIPER** with both expansions asserted [R].

**B4 (the e03 class: the reader agrees with the front end and gcc, clang reads otherwise).** `#warning hello /*`: clang takes
the line raw and opens no comment. P/w/w1b_warning.c: **c6 REACHED-VIPER**; clang-21 -O2 `return 1;`, -O0 `return 0;`, no
error; gcc-16 0, 0 [R]. Listed apart because the owner's answer (a) to question 676 refused the one shape of this class that
was known; base: no rule there.

## 2. Outside the rule, older than the session (the base shares both): a wrong program verifies with no macro
- **X1. A digit separator in a skipped group.** There the front end reads `'0 /*` of `1'0 /*` as a character literal to the end
  of the line and no comment; gcc, clang and the reader read a number and a comment (record 0011 item 4, lines 110-116 of the
  file, already says so for another reader). P/p/q07v_value.c (`#if 0` / `1'0 /*` / `#endif` / `#define SEEN 1` / `#if 0` / `*/` /
  `#endif` / `#ifndef SEEN` / `#define SEEN 0` / `#endif`, `ensures r == 1`, `return SEEN;`): **c6, full run: verified, exit 0**;
  gcc-16 and clang-21 `return 0;` [R]. `__COUNTER__`: P/p/k2_digsep.c and .cpp: c6 and base REACHED-VIPER, both expansions
  asserted, unseen by the scan [R].
- **X2. A lone carriage return.** The front end does not end a line there; gcc and clang do. P/p/cr2_nomacro.c
  (`// x<CR>#define SEEN 1`, then `#ifndef SEEN` / `#define SEEN 0`, `ensures r == 0`): c6 and base REACHED-VIPER; cr2s
  (`static_assert(SEEN == 0)`) reaches Viper, gcc and clang fail that assertion; gcc-16, clang-21, g++-16, clang++-21
  `return 1;` [R; the verified outcome is I]. With a listed name (cr1_comment.c): natives 0/1, c6 REACHED-VIPER [R]. Also
  `#\<CR>#` is a paste for gcc and clang and front-end error #52-D (g1): fail closed [R].
- Not determined: whether unmodified upstream EDG shares X1 and X2 (the stock cpfe on k2_digsep.c and cr2s_assert.c would
  settle it; I did not run it).

## 3. The jobs
1. **Job 1.** One miss: B2's gate form. No miss in [R]: `#undef` of the system pasting macro after its use (q04; only
   `is_undef` records are skipped, annotation_checks.cpp:2116); `-D'CAT(a,b)=a##b'` with `#undef CAT` in the file (q05);
   `-D'CAT(a,b)=a%:%:b'`; A2's g01, g02, h02 to h05 refused on c6; h01, h06 fail their static assertions as on c5; k01
   (push/pop) REACHED-VIPER as on c5. Trigraphs: the implementer's probes read, not rerun [I].
2. **Job 2.** A2's d00 to d03, d01.cpp, e00, e01, e02, e02c (refused, the tags and lines of the implementer's report), e03
   (`preprocessor_scan_incomplete`, line 1): reproduced on c6 [R]. The generated check (test-mutator-667b report 5): 0 PASSED in
   gen3/result1.c6.txt and result2.c6.txt [R: grep]; its shapes are one-line pairs around one name, so B1 to B4 lie outside it.
   Misses: B2, B3, B4. No item: `0'''x` (gcc rejects), raw strings in C (the front end has none, error #20; gcc's default
   gnu23 has: the record's GNU-mode residual).
3. **Job 3.** `$S/edg-backend-base-report-5.md` did not exist at 22:18Z: not read. Read instead [R]: `$S/c6/rejections.log`
   (126 `added`, no `changed`/`removed`, one MISMATCH block = the two new tests awaiting their corrected `expect:`), and a
   diff of the `preprocessor_state_change` and `preprocessor_scan_incomplete` lines of base/rejections.txt and
   c6/rejections.txt: the 124 base lines all present, 4 + 2 added (three new tests). The must-verify side was still running.
   B1 is a regression that corpus cannot show.
4. **Job 4.** Not true of the code [R]: (i) 0074 item 18's amendment, "continues a pp-number with `'` exactly where EDG's
   lexer does": not in a skipped group (X1); "a shape where gcc and clang disagree (`0$'x'`) is refused": not in a macro text
   (B1). (ii) 0011 item 4, "A macro of the command line whose replacement list holds a listed or a tainted name is refused
   with no position, used or not": false for B1's body on c6; "The text is read as the preprocessor reads it": B2, B3.
   The gate's sentence (lines 180-188) matches the code (the split); the stale wording of the implementer's open item 3 is
   not in the snapshot. Note: a full stop is missing in "as the direct reads do In C".
5. **Job 5.** B1.

## 4. Should fix
- S1. pp_macro_definitions must not drop the reader's verdict (refuse, or read on with both readings); pins: B1's two programs.
- S2. Must-fail pins and reader self-test cases for B2 (a high byte that is no identifier character, before and after a
  name), B3 (a header name in a skipped group; a quoted header with a backslash), B4, once decided.
- S3. Records: job 4's sentences; X1 and X2 need their own home (a decision, and an EDG bug file if upstream shares them).
- S4. A2's S2 (no driver self-test of `scan_config_macro_text`): not re-checked.

## 5. Not checked
`run_tests.py`, `check.sh`, the driver self-test count (610), the format check, the doc build; macOS; the must-verify side of
the c6 differential; system macro texts for B1's shape; `_Pragma`/`#embed` under the new shapes; C++20 `import <...>`;
B2's raw-string form; other characters than U+00D7 and U+00A0; whether clang's `#warning` reading has siblings (`#error`
cannot matter, `#pragma` forms not probed); a fuzz of multi-line shapes (every item here came from reading pp_scan.cpp and
one probe each, so more of the kind may exist).
