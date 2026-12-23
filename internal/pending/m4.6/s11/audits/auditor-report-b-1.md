# auditor-b report 1 (M4.6 session 11)

## PART 1 (question 679's fixes, `diff -ru c2b-src c2d-src`, build frozen/c2d): VERDICT PASS (one should-fix on the record's wording). Decided 06:08Z.

No blocking item. B1, B2 and B3 of Audit A are closed on frozen/c2d, I found no further shape of the same three causes that
passes, and a raw string that holds a backslash-newline stays accepted. Marks: [R] run or read this session, [I] inferred.
"THROUGH" = `cerastes verify --cerastes_verify_selftest=silicon_timeout` answers "Silicon did not finish within 0 seconds".
EDG's reading = frozen/base/cerastes-fe in compile mode with a `static_assert(V == EXPECT)`, gcc-16 / clang-21 `-fsyntax-only`.
Probes: /tmp/claude-1000/s/860142821605/scratchpad/ab/p1/ (b1, b2, b3, b5), scripts ab/bin/tri.sh, gen1.py, gen2.py.
No full `cerastes verify` run was used for part 1 (hook runs only).

Reproduced [R]:
- Audit A's own probes on c2d against c2b: full/a1, a2, a3 and every b3/, b4/, b8/, b11/ file that was THROUGH on c2b is
  `ambiguous_source_text` on c2d (26 files); the ones the front end itself rejects are unchanged.
- B1 (raw close), further forms, all refused on c2d: the splice written with FF, VT, tab, two blanks, two splices in a row;
  prefixes LR, uR, UR, u8R; a splice in the prefix AND before the closing quote (EDG 0, gcc 1, clang 1 on each: the hole was
  real for all of them). Read against EDG's `is_closing_raw_string_delimiter` (third_party/edg/src/lexical.c:13895-14029):
  EDG's closings are the closings of the text as written plus `)delim`+splices+`"`, both subsets of the closings of the
  spliced copy, so "first closing of the spliced copy == first closing as written" (pp_scan.cpp:1746-1750 of c2d-src) is
  exact for this cause [I from R]. The other modification kinds (trigraph, null, multi-line string) cannot occur: trigraphs
  are off, a null character and an unterminated literal are refused.
- B2 (delimiter): each of the 25 punctuation characters of `delimiter_character`, a letter, a digit, and `/*`, `//`, `*/`,
  `%:`, `<:`, `''`, `##`, `%:%:`, `??=`, `??/`, a 16-character delimiter, each in a skipped group and live in a macro's
  argument (78 files): EDG, gcc and clang agree on every one (all read a raw string), c2d THROUGH. Blank, tab, backslash,
  `)`, `$`, `@`, backtick: refused; `"` and 17 characters: another refusal or EDG's error.
- B3 (late `<`): `#include EMPTY<q.h>`, `EMPTY\<nl><q.h>`, `# include /* c */ EMPTY /* < */ <q.h>`, `%:include`,
  a directive name divided by a splice, the directive after a comment that began on the line before, C++20: EDG 2, gcc 2,
  clang 1 on each, c2d refuses each. Accepted and read alike (all three the same value, c2d THROUGH): `#include <q.h>`,
  `#include /* c */ <q.h>`, `<q.h> // <ok>`, `<q.h> /* <b> */`, `"q.h"`, `EMPTY "q.h"`, `ID("q.h")`, `#include HDR` with
  HDR `<q.h>`. `__has_include(EMPTY <q.h>)` is refused by the older rule (`unsupported_expression`).
- Must stay accepted: `R"(echo \<nl>done)"` live in an argument, in a skipped group, with a blank after the backslash, and
  a splice right before the `)` (`R"x(a\<nl>)x"`): alike in all three, c2d THROUGH. `sizeof` of a raw string with a splice,
  a blank-splice, CR LF and backslash CR LF in its body is the same for all three (5, 6, 4, 5).
- Tests: the six new must-fail files (source_raw_close_splice.cpp, _live.cpp, source_raw_delimiter_outside_basic.cpp,
  source_raw_delimiter_splice.cpp, source_include_less_after_macro.c, source_include_less_in_argument.c) each give
  `ambiguous_source_text` at their L9 on c2d (hook); source_raw_string_holding_splice.cpp is THROUGH. Not run through
  run_tests.py (not allowed to me); the driver self-test's 800 checks are the README's claim, not re-run.
- Outside the three causes, checked because it is cheap: a raw string opened on a directive line (18 directive kinds in a
  skipped group, 8 live): all three go on with the raw string over the line's end; no difference (p1/b5).

Should fix (record wording, fail closed, no hole):
- S1. c2d refuses a closing sequence that a splice divides INSIDE the delimiter or between `)` and the delimiter
  (Audit A's b8/close_mid.cpp, close_paren.cpp: EDG 1, gcc 1, clang 1, read alike; THROUGH on c2b, refused on c2d).
  `pp_scan.h` (7) says so ("any divided closing sequence is refused"); decision 0074 item 18 (4)(c) and the page name only
  the splice before the quote. One clause in the record: "any closing sequence that a line splice divides is refused,
  also where the three agree".

Not determined: nothing for part 1.  Not run: run_tests.py, the self-tests, lint, a full Silicon run.

## PART 2 (question 683; build frozen/c3b, sha256 checked; sources c3-src-copy read in full, then c3b-src's clause): VERDICT BLOCKING (H1, H2); H3, H4 your call, as B4 was. Decided 06:36Z.

06:08Z to 06:36Z (of the 60 minutes). "THROUGH", EDG's reading and the natives as in part 1. All three full runs are used (H1, H2, H4).
Probes: /tmp/claude-1000/s/860142821605/scratchpad/ab/p2/ (a c d e g h k m n q r s t u), full/, generators ab/bin/gen3.py to gen11.py.

**Answer to the main question: yes, four shapes, all older than the session (frozen/base lets each through), all contrived, each of a
class that 683's sub-item says is refused.**

### Blocking

**H1. A condition forms the NAME of a program macro through a system macro that pastes one parameter onto its own text. Unsound; C23 and
C++20; EDG against gcc AND clang; base shares it.**
`#include <stdint.h>` / `#define A_UL u'a'` / `#if UINT64_C(A_) - 98 > 0` (also `A_U` with `UINT32_C`): EDG 2, gcc 1, clang 1 [R, p2/c/formed*.c*].
**Full run on c3b: full/h1_formed_name.c "verified" with `ensures r == 2`; gcc-16 and clang-21 build f() = 1** [R].
Cause [R]: the closure's roots are the identifiers written on the line (`pp_reached_macros`, c3b-src annotation_checks.cpp:2353);
`A_UL` is on no line. c3b's clause refuses only a paste of two parameters (`joins_parameters`, :5555); the comment at :5553 and the
record's last sentence of (f) ("its pieces stand on the line, where (c) and (d) read them") hold for a constant, not for an identifier.
The same route reaches (d), a predicate name and a pasting macro; the GNU comma is caught here, because an invocation record exists
on an own `#if` line (p2/a/cond_formed.c is refused at the `#if` line by the per-use rule) [R].
Fix (fail closed): at a condition that reaches a macro of any origin whose list pastes, add as roots every macro whose name is an
identifier of the line joined to a raw run of that list (both orders); or refuse the condition when an argument identifier names no macro.

**H2. A system header's condition that reads a macro of the program (a feature-test macro). Unsound; C23 (C++20 not determined: the
probe's two values agree there); EDG against gcc AND clang; base shares it.**
`#define _POSIX_C_SOURCE (u'\0' - 1 < 0 ? 1 : 200809L)` before `#include <limits.h>`, then `#ifdef _POSIX2_LINE_MAX`: EDG 2, gcc 1, clang 1
[R, p2/c/sys_cond.c]. **Full run on c3b: full/h2_system_condition.c "verified" with `ensures r == 2`; gcc-16 and clang-21 build f() = 1** [R].
The same with (d) (`-1 < 9223372036854775808 ? 1 : 200809L`, p2/c/sys_cond_d.c) and with (a) (`#define _POSIX_C_SOURCE (COUNT() == 1 ? 1 :
200809L)`, p2/a/cond_sys.c): EDG 2, gcc 1, clang 1, c3b THROUGH [R, hook].
Cause [R]: `g_condition_sites` holds the `#if` lines of verified files only (c3b-src annotation_checks.cpp:2710); the per-use rule skips a
record whose outermost invocation is in a system file (c3b-src macro_channel.cpp:1233, `if (!seq_in_verified_file(top->start.seq)) continue;`); and
question 624's rule exempts a program macro on a protected file's `#if` line by design. The sub-item's text does not state this.
Fix: every macro of a verified file or the command line that has an invocation record rooted in a protected file's `#if`/`#elif` line
is a root of the same closure ((a), (c), (d), (f), the predicate names), reported at its `#define`; for (a), do not skip such a record.

### Your call (unsound; needs two files whose names differ by a blank, as B4 did; base shares both)

**H3. (g) through a paste.** `#define HDR <a.h >` / `#define CAT(a, b) a ## b` / `#include CAT(HD, R)`: EDG 1, gcc 1, clang 4 (`a.h `),
c3b THROUGH [R, p2/g/paste.c*, hook only; "verified" is I]. (f)'s rule is not applied to an include line. Fix: an include line that
reaches a pasting macro is refused.
**H4. A computed include through stringizing, no `<` anywhere. Unsound for a GCC build.** `#define E` / `#define STR(x) #x` /
`#define XSTR(x) STR(x)` / `#include XSTR(a E.h)`: EDG `a .h`, gcc `a.h`, clang `a .h` [R, p2/h/inc_e_mid, inc_ef, inc_two, C and C++].
**Full run on c3b: full/h4_stringized_include.c "verified" with `ensures r == 3`; gcc-16 builds f() = 1** (clang 3) [R].
In running text the three stringize alike (9 forms by `sizeof`, p2/h/run_*) [R]: gcc differs only on a directive line. Fix: (g) as
positive identification: a computed include is accepted only when the macros it reaches hold no `<` and no `#`.

### Should fix
S2. **Record, 0011 item 4.** (f)'s last sentence is false as a reason (H1). The sub-item does not say that only a verified file's
conditions are sites (H2). (b): the code also refuses `__LINE__` in a skipped group, in an unused macro, and among the identifier runs
of a raw string or character literal [R, p2/m/line_skipped.c, k/good_line_unused.c; the last from the implementer's report, not probed].
S3. **A comment and the implementer's report say "No invocation record is made in a condition"** (c3b-src annotation_checks.cpp:5531): not so on an own `#if` line (p2/a/cond_formed.c, the per-use message at the `#if` line) [R]. No harm.
S4. **Page** (doc/modules/ROOT/pages/verifying.adoc, "Preprocessor constructs that compilers evaluate differently", read at 06:26Z):
missing c3b's clause (a system macro that pastes two parameters, `__CONCAT`), the suffix part of (d) (`z`, `wb`, decimal `L` from 2^63),
the `-D` cases, and that a GNU comma use on an `#if` line is refused. Nothing in it is false against c3b [R].
S5. **A good GNU comma use after a stray UTF-8 continuation byte on its line is refused** (`/* \x80 */ return C1(0);`, p2/t/good_n1.c;
c2d accepts) [R]: the record's column and `offset_of` (macro_channel.cpp) disagree there. Fail closed. See "Not determined".

### Over-refusals an ordinary program meets (all fail closed, base accepts, the three agree) [R, p2/m, p2/k]
- O1, ordinary in C code that uses the GNU form: a macro with the form defined by another (`#define WARN(a, ...) LOG(a, ##__VA_ARGS__)`):
  every use, `WARN(1)` and `WARN(1, 2)` included. Stated in the record and the page.
- O2, ordinary: `__LINE__` anywhere in an own file (a log or assert macro of one's own, a `static_assert` message, a skipped group).
  `<assert.h>`'s `assert` stays accepted (p2/m/line_assert.c). `__FILE__` is not refused by this (other errors masked my probe).
- O3, less ordinary: `#if HAS(X)` with an own pasting macro; O4: `#include MY_CONFIG_H` with `#define MY_CONFIG_H <stddef.h>` (FreeType's
  `#include FT_FREETYPE_H` is this shape); O5: `#if SIZE_MAX == UINT64_C(18446744073709551615)`; O6, c3b: `#if __CONCAT(A, B)`.
- Accepted as before: conditions over `<limits.h>`/`<stdint.h>` macros in C and C++ (`INT_MAX`, `SIZE_MAX`, `INT64_MAX`, `UINT32_MAX`,
  `__WORDSIZE`, `__GLIBC_PREREQ`), plain and `L` character constants, `#pragma once`.

### Reproduced [R]
- The causes: (a) `COUNT()`: EDG 1, gcc 2, clang 2; (b) `__LINE__` in a call over lines: EDG 5, natives 4; (c) `u'a' - 98 > 0`; (d) with
  digit separators; (e) `push_macro(NM)` and `(" N")`; (f) `__CONCAT(u, 'a')` (THROUGH on c3, refused on c3b); (g) `#define HDR <a.h >`.
- (a), the acceptance: 40 use forms (`...`, `a, ...`, `a, b, ...`, named variadic; omitted, a token, an empty macro, `EF()`, `ID()`,
  nested in `ID(..)`) in both languages: the three give the same value for every form that the rule accepts (p2/q; my probes there
  were refused for another reason, so their acceptance is read from the code and from p2/a, p2/k). 18 shapes with a present but empty
  argument behind comments, splices, literals holding `)` or `,`, digit separators, tabs, UTF-8, two uses on a line, nesting, an own
  header, `CERASTES_ENSURES`, the defer idiom (`ID(C1 EMPTY (0,))`), a `#pragma pack` line, a computed include, a `-D` macro: all
  refused by this rule (33 files in p2/a, p2/k, p2/n, p2/q). `APPLY(C1, (0,))` and `INS(C1)` were refused by the formed-name rule
  (`config_macro_read`) before this one was asked: not determined for this rule. Accepted and alike: a use after a splice, over two lines, CR LF, after tabs and UTF-8, in `assert`, in a header.
- `#if` arithmetic: 41 expressions, each in C and C++ (mixed signedness in `?:`, `<`, `/`, `%`, shifts, overflow, 2^63 in hex, octal, binary):
  no difference among those c3b lets through (p2/d). `push_macro`/`pop_macro` with a plain string: 9 sequences alike (p2/e).
- The closure: a macro undefined or redefined after the condition, redefined before it, in an own header, through `ID(K)()`, `%:if`,
  `#elif`, a comment over two lines inside the `#if`: all refused (p2/c). `-D` cases as the record says (p2/n).
- The gate: a file with no function and a finding is refused (p2/k/nofunc*.c); with another error, that error alone. No path found
  that collects a finding and reports nothing in verify mode [I from reading encode.cpp:45107-45135 and report_evaluated_otherwise].
- Tests: every new `source_*`/`pp_*` test of the working tree against the c3b hook: 77 runs as their headers say (tag and line for the
  rejected ones; a `verified` or `error` test only as far as THROUGH). Each of (a) to (g) and c3b's clause has a must-fail and a
  must-verify file. The sweep "163 same": a sample of 21 runs re-run, base against c3b: 21 same.
- System headers: no macro under /usr/include or the two LLVM include trees holds a bare decimal from 2^63 outside a `*_C(...)` argument
  (grep), so the exemption of system macros from that part of (d) costs nothing there [I from R].

### Not determined
- The column the front end records after a stray continuation byte (S5). If it shifts the text window onto another call, a refused use
  could be read as an accepted one. 111 crafted windows (shifts of 8 to 30 bytes either way, 1 to 8 stray bytes; p2/t, p2/u) were all
  refused. What settles it: print `r->start.column` for such a line.
- H2 in C++20; whether another exempted place than a system `#if` line expands a program macro without a use record.
- H3 as a full run. The stated residuals (`__LINE__` formed by a paste; two `#pragma once` copies with one mtime) were not re-probed.

### Not run / not read
run_tests.py, check.sh, the driver self-test (878 is the README's claim), lint, build_docs.sh. internal/encoding.md's diff. The
selftest.cpp diff was not read line by line. c3's sources were read in full; of c3b only the new clause (the c3 copy was removed
while I worked, so no c3-to-c3b diff was made). At 06:35Z the worktree's annotation_checks.cpp already differs from c3b-src's
(from line 2062): what I audited is c3b-src and frozen/c3b, not the worktree's later text. No SendMessage tool was available to me: part 1's verdict was left in
/tmp/claude-1000/s/860142821605/scratchpad/AUDITOR-B-PART1-VERDICT.txt at 06:15Z. No process of mine is running; nothing written in the repository.
