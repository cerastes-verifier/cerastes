# advisor report 1 (M4.6 session 11, question 679): the record's checkpoint and Q1 to Q3

**Verdict: proceed after the changes. 3 questions settled (Q1 with a condition), 0 the owner's; 3 items for his review list.**
Marks: [R] read in the tree in this call; [K] from my knowledge of libcpp's and clang's lexer sources, NOT probed: each
needs one run of the three compilers on the text given (your `three.sh`) before it enters the record or is dismissed.
The record moved while I read it (rule (4) rewritten, (5) dropped, (6) added): line numbers are as of about 04:45Z.

## Checkpoint: decision 0074 item 18's two paragraphs, 0011 item 4's sentence
The table is not yet "all the ways". Four shapes pass every part of the current text; none blocks the running build.
1. **Blocking. Which line is a directive (no part covers it).** EDG takes `#` for a directive when no token was got from
   the current source line (`lexical.c:18669`); its comment skipper reads the next line with `extend_current_line=FALSE`
   (`:11890`), which clears that flag (`:9743`); `curr_line_began_inside_comment` (`:11902`) is not consulted [R]. gcc
   (the `BOL` flag) and clang (`StartOfLine`) do not take it [K]. Text, C and C++:
   `#if 0` / `x /*` / `*/ #else` / `#define SEEN 1` / `#endif` : EDG defines SEEN, gcc and clang do not. The five readings
   agree. Live form: `DROP(x /*` / `*/ #define SEEN 1` / `)`. It bends column 2 too (`*/ #include <a//b> /*`).
   Refusal: `#` or `%:` first after a block comment that began on an earlier line after a token.
2. **Blocking. Column 1, a sign after `'e`.** `#if 0` / `1'e+'x' /* '` / `#endif` / `#define SEEN 1` / `#if 0` / `*/` /
   `#endif`. The reader takes the sign after e, E, p, P whatever precedes (`pp_scan.cpp:738`, `:1535`), as EDG live does
   (`lexical.c:12464`); EDG skipped reads `1`, `'e+'`, `x`, `' /* '` [R]: code in all five. gcc (`lex_number`:
   `VALID_SIGN (..) && !DIGIT_SEP (cur[-2])`) and clang (`LexNumericConstant` restarts with `PrevCh = 0` after a
   separator) read `1'e`, `+`, `'x'` and a comment [K]. Refusal: a sign after e/E/p/P that directly follows a `'`.
3. **Blocking. Column 2 and part (2), backslashes.** (a) clang's `<...>` takes a backslash as an escape
   (`LexAngledStringLiteral`) [K]: `#include <a\>b>` names `a\` for EDG (`scan_header_name`, `lexical.c:14920`) and gcc,
   `a\>b` for clang, with no comment at all; (2) covers quoted names only; comment form `#include <a\>//b> /*`. (b) gcc
   reads character literals without escapes too on an include-family line (`lex_string`, under `angled_headers`) [K]:
   `#include <stddef.h> '\'' /*` opens a comment for EDG and clang, none for gcc; the cell says only `"..."`.
   One refusal closes both: (2) becomes "a backslash anywhere on an include-family line".
4. **Blocking, C++. A raw prefix that ends a pp-number.** `1p+R"(" /* )"`: clang++ continues `p+` only in a hex number
   outside C, so it reads `1p`, `+` and a raw string; g++ and EDG (`lexical.c:12755`) a number, a string and a comment.
   `1$e+R"(" /* )"`: clang ends the number at `$` [K]. Refusal: (4)(b) also for a raw prefix glued to the end of a number.
5. **Should fix. Part (6).** A `%:` made by a paste is not seen: `#define H % ## :` / `#if H cpu(x86_64)` [K]. System
   macros: say that none holds a `#` in an object-like list (one sweep of the IL's macros), or state it.
6. **Should fix. Stale text.** `0011:172-175` ("reports the pieces of a name between bytes from 0x80 too") and 0074's
   footer (`:926`, "a byte from 0x80 splits a name for the scan") describe the dropped (5); the parts run (1) to (4), (6).
7. **Should fix. The claim (`0074:642-644`, `:695`).** "What a misread line can change ... is where the next lines start"
   is false as a premise: finding 1 and (6) change which lines are directives. Word the claim as the readings known at
   the commit, with the generator's seeds and yield (report 1: about 1,200 files per language accepted by both), and
   compare the states at the end of the file too. 0011's "no hidden read is known to pass" stands only after 1 to 4.
8. **Note.** C++20 `import <a//b> /*` at a line's start: EDG lexes a module directive there (`lexical.c:18164`); gcc
   without `-fmodules` reads tokens. Probe at file scope and inside a dropped macro argument; I expect EDG's error.
9. **Note.** EDG reads strings without escapes on `#pragma include_alias` and `start_map_region` (`pragma.c:2231`,
   `:2302`; `preproc.c:2967`): confirm verify refuses both as unrecognized.
10. **Note, invariant 1.** The analyst's "no repository file flips" predates (4)(a)'s rewrite and (6): rerun it. My grep at
    `c220ed2e`: no tracked test has `/*` on an include, `#warning` or `#error` line, a backslash on an include line,
    `#elifdef`, or a universal character name outside a literal; 12 hold digit separators.

## Questions
**Q1. The rule's form.**
- Soundness first: fails closed in all three options; the comparison is exactly as sound as its table.
- Ruling: settled. (i) the comparison, on one condition: on an include-family, `#warning`, `#error` or `#pragma mark`
  line the owner's wording stays as a floor that does not depend on the table: a `/*` with no `*/` after it on the same
  logical line (raw bytes) is refused, and so is a backslash on an include-family line (finding 3). Logged as a
  deviation for his review with what it accepts that his answer's words refuse: a comment closed on such a line, and a
  digit separator in a skipped group whose quotes pair alike (`1'000'000`).
- Why: the literal (d) cannot be built (the scan does not know skipped groups; refusing every separator inside a
  conditional refuses guarded headers) and (ii) leaves known siblings unsound. But the analyst found six holes in the
  first half hour and findings 2 to 4, if the probes confirm them, are three wrong cells more (handoff §6: a hand-written
  reader meets a new disagreement each round), so the lines where the three lexers have special modes should not rest
  on the table alone. The floor costs one accepted form,
  `#include <stddef.h> /* over two lines */` (the new `tests/scalar/source_include_comment_two_lines.c` becomes a
  must-fail, question 160).
- The alternative: (iii) as written refuses `#include <x.h> /* note */` and every guarded digit separator; (i) bare
  accepts `#include <a\>//b> /*` if finding 3 holds.
- Agrees with the caller: partly. The mechanism yes; the caller missed that it trades approved refusals for a model.

**Q2. Shapes outside the approved list.**
- Soundness first: unsound today; (i) fails closed, (ii) accepts a known risk and is not mine to choose.
- Ruling: settled, (i): refuse them here, each stated in the record with its must-fail and must-verify test and the
  page, listed in the status entry as settled without the owner. Findings 1 to 4, once probed, come under the same
  ruling. A shape that cannot be refused by positive identification in this session is stated open and unsound and is
  the owner's at the close. If any existing `expect:` line would change, that test is the owner's (invariant 1).
- Why: standing rule (a choice with a fail-closed side; a soundness finding with a fail-closed fix); nothing at
  `c220ed2e` flips by my grep. For his review by name: `#elifdef`/`#elifndef` refused under `--std=c++20` is a limit an
  ordinary user meets (g++ 16 is silent); and the session grew from five spellings to a table and five parts, with four
  shapes more pending: raise the size at the close.
- The alternative: (ii) leaves a wrong program verifying through a null character, `"a\"b"` and `#elifdef`.
- Agrees with the caller: yes.

**Q3. The diagnostic.**
- Soundness first: no soundness content.
- Ruling: settled: the new tag `ambiguous_source_text` with its own message (`diagnostics.def:88`); the `0$'x'` refusal
  keeps `preprocessor_scan_incomplete`, and every refusal of today keeps its tag, its text and its `expect:` lines.
- Why: message wording is the advisor's; the old message names `__COUNTER__` and `_Pragma`, which is false for a
  shape that needs no macro.
- The alternative: one tag for both means a false message, or re-tagging existing tests (invariant 1, the owner's).
- Agrees with the caller: yes.

## Checked
Read [R]: the brief; the state log; both analyst reports and `model.py`; Audit A3; handoff §3, §4, §7, §8; questions 677
to 681 and the standing rule (`internal/questions.md:31`); the diff of 0074 and 0011; `pp_scan.cpp` (splices, numbers);
EDG `lexical.c` (splices in GNU mode `:10084`, which `--clang_version` turns on, so backslash, blanks, newline splices
for all three; digit separators; the pp-number tail; header names; directive detection), `preproc.c:703-812` (the skip
loop). Taken from the brief and reports unverified: every probe outcome, the analyst's counts, that verify refuses
unrecognized pragmas. Not read: the new code beyond the two places cited, the pages, the new tests' bodies.

## Needs
- One three-compiler run each of the texts in findings 1 to 5 and 8 (EDG in compile mode, per the analyst's caveat).
- The analyst's repository check rerun on the record's current text, with the floor of Q1.
