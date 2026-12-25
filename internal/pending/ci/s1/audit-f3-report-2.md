# Audit F3, report 2: the fixes of F3-1, F3-2 and S1, 2026-12-25

Binary 11c04f34 (checked). [R] = run by me, [I] = inferred. "Accepted" = `silicon_timeout` hook, exit 3. "Verified" = full solver run.

## Verdict: commit

F3-1, F3-2 and S1 are closed, and I found nothing that the three changes opened. One older hole of another kind is left (R1 below). It is
not in the record's stated limits, so the record must name it, or the small change below must be built.

## 1. Closed? Yes [R]

Every earlier probe that differed is refused now, in each mode it was run in: `*/*`, `/*/`, `__has_include` behind a macro, `__has_embed`, `'/*'`
behind a NUL, a name on the continued line whose list holds the constant, the raw string on `#if`, on `#elif` and behind a NUL, and
`\<NUL>` before a line end. The three new tests are refused at L8 in all their modes.

## 2. The raw string refusal [R]

- Seen: `R"`, `LR"`, `uR"`, `UR"`, `u8R"`; a splice between `R` and the quote, also with blanks after the backslash; a splice inside `u8R`;
  a prefix after a UTF-8 `×`.
- After `\u00d7`, `\N{...}`, `1`, `$` or `"a"` the front end does not read on over the line, and gives an error (#18), so the program is refused.
- c23: `R"(x)"`, `u8R"(x)"`, `LR"y"` on the line and `R"z"` in its comment are accepted.
- C++: `FOR"x"` on the line and a raw string in a `#define`'s list are accepted. `// see R"x"` on a condition line refuses (fail closed).
- Real libraries: a program with 27 C and POSIX headers (c23) and one with 21 libc++ headers (c++20) are accepted. My scan, wider than before
  (11,868 files, 30,942 condition lines), finds a NUL, a raw string's prefix or a changed end only in the session's own fixture headers.

## 3. Opened by the changes? Nothing found

By reading [I]: only a comment or a raw string carries a condition over a line end. Every `/*` before the end is followed and any raw
string's prefix refuses, so the text is a superset. The pre-filter says yes for both new cases. The NUL check runs before the pre-filter.

## R1. Left, and in no stated limit: a wide character constant with several characters, in C [R]

System header:

    #if L'ab' == 97
    #define SFD_SYS 1
    #else
    #define SFD_SYS 0
    #endif

Program: `f` returns `SFD_SYS`. cerastes, c23: `r == 1` verified, `r == 0` fails (postcondition). gcc-16 and gcc-15 build a program that returns 0
without a warning; clang-21 refuses the header. The front end keeps the first character, gcc the last. Also accepted: the constant in a
system macro's list that a system line reaches (w2), and `L\<newline>'ab'` (w4).

- The cause is older than the session: #26 is an error in verify mode, but the front end drops it in a system file. On a program's own
  line, in an expression, and where a program's line or expression uses a system macro with such a list, it is refused (#26). In c++20 it is an error.
- **A closed change exists; no exact reader is needed.** Count `L` directly before a `'` as a constant of (c) when more than one character
  or escape stands before the closing quote: on a system file's condition line, in a system list that such a line reaches, and in the
  pre-filter. Not every `L'`: glibc's `bits/wchar.h` has `#elif L'\0' - 1 > 0`, which must stay accepted. No installed condition line or
  `#define` list holds such a constant (text search, single lines).
- If it is stated instead, one sentence for "What this does not close": "in C, a wide character constant with more than one character
  (`L'ab'`) on such a line or in a system list it reaches, of which the front end takes the first character and gcc the last".
- I compared 74 plain conditions (characters, shifts, wraparound, `?:`, suffixes) in both modes. This class is the only difference.
  Wraparound and bad shift counts on a system line are refused (#3634, #61, #62).

## NOTE

- The record still says "a null character counts as a blank everywhere". Every NUL refuses the program now, so the sentence is out of date.

## Not looked at

The differentials, `run_tests.py`, the self-tests, macOS, and Audit F2's fuzzers on this binary. No `sysfix_auditf_*` file is left, and no process of
mine runs. I wrote only under `audit-f3/` apart from the temporary probe headers.
