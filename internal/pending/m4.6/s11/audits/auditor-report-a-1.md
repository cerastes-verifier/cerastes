# auditor-a report 1 (M4.6 session 11, question 679): VERDICT BLOCKING

Audited: snapshot A `5947e44f` (diff from `c220ed2e`) and `edg-backend-679/c2-vs-snapA.diff`. Binaries: `frozen/c1` (sha256 4be1615a...),
`frozen/c2` (820bc8ce...), `frozen/base` (369b0010...). 05:02Z to 05:34Z (of the 75 minutes). Marks: [R] = I ran it or read it this session; [I] = inferred.
"THROUGH" = `cerastes verify --cerastes_verify_selftest=silicon_timeout` answers "Silicon did not finish within 0 seconds".
EDG's reading = `frozen/base/cerastes-fe` in compile mode (a `static_assert(V == EXPECT)` per value), gcc-16 and clang-21 the same with
`-fsyntax-only`. All three full `cerastes verify` runs are used (B1, B2, B3). Probes: `/tmp/claude-1000/s/860142821605/scratchpad/aa/`
(`bin/tri.sh`, `bin/trid.sh`, `full/`, `b2/` to `b18/`): copy what you want to keep, the scratchpad is not durable.

**Answer to the main question: yes.** Three shapes still reach "verified" with a wrong postcondition on this build; each is older than
the session (frozen/base lets it through too). None is in the record's table or in parts (1) to (6).

## Blocking

**B1. C++20: a line splice right before a raw string's closing quote. Unsound; live text and skipped groups; EDG against gcc AND clang;
base shares it.**
`R"x(a)x\<newline>"`: EDG ends the raw string there, gcc and clang do not (the splice is undone inside a raw string, so `)x\<nl>"` is
body). EDG source [R]: `third_party/edg/src/lexical.c:13895-14029` (`is_closing_raw_string_delimiter`): a line modification located
at the closing quote itself is outside both compared ranges, so the delimiters "match". The scan reads the closing from the text as
written (`pp_scan.cpp:1690`, gcc's and clang's reading) in all five readings; no reading is EDG's.
- [R] `full/a1_raw_close_splice.cpp`: `#if 0` / `R"x(a)x\` / `" /* )x"` / `#endif` / `#define V 1` / `#if 0` / `*/` / `#endif`, then
  `int f(void) CERASTES_ENSURES(r, r == 0) { return V; }` with `V` defaulting to 0. **frozen/c1 full run: "verified", rc 0.** g++-16 and
  clang++-21 build it and `f()` returns 1.
- [R] Live form, no skipped group: `#define DROP(x)` / `DROP(R"x(a)x\` / `")` / `#define V 1` / `DROP("b)x")` (`b4/live_close_splice.cpp`):
  EDG 1, gcc 0, clang 0, all three accept, c1 THROUGH. Also without a delimiter (`R"(a)\<nl>"`), with `u8R`/`LR`, with a blank after the
  backslash, with CR LF, and in a user header (`b8/`): all EDG 0 / gcc 1 / clang 1, c1 THROUGH.
- A splice inside the delimiter or between `)` and the delimiter is read alike (`b8/close_mid.cpp`, `close_paren.cpp`) [R].
- Fix (fail closed): in C++, refuse a line splice inside a raw string literal (from its quote to its closing quote), or add the reading
  that closes at `)delim` + splice + `"`. This is also an EDG bug candidate (`internal/edg_bugs/`; not checked on upstream main).

**B2. C++20, skipped groups: a raw string delimiter that only EDG accepts. Unsound for a clang build (g++ rejects the file); base shares it.**
EDG takes any characters up to the `(` as the delimiter in a skipped group and only remarks (`lexical.c:14686-14796`,
`scan_raw_string_delimiter`: `es_remark` when `currently_in_pp_if_skip`; a splice counts as an invalid character and is accepted too) [R].
Clang in a skipped group gives up the raw string at an invalid delimiter character and resumes after the next `"`. The scan's (4)(c)
allows every character but blank, `(`, `)`, `\`, `"` and reads the delimiter from the spliced copy (`pp_scan.cpp:1434-1437`, `:1683`).
- [R] `full/a3_raw_delimiter_splice.cpp`: `#if 0` / `R"\` / `(" /* )"` / `#endif` / `#define V 1` / `#if 0` / `*/` / `#endif`,
  `ensures r == 1`, `return V`. **frozen/c2 full run: "verified".** clang++-21 builds it, `f()` returns 0. g++-16: "invalid character '\'
  in raw string delimiter" (an error even in the skipped group).
- [R] The same with a delimiter character U+00E9, U+00D7, byte 0xFF, 0x01 or 0x7F (`b3/delim_*.cpp`): EDG 1, clang 0, gcc rejects, c1 THROUGH.
  `$`, `@`, backtick and `'` are read alike by EDG and clang.
- Fix: (4)(c) accepts only delimiters of the basic characters all three take (letters, digits, `_{}[]#<>%:;.?*+-/^&|~!=,'`) with no
  splice between the quote and the `(`; anything else is refused.

**B3. C23 and C++20, live text: `<...>` on an `#include` line after a macro. Unsound for a clang build (EDG = gcc); base shares it.**
Clang keeps its header-name mode while the first token is being expanded: after a macro that expands to nothing, and inside a macro's
arguments, `<...>` is one header name and nothing in it is expanded. EDG and gcc read tokens there and expand them. The table's clang
cell ("the first token: `<...>`") is wrong for this; `pp_scan.cpp:1553-1565` follows the table.
- [R] `full/a2_include_after_empty_macro.c` with `-I b11/inc` (`qqqq.h`: `#define V 1`; `7.h`: `#define V 2`):
  `#define qqqq 7` / `#define EMPTY` / `#include EMPTY <qqqq.h>` / `ensures r == 2`, `return V`. **frozen/c2 full run: "verified".**
  gcc-16 builds `f()` = 2, clang-21 builds `f()` = 1.
- [R] Same outcome (EDG 2, gcc 2, clang 1, c2 THROUGH): `#include EMPTY EMPTY <qqqq.h>`, `EMPTY() <qqqq.h>`, `#include ID(<qqqq.h>)`,
  `ID() <qqqq.h>`, `#include_next EMPTY <qqqq.h>`, and in C++20 (`b11/einc*.c*`).
- A listed name or `__COUNTER__` in that place is still refused (`b14/`: `config_macro_read`, `preprocessor_state_change`) [R]: the hole needs
  only an ordinary macro of the user's.
- Fix: on an include-family line, refuse a `<` that is not the first token after the directive's name.

**B4. Computed `#include`: the three build the name from tokens differently. Unsound, contrived (needs two files whose names differ by a
space); evaluation, not reading, so it is question 683's class; base shares it. Your call whether it blocks this commit.**
[R] with `b13/inc` holding `a.h`, ` a.h`, `a .h`, `a.h ` (c2 THROUGH for each, no full run): `#define HDR <a.h >` + `#include HDR`: EDG
`a.h`, gcc `a.h`, clang `a.h ` · `#define E` + `#define HDR <a E.h>`: EDG `a .h`, gcc `a.h`, clang `a .h` · `#define HDR <ID( a).h>`: EDG
`a.h`, gcc ` a.h`, clang `a.h`. "verified" is [I] here (hook only). Closing it by text needs "no `<` in a macro that an include line
reaches", or refusing computed includes; not built, not recommended without the owner.

## Should fix

S1. **The record's table, two cells (0074 item 18, (1)).** Clang live: see B3. Gcc: "every `<...>` of the line" holds only until a macro
is expanded on the line; after it gcc reads tokens (`#include EMPTY <qqqq.h>` includes `7.h`) [R]. No hole of its own (EDG agrees).

S2. **The floor fires inside block comments** (`pp_scan.cpp:1343-1432`, `check_line_floor` does not track comments). [R]
`b9/floor_in_comment.c`: `/*` / `#include "a\b.h"` / `*/` is refused by c1 (base accepts; the three read it alike). Fail closed. The
record's (2) says "a line on which the three lexers have modes of their own"; a comment line is not one. State it in the record and the
page, or track block comments. [I] the same holds inside a C++ raw string.

S3. **Page, snapshot A's text** (`doc/modules/ROOT/pages/verifying.adoc`, "Text that compilers read differently"): false against the
code [R]: "A comment after an ordinary header name ... may run over several lines" (the floor refuses it); "a backslash in a header name
between quotes" (any backslash after the name); "a character outside ASCII right before a quote, a full stop or `<`" (anywhere outside
comments and literals, and every UCN); (4)(b) after a number, (4)(d), (5), (6) are missing. The working tree's page was rewritten after
the snapshot and covers these; still to add there: S2, and after the fixes B1 to B3. "nothing can hide from the scan there" (snapshot)
is an overclaim; the working tree's wording ("are known to") is right.

S4. **0011 item 4's sentence** "no hidden read is known to pass at that amendment": true for listed names in my probes (`b14/`), but the
record's "(4)(a) ... B2 refused as a whole" rests on `<...>` of an include line being exempt from (4)(a) (`header_end`,
`pp_scan.cpp:1563`); with B3's fix the exemption is safe, without it `#include EMPTY <×qqqq>` is THROUGH (EDG `×7`, gcc `×7`, clang
`×qqqq`; `b10/cinc1.c`) [R].

## Notes

N1. For question 683's commit, not this one [R, `b16/`]: an unsuffixed decimal constant from 2^63 to 2^64 - 1 on an `#if` line
evaluates differently, in C23 and C++20: `#if -1 < 9223372036854775808` is true for EDG, false for gcc and clang (both warn, both
accept); also `18446744073709551615 == -1`, `-9223372036854775808 < 0`. c1 and base THROUGH. The record's (d) starts at 2^64; the
pinned `source_largest_integer_in_if.c` uses a `u` suffix and is not affected.
N2. il-analyst-679b's `%` hole in (6) is confirmed known; I did not re-probe it.
N3. c2's diff read in full [R]: own-file macros left to the file scan ([I] sound: every own macro is a `#define` line of a scanned
file, and `read_line_ends` tracks `object_list`); `-D` bytes from 0x80 refused outside literals. `-D` literals with `ê` (`L'ê'`,
`u'ê'`, `u8"ê"`, `"ê"`) agree in all three; a newline in a `-D` value is EDG's error #561; `-DV=1//+1`, `1/**/+1`, a trailing
backslash agree or fail closed [R, `b6/`, `b16/`]. A system macro's object-like `#` is not read: stated only in `pp_scan.h`.
N4. Tests: the snapshot holds none; the working tree has 46 `source_*` must-fail and 15 must-verify files. Not run, not mapped to the
parts one by one. No must-fail exists for B1 to B3.

## Read alike by all three (no finding) [R]
Control bytes 0x01-0x1F and 0x7F before `#else`; VT and FF as blanks; Ctrl-Z; `??=` and `??/` (no trigraphs); backslash + blank/tab/FF/VT
+ newline; a splice inside `*/`, inside a directive name, inside a raw prefix before its quote; a splice before `#`; a header ending in
`\<nl>`, in a backslash, without a newline, or in an open macro call; invalid UTF-8 in comments and literals (strings: EDG's error #870);
raw-string look-alikes in C; `import`/`export import`/`module` lines in C++20; a function-like macro's name followed by a directive
line; `#undef`/`#define` of macros inside a macro's arguments; `#line`, `#ident` and 32 `#pragma` lines with a comment that runs on (31 alike, one an EDG error);
`#import` (EDG error #11 in C); `#pragma once` through a symlink, hard link, `./`, `../`; `#include_next`; 40 `#if` expressions (of
those all three accept, only N1 differs); a splice inside `/*`, `//`, `%:`, before a closing `"` or `'`; a raw string over lines in a
macro's arguments with a `#define` line or a comment in it; `defined` out of a macro (5 forms); stringizing with comments, blanks,
empty macros and adjacent tokens (8 forms) (`b19/`, `b20/`).

## Job by job
1. Done: B1 to B4, N1. 2. Table: S1; (5) and the per-newline comparison read, no accepted file found while a rule applies; early
returns: an unreadable file and an unterminated literal are each an error [R, `annotation_checks.cpp:2531-2584`]. 3. **Not determined**:
`edg-backend-base-report-2.md` says the c1 differential did not complete; its one known change is question 684's. 4. B2 of Audit A3: no
listed name or `__COUNTER__` found hiding (identifiers, numbers, literals, the include line: `b14/`), [I] for raw strings. 5. S3, S4.

## Not checked
Upstream EDG main for B1 and B2. The il-analyst's generator and model. `scripts/check.sh`, `run_tests.py`, the self-tests. The letter
table's 26 ranges against the sweep. 0011's question 683 sub-item beyond N1. macOS. The state file: I cannot write under `$S`; my notes
are `/tmp/claude-1000/s/860142821605/scratchpad/aa/state.md`. No process of mine is running.
