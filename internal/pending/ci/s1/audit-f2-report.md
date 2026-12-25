# Audit F2 (the narrowed Part F: questions 1713, 1714, 1715), 2026-12-25

Binary 3dfdf21c. [R] = run by me, [I] = inferred. "Accepted" = `silicon_timeout` hook, exit 3. "Verified" = full solver run.
Probes, headers and logs are under `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci/build/ci/s1/audit-f2/` (`m/`: one file set for each probe).

## Verdict: commit after two code changes (B1, B2) and the text changes S1 to S3

- **1713 holds.** I found no program line that reaches a wrong branch. Audit F's F1 to F3 are closed.
- **1714 and 1715 still let wrong programs verify.** The byte pre-filter is not the cause: it said yes in every case. The reader behind it
  misses the line (B1), or 1708's exemption is granted where a paste takes the use apart (B2).
- Neither is a regression: before 1714 no system line was read at all. No installed header has either shape. They block by the rule you
  gave, and because the record says that these constants are refused.

## BLOCKING

**B1. The reader of system files relies on two refusals that only verified files get [R].** `src/backend/annotation_checks.cpp`, the
`system_files()` loop at the end of `report_evaluated_otherwise`, which calls `pp_identifiers`. In a verified file a null character is refused
(0074 item 18 (3)) and so is every `__has_include` (0075 item 10), so `read_identifiers` never had to read those texts exactly. In a
system file nothing refuses them, and the constant or the `#define` is not seen. BIG is 9223372036854775808.

| shape in the system header | result |
|---|---|
| N1 `<NUL>#if -1 < BIG` selects `SFD_SYS` | verified `r == 1`, c23 and c++20 |
| N2 `<NUL>#define SFD_é(v) v ## 8`, program `#if -1 < SFD_é(922337203685477580)` (1715) | verified `r == 1`, both |
| H1 `#if __has_include/**/(<sys//types.h>) && -1 < BIG` (the reader takes `//` for a comment) | verified `r == 1`, both |
| H2 `#if __has_include/**/(<sys/*types.h>)`, `#endif`, then a plain `#if -1 < BIG` (the rest of the file is a comment for the reader) | verified `r == 1`, both |
| `#<NUL>if`; `__has_include(/**/<a//b>)`; a quote in the header name (`<x">`, `<x'>`) after a comment; `__has_embed` likewise; `#define HI __has_include` with `HI(<x">)`; `"x\"` (gcc only, clang refuses it); BIG behind a macro's name | accepted |

For N1, N2, H1 and H2, `r == 0` fails (postcondition), and gcc-16, clang-21, g++-16 and clang++-21 build programs that return 0.

*Smallest closed change [I, not built]:* for a system file, add a raw reading to what the reader finds. Over the spliced text, at ANY
position (not only at a line's start, comments and literals not skipped), find
`(#|%:)(blank|NUL|/*..*/)*(if|elif)`, then take the rest of the line, extended through the next `*/` where a `/*` stands on it. Every
number there, every `u`/`U`/`u8` before `'`, and every identifier run is judged as a constant or name of the line. The same for
`(#|%:)..define` and the name and parameters after it, for (i). It is a superset, so it needs no exact reader.
Cost: 0 of 19,980 condition lines in 8,237 installed files hold such a constant even with comments and strings counted, none leaves a
comment open, and no file holds a NUL [R]. I did not measure names that stand only in a comment on such a line.
Refusing NUL and odd `__has_include` shapes one by one would close these probes, but it is a list and not a rule.
Tests owed: N1, N2, H1, H2, one must-fail each.

**B2. On a system file's own line, 1708's exemption is granted without 1713's condition [R].** Same loop, `const bool grouped {balanced_lists(reached)};`.
This is item C (`sys_brackets`) of tests-2's report. I list it as blocking because the number is WRITTEN in a list that the line reaches,
which the record says is refused; no paste forms it.

    #define SFD_UL_C(c) c ## UL
    #define SFD_LEFT(a) SFD_Q_ ## a
    #define SFD_LEFT2(a) SFD_R_ ## a
    #define SFD_R_SFD_UL_C(x) x
    #define SFD_Q_OPEN SFD_LEFT2(
    #define SFD_Q_CLOSE )
    #define SFD_C1 (-1 < SFD_LEFT(OPEN) SFD_UL_C(9223372036854775808) SFD_LEFT(CLOSE))
    #if SFD_C1        (in the header; selects SFD_SYS 1 or 0)

Verified `r == 1` in c23 and c++20, `r == 0` fails, the four compilers build 0.
*Smallest change [I]:* `grouped {balanced_lists(reached) && refused_paste(macros, c.bare, c.numbered).empty()}`: no number is exempt on a
line that also reaches an unchecked paste. `__GLIBC_USE` lines stay accepted, since they reach no such number. My text scan finds 4 real lines
that reach both, and only because it merges all definitions of `UINT64_C` over all files. One must-fail test owed.

## SHOULD-FIX (the record)

- **S1. Record 0011 item 4 (c)/(d), "What this does not close, and cannot by refusing".**
  - It names only a constant that a paste forms. A paste can also form the NAME of the macro that holds the constant (tests-2, `sys_name`).
  - "Cannot" is too strong: see the narrowing below.
- **S2. One residual class is stated nowhere for system files: text that the readers split differently (0074 item 18 is asked of verified
  files only).** Each is accepted, and at least one compiler takes the other branch [R]:
  - a lone carriage return: `// c<CR>#define SYS 0` (c23 and c++20; gcc and clang both differ);
  - `#ifdef T3\N{LATIN SMALL LETTER E WITH ACUTE}` with `T3` defined (gcc differs; edg-backend-3's residual, not in the record);
  - `#ifdef T3×` (c23: clang differs);
  - `#elifdef` in a skipped group (c++20: g++ differs).
  Also accepted: `#if E(defined(API))` on a system line (both compilers differ). The words "the other texts of this item" do cover that one.
  None is new. One sentence with home M8 is enough; refusing NUL and a lone CR would be free (0 of 8,237 files hold either).
- **S3. `internal/encoding.md` (question 1714) and the comment on `pp_may_hold_constant` in `pp_scan.h`** say that the test never says no where
  the reader finds something. That held. Neither says that the reader itself is inexact on system files; after B1 the text should name the raw reading.

## Your question on the stated limit: yes, a cheap closed narrowing exists, and I would ask the owner

Rule: on a system file's own line, accept a paste in two forms only. (1) The checked `n ## S`. (2) `T ## p`, a macro with one named
parameter whose whole list is a written identifier `T` (no literal prefix such as `u` or `L`) pasted onto the left of the parameter;
then every macro whose name starts with `T` counts as reached by the line, and no number of the line is exempt. Everything else is refused.
Such a paste can only form an identifier that starts with `T`, so the reach is closed again [I].
Evidence [R, text scan of 19,989 condition lines in 8,239 files]: the unchecked pasting macros reached are
- `__GLIBC_USE` (185 lines). All the `__GLIBC_USE_*` macros it can form are 0 or 1;
- clang's `__stdint_join3` through `__INTN_MAX` (1 line, the freestanding branch of its `stdint.h`; I expect no hit in hosted mode [I]);
- `UINT32_C`/`UINT64_C` as `n ## UI32`/`n ## UI64`, which come from merging another platform's definitions into the scan.
Not known: Apple's headers. Not needed for this commit.

## NOTE

- N1. Real programs refused now that the comparisons do not show, fail closed: liblzma's `LZMA_VLI_C(n) UINT64_C(n)` and
  `LZMA_BACKWARD_SIZE_MAX`. `#if LZMA_BACKWARD_SIZE_MAX > 5` was accepted by 42969275 and is refused now [R]. Wrapping makers also stand in GCC's
  `stdint-gcc.h` and in the freestanding branch of clang 21's `stdint.h`; cerastes reads neither in hosted mode [I]. glibc's own makers have the accepted shape.
- N2. A constant macro whose suffix is its own parameter (`#define C(L) L ## L`) doubles its argument. Program lines refuse it. On a system
  line it is part of the stated limit (5 of the fuzz cases below).
- N3. Cost [R, best of 5, `pp_value_wraps_ok.c`, c++20]: 0.13 s before 1714, 0.17 s now. This agrees with the implementer's figure.

## Attacks that did not break it [R unless marked]

- **Fuzz, program lines** (`fuzz.py`): 87,932 valid conditions over random system and program macros (pastes, left pastes, split brackets,
  aliases, chains, redefinitions, `__VA_OPT__`, digraphs, parameters named `L` and `UL`), c23 and c++20. The front end and a compiler
  differ on 5,669; cerastes refuses all 5,669. The same fuzzer finds holes in 42969275, so it can see them.
- **Fuzz, system lines** (`fuzz_sys.py`): 12,135 valid, 776 differ, 673 refused, 103 accepted, all with an unchecked paste (the stated limit).
- **Fuzz, plain expressions** (`fuzz_expr.py`; signs, shifts, `?:`, characters, suffixes): 19,225 valid in the long run, 52 differ, all refused.
- `INT8_C(n)` with an unsuffixed decimal from 2^63, on the line and in a list: refused.
- `0x8000000000000000wb` and `...z` in a list; `??=??=` (an error in all); `_Pragma("pop_macro")` and `__COUNTER__` in a list: refused.
- `__LINE__` in a system list over a spliced line: accepted, and all agree.
- NUL inside a macro's list or after `#define`: refused.
- Pre-filter: a system line with no digit whose constant (a number, or `u8'a'`) stands in another header's list; CR LF inside a splice;
  digit separators with splices; a binary `wb` constant; vertical tab and form feed; an ASCII `\u0042`; U+FEFF: all refused.
- Include tree: `#line`, line markers naming another file, `#pragma GCC system_header`, a computed include, `#pragma once` with mutual
  includes, an include in a function body, no newline at the end: refused. `#import` is a front-end error; `#include_next` found no file in my setup.
- 1713 by reading [I]: a use counts only where the name is no parameter, no operand of `##` and in no call's parentheses, and every other
  occurrence of the name, in strings too, refuses. So (h) on a program line needs nothing more: an unchecked paste refuses the line first.

## Not looked at

The 33,624 and 6,380 file comparisons, the test runs and the self-tests were not repeated. Not run: macOS and Apple's headers, a
preinclude, a file that changes between the two reads, `#include_next` with a second directory, `-D` with a non-ASCII name (tests-3 ran it).

## State

No `sysfix_auditf_*` file is left in the fixture directory and no process of mine runs. I wrote only under `audit-f2/`.
