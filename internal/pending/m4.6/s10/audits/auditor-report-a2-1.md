# auditor-a2 report 1 (M4.6 session 10): re-read of question 667's fixes after Audit A, snapshot 22eccedc, build c5

Marks: [R] read in code or produced by a command this session; [I] inferred. S = build/m4.6/s10 of the worktree, A = $S/audit-a2,
P = /tmp/claude-1000/s/010937932428/scratchpad/a2 (every probe and the runner P/bin/run.sh; nothing written in the repository).
Probes: $S/frozen/c5/cerastes (sha256 = A/build/cerastes [R]) with --cerastes_verify_selftest=silicon_timeout; REACHED-VIPER = the
gate let the program through. Natives: gcc-16, clang-21, -std=c23 / -std=c++20, -I A/include. Full verifier runs: 2 of 3 (both on c5).
Wall clock 21:14Z to 21:31Z. Advisor never called. No process of mine is left [R: ps]; the java/z3 seen in ps belong to the m4.7 worktree.

## VERDICT: BLOCKING (2 items in the rule, 1 small list item)

## 1. Blocking

**B1 (new in c5: the paste gate rests on the reader seeing every `##`, and it does not).** pp_scan.cpp:546 takes a `'` inside a
pp-number for a digit separator when the next byte is `is_id_char`, which includes `$` and every byte >= 0x80 (pp_scan.cpp:107-116).
gcc, clang and the front end accept a separator only before an ASCII letter, digit or `_`. So after `0'$` (or `0'<UTF-8 letter>`) the
reader pairs the quotes one off, and a `##` falls inside what it takes for a character literal: report_runs still reports the
identifiers there, the paste is not recorded (pp_scan.cpp:511 only), `paste_possible` stays false, annotation_checks.cpp:2934 skips
every trigger. Program P/j1/d03_value.c:

    #include <cerastes.h>
    #define DROP(x)
    #define D(a, b) (DROP(0'$') a ## b DROP('9'9))
    #if D(__OPTI, MIZE__)
    #define SEEN 1
    #else
    #define SEEN 0
    #endif
    int f(void)
        CERASTES_ENSURES(r, r == 0)
    {
      return SEEN;
    }

- **c5, full run: `verified (1 function; ...)`, exit 0** [R]. c3: refused, route (b), line 4 (`"__OPTI", "MIZE__"`) [R]. A regression of the gate.
- gcc-16 and clang-21 -O2: 0 errors (also -Wall -Wextra -c), `-E` shows `return 1;`; -O0: `return 0;` [R].
- Same outcome: `defined(a ## b)` form (d01_dollar_digsep.c), the UTF-8 form `0'é'` (d02_utf8_digsep.c), C++20 (d01.cpp; g++-16 and
  clang++-21 -O2 `return 1`) [R]. Control with blanks (`0 '$'`, `'9' 9`: d00_control.c) is refused on c5 [R].
- The same misreading applies to a command-line macro's and a system macro's IL text (pp_macro_definitions uses the same reader) [I].

**B2 (shared with c3 and older: the same reader gap hides a direct read).** With one more pair of quotes the reader takes live tokens
for an ordinary string literal, which it does not read for identifiers. Program P/j1/e01_hidden_direct.c (line 3):

    #if DROP(0'$' '"') __OPTIMIZE__ DROP('"' '9'9) + 0

(rest as above, `ensures r == 0`).
- **c5, full run: `verified`, exit 0** [R]; c3: REACHED-VIPER [R]. gcc-16 and clang-21 -O2: `return 1;`, -O0: `return 0;` [R].
  Control with blanks (e00_control.c): refused as a direct read [R].
- Not this diff's, and wider than question 667: `int a = DROP(0'$' '"') __COUNTER__ DROP('"' '9'9);` (e02_counter_hidden.c) reaches
  Viper on c5, the control is refused `preprocessor_state_change` [R]. So record 0074 item 18's scan is open the same way; `_Pragma`,
  `#embed`/`__has_include` are the same reader [I, not probed].
- Variant where gcc and clang disagree with each other: `0$'x'` (e03_dollar_number.c): c5 REACHED-VIPER; clang-21 -O2 `return 1`,
  gcc-16 `return 0` at both levels (gcc takes `0$` for a pp-number, clang does not) [R].
- Suggested direction [I, not a design]: (1) the gate: count `##`/`%:%:` anywhere in the spliced text of a verified file (literals
  and comments too), not only where the reader thinks a token starts; (2) the reader: a `'` is a separator only before an ASCII
  letter, digit or `_`, and a `$` or a byte >= 0x80 in or right after a pp-number is either refused or read both ways (as the
  unterminated literal is). (1) alone closes B1, not B2.

**B3 remainder (small; by Audit A's B3 standard).** The record's sentence "(the public names whose presence differs are group H)"
(0011, the residuals paragraph) is false for names of cerastes's own headers: on no list, under no stated residual.
- `#include <string.h>` then `#ifdef VLIBC_STRING_H`, pinned `static_assert(SEEN == 1)` (P/j4/w1.cpp C++20, w5.c C23): c5
  REACHED-VIPER; gcc-16, clang-21 (and ++): `return 0;` [R]. `VLIBC_STDLIB_H` after `<stdlib.h>` (w2.cpp): same [R].
- `#ifdef CERASTES_ATTRIBUTES_` (w4.c): c5 REACHED-VIPER pinned to 1; natives 0 [R]. It derives from `__CERASTES__` (cerastes.h:36-47),
  which the record exempts on purpose; the record does not name it.
- Fix is the orchestrator's choice: list the three exact names or state them beside `__CERASTES__`.

## 2. The jobs
1. **Job 1.** B1, B2. Otherwise no miss found [R unless marked]: `#\<nl>#`, `%:\ <nl>%:`, `%\<nl>:%\<nl>:` refused (h02-h04); a block
   comment with a newline inside the `#define` before the paste refused (h05); a predefined pasting macro counts (`__INT64_C(5)` with
   `a`, `d`, `f`: gate open, `fadd` formed: g01); the front end pastes neither `#%:` nor `%:#` (h01, h06); C++ raw string opened on a
   directive line or in a skipped group (r01-r05): the front end, g++-16 and clang++-21 read it as the reader does; `#line` is refused
   in verify mode (s01); every `__has_include`/`__has_embed` token is refused in verify mode (annotation_checks.cpp:2473-2495), so the
   reader's `<...>` skip after them hides nothing; only `--std=c23|c++20` (verify_main.cpp:218), so no pre-C23 quote reading and no
   trigraphs. `#pragma push_macro("__OPTIMIZE__")`/`pop_macro` reaches Viper (k01): not refused, and it defines no new replacement
   list, so no paste comes from it [I]. A re-lex without a paste: none found by reasoning [I]; not fuzzed.
2. **Job 2.** No header has one, in the set searched [R: P/bin/pasteif2.py over /usr/include (top level, bits, sys, gnu,
   x86_64-linux-gnu, asm, linux, net*), clang 21's headers, libc++ v1, cerastes.h, vlibc: 3730 files, 10501 `#if`/`#elif` lines]. The
   only such lines whose expansion reaches a pasting macro are glibc's `__GLIBC_USE (F)` (F is written in the header and is a direct
   `##` operand, never expanded) and clang's `__INTN_MAX(__WCHAR_WIDTH__)` (forms `INT<n>_MAX`). Limits: a regex scan, `#if` lines only,
   not a system file's other text. The gate widens this residual against c3 (c3 refused a name whose pieces all came from the program
   even when a system file's text did the pasting; c5 does not) [I]: it should be a stated residual in the record.
3. **Job 3: all refused on c5** [R]. n11 (linux, L3); n08 (linux, L1); c03 and c05 with `-DNCURSES_WIDECHAR=__ED ## G__` and with
   `=__CONCAT(__ED,G__)`: one error each, no position, `__EDG__` from `"__ED", "G__"`; `AP(defined, li, nux)` (L2); `D(li, nux)` (L2);
   `DEF(def, ined, li, nux)`: two errors (`dadd` L1, `linux` L2); after `<float.h>`: `#if CAT(DBL_, SNAN) + 0 == 0` (L4),
   `#if D(DBL_, SNAN)` with `D(a,b) defined(a ## b)` (L4, C23 and C++20), `#ifdef DBL_SNAN` direct (L3). Locals named `DBL_` and
   `SNAN` with no paste: passes (P/j3/h_nopaste_ok.c).
4. **Job 4.** 213 names (A 20, B 46, C 4, D 25, E 11, H 107) [R: count over config_macros.cpp]. Against four.c23.ext.json and
   four.c++20.ext.json: every H name is a presence difference, and the presence differences among names not led by `__` or `_X` that are
   NOT listed are: `static_assert`, `thread_local` (stated, with a reason that holds: w6.c cerastes 1, gcc 0, clang 1), and
   `CERASTES_ATTRIBUTES_`, `VLIBC_STRING_H`, `VLIBC_STDLIB_H` (B3 remainder), and `_tolower`, `_toupper` (C++; underscore-led, so the
   "reserved tail" by the record's wording, though they are documented POSIX macros; with `<ctype.h>` alone cerastes, g++-16 and
   clang++-21 all define `_tolower` (w3.cpp), so no divergence shown: not determined, the evidence's include set would settle it).
   "The standard's macros" sentence: not contradicted by what I read; the 161 (C) and 46 (C++) public names with the same presence
   and another spelling were read as a list only, their values not evaluated.
5. **Job 5.** `$S/edg-backend-base-report-4.md` did not exist at 21:30Z: not read.

## 3. Should fix
- S1. No test can pin B1/B2 until fixed; then add the three shapes (`0'$'` hiding a paste, hiding a direct read, hiding
  `__COUNTER__`) as must-fail tests, and a reader self-test for `0'$'`, `0'<high byte>'`, `0$'x'`.
- S2. The gate (`scan_config_macro_text`) has no driver self-test (the backend's report says so); its only tests are the tests/ files.
- S3. Record: state job 2's residual; correct the group H sentence (B3 remainder); say that `#pragma push_macro`/`pop_macro` naming a
  listed macro is accepted and why.
- S4. The group H message names `<float.h>, <tgmath.h>, libstdc++` for glibc's `<ctype.h>` names too (the test-mutator's nit).

## 4. Not checked
The c5 differential (no report); `run_tests.py`, `check.sh`, the doc build, the page's text; macOS; library_fixture and vlibc-source
files; `_Pragma`/`#embed` under B2's shape; system text outside `#if` lines for job 2; the value-differing public names; a fuzz of the
reader against the three lexers (B1/B2 came from reading pp_scan.cpp:530-554, so other pp-number or quote disagreements may exist).
