# Re-read Q2 (Opus): what is new in the text and pragma rules since Audit Q; build frozen/p3all against frozen/p3base

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/b2, Q = S/auditor-Q2 (my scratch, 6 MB). The p3all checksums match.

"Accepted" means the `silicon_timeout` hook reached Silicon (exit 3). "Refused" means exit 2.

## Verdict

**Nothing blocks.**
- I found no program that p3all accepts and whose raw literal, literal bytes or `__real__` words the front end reads differently from g++ 16 or clang 21.
- Nothing that pp5 refused is accepted now, over Audit Q's 126 programs.
- The three diffs add no inhale, assume or axiom, and no Viper encoding rule.

## Blocking

None.

## Should fix (none is unsound)

**1. The page draft states the bytes rule too narrowly** (S/drafts/pages.py:38).
- It says "bytes that are not valid UTF-8 in a string or character literal **with a prefix**". The rule refuses them in every literal, in C and C++.
- A Latin-1 C file with `#define PLACE "caf\xE9"` was accepted by p3base and is refused by p3all (Q/w/n/l1.c). This is the likeliest refusal in old, ordinary code.
- P's report 3 has the right sentence ("with or without a prefix: write it as a `\x` escape").

**2. The page draft misses rule (4''') and narrows (4'')** (S/drafts/pages.py:37).
- The backslash, blanks and line's end rule has no entry.
- (4'') applies to every directive's line except `#warning` and `#error`, not only to `#define`.

**3. The reason given for (4''') is wrong** (`kRawBlankCause` in src/backend/pp_scan.cpp, rule (4''') in pp_scan.h).
- Both say GCC "drops the blanks". GCC 16 writes **one space** in their place.
- Elements of `R"(a\<blanks><newline>b)"`:

| Blanks | g++ 16 | clang 21 |
|---|---|---|
| one space | 97 92 32 10 98 0 | the same |
| one tab | 97 92 32 10 98 0 | 97 92 **9** 10 98 0 |
| two spaces | 97 92 32 10 98 0 | 97 92 32 32 10 98 0 |

- So exactly one space is read alike and is refused without need. I would keep that refusal and correct the message and the comment.

**4. The three new scan rules have only self-tests so far.**
- S/drafts/2029/tests holds nothing for (4''), (4''') or (4a''). test-mutator-E's briefing, item 2, names the third and fourth case of 2025 and q1.cpp, so this is owed and not forgotten.
- Must-verify twins that I proved with Silicon on p3all (exit 0), with both binaries agreeing:
  - Q/a/r02_crlf_arg.cpp: a raw literal over a CR LF as a macro's argument, 4.
  - Q/u/u03_splice_in_char.c: a valid UTF-8 character cut by a line splice, 3.
  - Q/u/u06_bom_in_lit.c: a byte order mark inside a `u8` literal, 5.

## Question 1: does each rule refuse every form of its kind?

**Known programs.** p3all refuses all of them. Binaries, g++ then clang:

| Program | p3base | p3all | g++ | clang |
|---|---|---|---|---|
| rawmacro/a.cpp | accepted | 2 | 4 | 4 |
| badutf8/a.c, a.cpp | accepted | 2 | 3 | refuses the file |
| badutf8/plain.c | accepted | 2 | 3 | 3 |
| real/a.cpp, b.cpp | accepted | 2 | 5 | 5 |
| real/d.c | accepted | 2 | 2 | 1 |
| hdl/q1.cpp | accepted | 2 | has no `main` | has no `main` |

**(4'') raw literal over a line's end in a directive** (Q/a/d*.cpp, Q/x).

| Form | p3all |
|---|---|
| Directive behind a multi-line comment, `%:define`, `#` and `define` over splices, form feed and vertical tab before `#` | refused |
| Splice between `R` and the quote, second literal of a list, no blank after the name or `(x)` | refused |
| CR LF, delimiter with `)"` and a newline inside | refused |
| `#define` inside a macro's argument, inside `__VA_OPT__`, in an included `.h`, through `#include H` | refused |
| Raw literal in `#if`, `#elif`, behind `#else` or `#endif` | refused |
| Behind an unterminated apostrophe in an `#if 0` group | refused by the older rule |
| Lone CR | refused by rule (3), by the code; not run |
| U+2028, NEL, form feed, vertical tab in the literal | accepted, no line's end for any of the three; proved, binaries agree |

**Raw literals that stay accepted** (Q/raw.py, raw.txt).
- I compared every element for 22 bodies in 23 placements: direct, as an argument in several nestings, pasted to `u8`, `L`, `u` or `U`, stringized, joined, and inside a class template's member.
- 491 of 506 are equal in the front end, g++ and clang. The other 15 stop the front end with an internal error (note 1).

**(4''') backslash, blanks, line's end.** Space, tab, form feed, vertical tab, mixed blanks, CR LF, a second backslash, a delimiter, a macro's argument: all refused. No-break space is not a blank for either compiler.

**(4a'') bytes** (Q/u, in C and C++).
- Refused: cut sequences, bytes behind an escaped quote or an apostrophe, pasted prefixes, raw literals, `#line`, `static_assert`, header names, stringized literals, bytes in a raw delimiter, command-line macros (also unused ones).
- A name with an overlong `A` in `#pragma push_macro("\xC1\x81")` is accepted. The front end reads it as the compilers do: its `-E` gives `return 2`, both binaries return 2, and the false claim fails with Silicon (exit 1).

**Fuzz** (Q/fuzz.py, seed 2): 2,500 random texts of raw and ordinary literals, splices, blanks, comments, digraphs, macro arguments and bad bytes, in and around `#define`.
- 1,086 of them expanded differently from g++ or clang, or held a bad byte or a blank splice.
- 852 are refused by these rules, and the rest for other reasons, mostly front-end errors. None is accepted.

**System headers and the command line** (scratch copies of both binaries in which only the fixture path was changed).
- A system macro that holds a raw literal over a line's end is **not** seen by (4''), because the front end has already rewritten the text. Length, element, array bound, enumerator, `case`, `static_assert`, `if constexpr` and initializer uses are all refused in both builds by older rules (Q/s). No `#define` in the installed include directories holds a raw literal.
- Bytes in a system macro's literal are refused.
- A newline inside a `-D` value is a front-end error (#561).

**2034, the four words** (Q/k, Q/s).
- Refused: made by a paste, by two nested pastes, by a splice; from a program, command-line or system macro, also in `decltype` and `__typeof__`; in a precondition and in `CERASTES_CHECK`.
- Accepted, rightly: in a string, in a skipped group, when the program defines the word away, and longer names.
- A type that a system header itself computes with these words is exempt by design. A search of the include directories for the words directly under `decltype`, `typeof` or `sizeof` found only `<tgmath.h>` macros, which expand in verified code and so are covered.

## Question 2: does a verified test or an ordinary program fall?

- I read P's finished comparison (cmp4) and did not rerun it: 1,141 runs, three differences. Two are C5's text on `system_pragma_macro_tail.c`. The third is `own_text_false_include_raw_string.cpp`, question 2037, which the owner has answered.
- Ordinary code that falls now: Latin-1 literals (item 1), and multi-line raw strings in a `#define`, used or not.

## Question 3: is anything accepted that Audit Q's build refused?

No. Over Audit Q's programs: 100 refused by both, 26 accepted by both. One refused program (d25.cpp) gets one more report.

**C5.** By the code, the message now asks only the written places of the operand, which answers Audit Q's should-fix 3. I did not rerun msg1.c and msg2.c with the `drop_pp_scan` hook.

## Notes

1. **Front-end crash, fails closed, in both builds:** a raw literal that holds a character outside ASCII and a line's end, as a macro's argument, stops with `internal error #2656 ... util.h line 3796` (exit 3). Both binaries return 5 for Q/x/ice_utf_nl_arg.cpp. I found no draft or entry in internal/edg_bugs that names it.
2. `decltype(__extension__ x)` is still accepted by p3all (Q/k/n6_ext.cpp, binaries 5 and 5). It is C7's case: frozen/dev9 refuses it. The literals commit alone does not close it.
3. The comment line src/backend/pp_events.cpp:160 is 151 characters long. The pinned clang-format reports nothing on the five changed files.
4. `cerastes --selftest` on p3all: 1,694 checks passed.

## Not reached

- `run_tests.py`, the whole regeneration, the scripts' self-tests, and P's sweep over all system headers.
- `--stdlib=libstdc++` for any of these programs.
- `$` and names with a universal character name after a literal: Audit Q's ground, not repeated.

## Departures

- I ran no more than two verifier runs at a time, all through `memrun`; the front end's comparisons used up to four processes.
- Three of my commands used `cd /`, and one subshell used `cd` into S/frozen/p3all to check the checksums, which lies inside the worktree. Nothing was written there.
- I deleted the patched binaries; Q/probes.py needs them made again. None of my processes is left running.
