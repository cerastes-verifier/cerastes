# Audit Q (Opus): question 2029 and record 0084 C5, build frozen/pp5 against frozen/base

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/b2, Q = S/auditor-Q (my scratch, 238 MB). The pp5 checksums match.

"Accepted" means the `silicon_timeout` hook reached Silicon (exit 3). "Refused" means exit 2.

## Verdict

**Nothing blocks either change.**
- **2029 (C++):** I found no accepted program in which a literal touches a name that g++ 16, clang 21 and the front end read differently. C is unaffected.
- **C5:** no refusal of the base disappears. The new gate condition is the old one with more conjuncts, and no program I ran on both builds went from refused to accepted. What is still accepted is the residual stated in 0017 item 4.
- The diffs add no inhale, assume or axiom, and no Viper encoding rule.

## Blocking

None.

## Should fix (none is unsound)

**1. The accepted class of 2029 has no must-verify test.** S/drafts/2029/tests/scalar/literal_before_macro_name.cpp covers only a space between literal and name. That a name with one `_` stays accepted rests on the self-test alone.
- Add `#define _sep , 7,` with `return PICK("k"_sep);` and `r == 3`.
- pp5 accepts it by the hook; the g++ and clang binaries both return 3 (Q/d/d14.cpp).

**2. `system_pragma_counter_operand.c` does not pin C5, and its "Pins" line gives the wrong reason.**
- The base refuses it with the same two errors as pp5.
- The first error says `"_Pragma" outside every macro in a system header`. That is 0074 item 18's refusal, not C5's.
- Move the header's operator into a system macro. By audit P1's S3 the base refuses that form too, so describe it as a pin of the operand's macros in the chain.

**3. The new message can be false** (src/backend/pp_events.cpp, `operand_from_program` and its comment).
- Header: `#define QFULL _Pragma("GCC ivdep")`. The program writes only `QFULL`.
- pp5 says the macro "takes its operand, in whole or in part, from the program". The operand is entirely the header's.
- Cause: `platform_operand` also asks for the outermost position, which is the program's use of the macro.
- I saw it only with the `drop_pp_scan` hook, because the scan normally reports first (Q/c5/msg1.c, msg2.c).
- Fix: ask only `orig_seq` of the operand's positions there, or keep the old text.

**4. State why `#pragma` lines are exempt from 2029** (pp_scan.h rule (4'), and the lambda in pp_scan.cpp).
- It is safe today only because `pp_accepted_pragma` accepts no line with a word after the literal.
- `push_macro("A"s)`, `push_macro("A"_x)`, `pop_macro("A"_x)` and `GCC diagnostic ignored "-Wall"s` are all refused by both builds.
- A later widening of that list would open the hole, so the comment should name the dependency.

**5. Over-refusals for the page.** The base accepts all of these and pp5 refuses them. Both binaries agree on each:

| Program | g++ | clang |
|---|---|---|
| `using std::literals::string_view_literals::operator""sv;`, nothing else | 5 | 5 |
| `#if 0` holding the prose `it's the caller's job` | 5 | 5 |
| `#define FMT(x) "%"x`, never used | 5 | 5 |
| `-DQ="a"s`, never used | 4 | 4 |

- The second is the likeliest in ordinary code. A line with three apostrophes was already refused by the base (`preprocessor_state_change`).
- I would keep all four refusals and state the first two on the page.

## Claim 1: 2029

**Known programs.** y4, y5, n3, v1 to v3 and E3's three: base accepts, pp5 refuses. Binaries, g++ then clang:

| y4 | y5 | n3 | v1 | v2 | v3 |
|---|---|---|---|---|---|
| 7, 7 | 7, 5 | 7, 3 | 4, 4 | 4, 4 | 11, 11 |

**Fuzz in C++** (Q/g/fuzz.py).
- 13,500 random texts of touching literals, names, numbers, splices and comments. About 700 of them could not be compared, because a generated comment swallowed the lines after it.
- The front end and g++ differed in about 1,380. pp5 refuses every one that is a token difference.
- What was left: white space beside an empty macro (note 1), and one generated text that opened a comment.

**Fuzz in C** (Q/g/fuzzc.py). 6,000 texts, including `u8"q"` and `L'w'`. No token difference between the front end, gcc and clang.

**The attacks you listed:**

| Attack | Result |
|---|---|
| Splice, two splices, backslash plus blank or tab | refused |
| `_` splice `_x` | refused by the self-test; I ran `"a"\ <newline>__x`, refused |
| `??/` | no splice in C++20 for any of the three; refused for another reason |
| `\u00e9` or `_\u00e9` after a literal | refused, universal character name rule |
| `_é` | accepted; pp5 verifies 7 with the prover, both binaries 7 |
| `$` | from the implementer's table and the self-test only |
| A macro parameter named `_x` (`#define F(_x) "a"_x`) | not substituted by any of the three |
| `"a"_Pragma("x")` | refused |
| Literal made by a macro or `#`, then a name | two tokens for all three |
| Paste `"a"##s`, `"a"_##_y` with the name a macro | g++ refuses the program |
| Digit separators (`1'"a"s'`, `0x1'"a"s'`, `1'-'2`, 10 in all) | read alike, lengths equal to both binaries |
| Macro in the program's `.h` or `.inc`, on the command line; a `.c` file with `--std=c++20` | refused |
| Literal ending an included file | separate tokens; refused for another reason |
| `#include "h"s`, `__has_include("h"s)` | refused |
| `#line 5 "a"s`, `#if 'a'E` | front-end error |
| Pair behind a `#pragma` line with a multi-line comment or raw string | refused |

**Installed headers.** I searched the `#define` lines under /usr/include for touching literals and found none. In C++ mode, eight groups of C headers (460 headers) pass both builds equally.

**Drafted tests.** All six behave as their `expect:` lines say on pp5. I ran the two must-verify and the two postcondition tests with the prover.

**Self-test.** 1,497 checks passed.

**The implementer's table, recomputed.** It confirms the rule, with one exception to the report's sentence "no difference at all". `_\u00e9` differs in all 176 rows, by spelling, and the universal character name rule already refuses it.

## Claim 2: C5

I used scratch copies of both binaries in which only the compiled-in fixture path was changed, so that my own system headers were read. That gave 73 header and program pairs, in C and C++ (Q/c5/).

- **Refused by both builds:** every split form. That covers `SF_OP`, open `(`, open string, half a stringized argument, an operator made by paste or by a nested macro, macros with an open argument list (also one that takes the loop itself), program and `-D` macros in the operand, and `#line` or line markers by the program. `__pragma` is a front-end error here.
- **The gate itself now refuses** `QOP` + `("GCC ivdep")`, which the base's gate accepted (seen with `list_events`).
- **The gate alone still accepts** a header that ends inside a macro's argument, as the comment says. It also accepts one form the comment omits: `_Pragma(`, the string and `)` from three *system* headers in turn (Q/c5/openn_iv.c). The driver's check refuses both.
- **Still accepted by both builds:** only whole operators inside a system macro, or a whole `#pragma` line, as a header's last text. This includes an operator built by paste, a prefixed or raw string, and a tail that a program or `-D` macro selects by `#ifdef`. gcc -O3 returns 2 on several, for example Q/c5/r_whole_paste.c and r_d_cond.c. This is 0017 item 4's stated hole, owed to M8.
- **Drafted tests:** the five give the expected refusals. The three `split_*` tests are refused by the base as well, as they say themselves, so the draft in `EventsReaderTests` is C5's only real pin. I read that draft and the implementer's log (13 OK) and did not run it.

## Claim 3: over-refusal

- Accepted by both builds: `1'000`, `0x0'0'0`, `case'b':`, `x=='c'?5:`, and text in comments.
- Refused by both builds, for older reasons: a pointer to `"%" PRId64`, `L"abc"`, and `'a'_k` with its operator.
- `"..."FMT` is refused by pp5, as intended.
- Everything new is in should-fix 5.

## Notes

1. The front end drops the white space after a macro that expands to nothing (`XS([E/**/])`), in C and C++; g++ and clang keep a blank. The length would differ by one, but both builds refuse such a length (`unsupported_expression`, C3). No hole.
2. The front end stops with an internal error (`nested_source_line_modif`, lexical.c 5566) on a line splice directly before a raw string in a macro argument. It is exit 3, so it fails closed. It looks related to the implementer's side finding. I did not chase it.
3. For `openn_iv.c` the driver's check reports line 2, which appears to be the system header's line and not the program's. It is the same in the base (audit P1 noted the like).

## Not reached

- **All libc++ headers in one program:** both builds ran past my 80 s limit on the loaded machine. I confirmed eight headers one by one (`<algorithm>` to `<cassert>`). For the rest I only read the implementer's pp4 log, which ends past the gates.
- **Three groups of C headers** (180 headers) stop on front-end errors in both builds, so they show nothing. A fourth group is refused in both for `lzma.h`, by another rule.
- **Operator events per header, base against pp5:** I stopped this sweep. By the code C5 can only add refusals there, and the implementer reports none.
- `run_tests.py`, the regeneration, `cmp1` and `cmp2` were not rerun.

## Departures from the briefing

- My first header sweep used `list_events`, which goes on to the prover. For a minute or two there were more than two runs at once, all through `memrun`. I stopped it.
- Later no-prover probes also overlapped at times, up to about four at once.
- One early command used `cd` into Q, which lies inside the worktree. Nothing was written outside Q.
- None of my processes is left running.

