# auditor-c report 1 (M4.6 session 11): re-read of question 683 on c3c

## VERDICT: BLOCKING on N1 as the headline question is put; PASS WITH SHOULD-FIX if you rule N1 out of the item. Decided 07:23Z (started 07:02Z).

H1, H2, H3 and H4 are closed on frozen/c3c (sha256 checked), and I found no further shape of THEIR causes (a paste, a constant, an
assertion name, an include name) that passes. But the answer to "can a condition still take a macro's name that EDG evaluates
otherwise than gcc 16 or clang 21, through a form the build accepts, so that a wrong postcondition passes" is **yes, one shape, N1**:
`defined NAME` written inside a macro's argument. It is older than the session (frozen/base lets it through), it is none of (a) to (g)
(no paste, no constant, no include), and no ordinary program meets it (undefined behaviour; clang warns by default, gcc is silent).
By your briefing's last sentence that makes it "report, do not hold"; by the headline question and by "a wrong program reported as
verified" it is blocking. It is your call, as B4 was; I do not round it either way.

Marks: [R] run or read this session, [I] inferred. "THROUGH" = the hook run (`--cerastes_verify_selftest=silicon_timeout`) answers
"Silicon did not finish within 0 seconds". EDG's reading = frozen/base/cerastes-fe with `static_assert(V == EXPECT)`; gcc-16 and
clang-21 `-fsyntax-only` (`-std=c23`, `-std=c++20`). Probes and scripts: /tmp/claude-1000/s/860142821605/scratchpad/ac/
(bin/tri.sh, bin/hook.sh; d/ f/ g/ s/ o/ v/ a/ ov/ full/). Full `cerastes verify` runs used: 2 of 3. Nothing written in the repository;
no state file (I may not write under $S); no process of mine is running.

## Blocking candidate

**N1. `defined NAME` inside the argument of a macro call, on an `#if` or `#elif` line or in a replacement list a condition reaches.
Unsound; C23 and C++20; EDG against gcc AND clang; base shares it.**
gcc and clang expand the argument before `defined` is evaluated, so `NAME` is replaced by its replacement list first; the front end
does not expand the operand. With `NAME` defined as another identifier or a keyword the two answers differ.

    #define API extern            /* or  #define FOO BAR  */
    #define CHECK(x) (x)
    #if CHECK(defined(API))       /* front end: defined(API) = 1;  gcc, clang: defined(extern) = 0 */

- **Full run, C23:** /tmp/claude-1000/s/860142821605/scratchpad/ac/full/n1_defined_in_argument.c: c3c "verified (1 function...)" with
  `ensures r == 1`; gcc-16 and clang-21 build `f() = 2` [R].
- **Full run, C++20:** /tmp/claude-1000/s/860142821605/scratchpad/ac/full/n1_defined_in_argument_kw.cpp: c3c "verified" with
  `ensures r == 1`; g++-16 (no diagnostic at all) and clang++-21 (warning `-Wexpansion-to-defined`) build `f() = 2` [R].
- Variants, each EDG 1, gcc 2, clang 2, c3c and base THROUGH (hook) [R, ac/d/, ac/f/glibc_pre.c]: `E(defined FOO)`, `E(defined(FOO))`,
  `E(E(defined FOO))`, `!E(!defined FOO)`, `E(defined FOO && 1)`, a variadic `VA(...)`, a two-parameter macro, `#elif`, `-DFOO=BAR`,
  the call written in a replacement list (`#define C E(defined FOO)` / `#if C`), a parenthesis from a macro (`#define OPEN E(` /
  `#if OPEN defined FOO)`), `ID(E)(defined FOO)`, `G(defined FOO)` with `#define G E`, `defined` itself from a macro in the argument
  (`#define D defined` / `E(D FOO)`), and a SYSTEM macro's argument (`#if __GLIBC_PREREQ(2, 100 * !defined FOOX)`). C++ only:
  `E(not defined FOO)` is EDG 2, natives 1.
- Alike in all three, so must stay accepted [R]: `defined FOO` and `(defined FOO) && !(defined(NOPE))` outside any call,
  `E(1) && defined FOO`, `#define D(x) defined x` / `D(FOO)` (all three expand the argument: 2), `#define D defined(FOO)` / `#if D`,
  `#define D defined` / `#if D FOO`. Where the natives reject (`FOO` is a number or empty: `defined 1`) there is no hole.
- Why the rule misses it [R, c3c-src pp_scan.cpp:1008-1021]: the operand of a `defined` that another name precedes is put among the
  `bare` names, that is, read as expanded, which is what gcc does; nothing compares that with the front end, which does not expand it.
- Not stated anywhere as a residual (grep of 0011, 0074, notes/m4.6.md, notes/m8.md, questions.md) [R].
- Fix (fail closed, small): refuse a `defined` that stands inside parentheses opened directly after an identifier or a `)` (a possible
  call), on the condition's line and in every replacement list the line reaches (and in a program macro that a system condition
  expands); treat a name whose reach holds `defined` as `defined` for this; refuse a condition whose reach has a list with unbalanced
  parentheses when the line or the reach holds `defined`. `(defined(A) || defined(B)) && X > 3` stays accepted. One must-fail and one
  must-verify test.

## Should fix (none is a hole)

- **S1. Invariant 2: branches of c3c with no must-fail (or must-verify) test** in the working tree at 07:19Z (117 test and doc example files changed
  since the session's start, searched) [R]: (i) a program macro with a paste, and one with the GNU comma, that a system header's
  condition expands (`program_macros_in_protected_conditions`' paste branch; only the predicate branch is pinned, and
  `source_system_condition_constant.c` is refused by the every-macro rule of (c), not by this path); (ii) a GNU comma use on a line that
  is not valid UTF-8; (iii) (f): a must-verify for `defined PASTER`, a must-fail for a system function-like macro with a number that
  pastes text on the left, and for a program macro in a system condition that uses `UINT64_C(1)`; (iv) (g): an operand that is a
  function-like macro, two tokens, or a predefined macro. My probes for (i): ac/s/s1.c, s2.c, s6.c, s13.c, s14.c (with
  `--cerastes_verify_selftest=system_fixture`, `<sysfix_has_cfg.h>`).
- **S2. Record 0011 item 4, against the code** (all fail closed): (f)'s two system forms also need every macro they reach to be a
  system one that pastes no two parameters (`system_reach`, c3c-src annotation_checks.cpp:5520-5538), and form 1 a list without a quote
  (`pp_parenthesized`); the code's "text on the left" is any paste whose left operand is no parameter (`text_pastes`); (c), (d): a
  SYSTEM macro's constant that a condition reaches is refused at the condition (:5697), the sub-item names only the program's macros;
  (g): a predefined macro is not accepted (:5629).
- **S3. Page** (verifying.adoc:1424-1448): the suffix part of (d) (`z`, `wb`: refused, tests source_integer_*z*/wb exist) is still
  missing; "`UINT64_C(5)` ... and the like" does not say "one plain number", nor that `defined NAME` is not followed; a GNU comma use
  on a line that is not UTF-8 is not named. Nothing in it is false against c3c [R].

## Item by item

**1. H1 to H4 and further shapes of their causes: closed.** [R]
- Audit B's probes on c3c: full/h1, h2, h4; p2/g/paste.c, .cpp; p2/c/formed.cpp, formed32.c, sys_cond_d.c; p2/a/cond_sys.c; p2/h/inc_ef.c,
  inc_two.cpp, inc_e_mid.c; p2/g/redef, undef, sys_lt, arg_lt, va_opt, stringize, plain_ctl, str_concat: every one
  `ambiguous_source_text` (H3 and H4 with `-I` to the probe headers; without it the front end's own "cannot open").
- (f), `NAME(number)` and the system constants: 35 conditions, each in C and C++ (ac/f/): `INT64_C`, `INTMAX_C`, `UINT8/16/32/64_C`,
  `UINTMAX_C` with hex, octal and binary 2^63 (`0x8000000000000000` gives `...L`), suffixes in the number (`5u`, `5l`, `5ll`, `5ul`,
  `5wb`, `5z`), comments inside the call, `SIZE_MAX`, `UINT64_MAX`, `INT64_MIN`, `WCHAR_*`, `WINT_*`, `SIG_ATOMIC_MAX`. **Every one that
  all three accept has the same value.** The differences are rejections: `INT64_C(5l)` (`5lL`: EDG takes it, the natives refuse the
  program), `5wbU` and `UINT32_C(5wb)` (EDG error), `INT64_MAX + 1`-style overflow in C++ (EDG error #61, natives accept: an older
  over-refusal). A constant of (d) inside the form is refused by (d): `UINT64_C(18446744073709551616)`, `INT64_C(9223372036854775808)`,
  `UINT32_C(99999999999999999999)` (EDG 1, gcc 2 on each; c3c refuses).
- Read as positive identification [R, code]: a name counted as `numbered` anywhere and `bare` elsewhere on the line is a root (lists
  merged by union, pp_scan.cpp:1296-1316); `UINT64_C(A_)`, `ID(UINT64_C)(5)`, `CAT(UINT64_C, (5))` are bare; a number with `'`, `.`,
  `_`, `$`, a UCN or a high byte is no plain number; a redefinition by the program or `-D` makes the name a root.
- (f), form 1 ("whatever it does inside"): it trusts the pastes of a parenthesised object-like system macro. A scan of this
  workstation's include trees (clang 21's, /usr/local/include, /usr/include, cerastes's; 83,480 macro names in 14,160 files;
  ac/bin/scan_sys3.py, a regex scan that ignores conditionals) finds none that reaches a paste with written text on the left, bar 4
  false hits of the name-merged reach in clang's `<stdint.h>` (which pastes two parameters, so it is refused anyway) [R]. vlibc's
  include directories were not scanned.
- (g), the accepted form: 15 plain strings in C and 5 in C++ (backslashes `"a\\b.h"`, `"a\b.h"`, `"a\".h"`, `"\x61.h"`, `"\u00e9.h"`,
  `"a\n.h"`, `"a\'.h"`, a trailing blank, `"<a.h>"`, a chain of two macros, `%:include`, `#include_next`, a splice before the name,
  a later redefinition to another string, a header in another directory, `-DHDR="a.h"`): **the three open the same file on each**, c3c
  THROUGH (ac/g/). Refused as they must be: `<a.h >` then `#undef` and a string (redef2), `push_macro` around it, a chain through a
  redefined macro, `-DHDR=<a.h>` redefined later. `#undef` records do not hide a definition (il_def.h:17466) [R].
- A system condition's program macro (H2's path), with the fixture header: a paste of its own, `UINT64_C(1)`, `INT64_C(1)`,
  `__CONCAT(u, 'a')`, a paste one macro further, the GNU comma, `__LINE__`, a formed `#`, and the pasting macro undefined or
  redefined after the include: all refused at the `#define`, in C and (5 of them) C++; H2 itself in C++ too (Audit B's open point).
  Through, and harmless: a plain number, `(UINT64_MAX > 0 && -1 < SIZE_MAX)`, a function-like macro that is not called.
- (a): `offset_of` skips a byte order mark (macro_channel.cpp:1178); a `#line` before the use cannot move the text window (3 decoy
  files: `line_directive_in_verify`); a lone carriage return is refused. The replacement the message names, `__VA_OPT__(,)`: 19 uses
  in C and 4 in C++ (omitted, present and empty, an empty macro, `EF()`, through another macro, in a condition): alike in all three.
- Other condition shapes tried, 31 in each language (ac/o/): plain, `L` and multi-character constants, `true`/`false`, `#elifdef`,
  alternative tokens, signed arithmetic. Only N1 differs among those c3c lets through. `#elifdef` in C++ (EDG 1, gcc 2) and `L'ab'`
  (EDG 2, gcc 1) differ and are already refused.

**2. The last gate: unchanged order, no base refusal lost.** [R] encode.cpp is byte-identical in c3b-src and c3c-src (45101-45130: the
channel check, the configuration macros, the command line's ambiguities, then 683); c3c's change is inside
`report_evaluated_otherwise`. 16 tracked tests with a trigger, drawn at random: tags and lines the same on base and c3c. 14 of the
session's tests (679's four at L9, 683's ten) are as their headers say on c3c (the three `verified` ones only as far as THROUGH); 679's four the same on c2d.

**3. Over-refusals: none new.** [R, ac/ov/] 27 ordinary programs (24 C, 3 C++): `_GNU_SOURCE`, `_POSIX_C_SOURCE 200809L` (and tested in
an own `#if`), `_DEFAULT_SOURCE`, `NDEBUG` with `assert`, `_FILE_OFFSET_BITS 64`, `_TIME_BITS 64`, `_XOPEN_SOURCE 700`,
`__STDC_WANT_LIB_EXT1__`, the `__STDC_*_MACROS`, `_REENTRANT`, `_LARGEFILE64_SOURCE`, `_ISOC11_SOURCE`, over stdio, stdlib, string,
unistd, limits, stdint, inttypes, time, signal, math, wchar, uchar, pthread, sockets, mman, dirent, the C++ `<c...>` headers;
conditions over `INT_MAX`, `SIZE_MAX`, `UINT64_C(5)`, `WCHAR_MAX`, `defined(...)`; `-DVERSION=3 -DDEBUG -DNAME="abc" -DBUFSZ=4096
-DGREETING="hi there" -DVER=0x10203 -DLIMIT=18446744073709551615u -DMY_CFG="cfg24.h"`; `#include MY_CFG`. **c3c answers as base on
all 27.** Three are not THROUGH, on base alike and by older rules: `-D_GNU_SOURCE` and `-D_FORTIFY_SOURCE=2` on the command line (the
driver: "a reserved identifier", decisions 0008 and 0011 item 2; the same programs pass with other `-D`s), and `#define _GNU_SOURCE`
in a C++ file (`annotation_macro_changed`). Fail closed, alike in all three, new in c3c: `#include HDR /* a comment over two lines */`.

**4. Record and page against the code:** S2 and S3 above; nothing false found in either.

## Not determined
- A name that a SYSTEM header's own condition forms by its own paste (`__GLIBC_USE(X)`-like) and that names a program macro: the
  refusal rests on the front end making an invocation record for the formed name [I]. No fixture header pastes in its `#if`, and
  glibc defines its formed names itself. What settles it: a fixture `#if SYSFIX_PASTE(PROG)` with `PROG_x` defined by the program.
- Whether an ordinary code base holds N1's shape (I call it contrived; a search of real sources would settle it).

## Not run / not read
run_tests.py, check.sh, the self-tests (905 is the README's claim), lint, build_docs.sh; the selftest.cpp and encoding.md diffs;
Audit B's "Nothing else found" list (not re-done, as briefed). The worktree's files may be newer than c3c-src: what I audited is
c3c-src and frozen/c3c.
