# M4.6 session 11 (2026-12-22): details behind the status entry

## Builds
| Build | What | Differential against the tip `c220ed2e` |
|---|---|---|
| c1 | question 679, first form | front end only: not completed (replaced) |
| c2 | + a `-D` value's bytes outside literals | 12,709 regenerated, 25,418 files identical; 4,867 rejection runs: one test's tag (question 684) |
| c2b | that refusal reported last; a null character shown as a blank | rejections: zero differences |
| c2d | + Audit A's B1 to B3: **commit `3a69b4aa`** | rejections: zero differences |
| c3, c3b | question 683, as a list of bad shapes | c3b: stopped at 3,095 of 12,709, no difference so far |
| c3c | question 683, as what is accepted (Audit B's H1 to H4) | 12,709 regenerated, 25,418 files identical; 4,867 rejection runs; zero differences |
| c3d | + (h), `defined` in a macro's argument (Audit C's N1) | rejections: zero differences; the 37 tests holding `defined` regenerate identically |
| c3e | + (i) ASCII macro names, (j) no string in a condition (Audit D): **question 683's commit `2e0ad030`** | rejections: zero differences; no must-verify test has a trigger of (i) or (j) |

## The shapes found, and by whom (each let a wrong program through; "full" = verified in a full run)
- Session 10's Audit A3 (question 679's list): a digit separator in a skipped group (full), a lone carriage return, `/*` after a header name or on `#warning`, a byte from 0x80 glued to a name.
- The orchestrator's probes: `#pragma mark ... /*`, `<a'b> /*`, `#include "a\"b"` (two files), a null character before `#embed`, gcc assertions.
- The generated comparison and its matrices (il-analyst): a non-name character before a number or on a directive's name, raw string prefixes after a literal or without a delimiter, `#elifdef` in C++20, `\u{...}`, gcc's literals
  on include lines, an assertion pasted together; the constructs evaluated differently: the GNU comma, `__LINE__`, `u'a'` and constants above 2^64 - 1 in `#if`, `push_macro`.
- The implementer: `×name` (written as `\u00d7name`) split by clang alone (full), the bytes of a `-D` value (full), `CAT(%, :)`.
- The advisor (reading the lexers): `*/ #else` after a comment that began behind code (full), a sign after `1'e`, a backslash in `<...>`, a raw prefix after a number.
- Audit A: a raw string's end over a splice (full), a raw delimiter only the front end takes (full), `#include EMPTY <x>` (full), names of computed includes, decimal constants from 2^63.
- Audit B: a macro's name formed by `UINT64_C(A_)` (full), a program macro in a system header's condition (full), `#include CAT(..)`, `#include XSTR(..)` (full).
- Audit C: `defined NAME` in a macro's argument (full, C23 and C++20).
- Audit D: the same behind a raw string in the condition (full, C++20) and behind a macro name outside ASCII (full, C23); the front end's `defined(HASé)` is false for a defined macro.

## Deviations
1. Question 679's rule compares readings instead of listing the owner's five shapes; his wording is kept as a floor (the advisor's condition). It accepts two things his words refuse: a digit separator in a skipped group and a comment closed on
   a `#warning` line, where all compilers agree.
2. Shapes outside his list are refused in the same rule (the advisor: fail closed, same function, this item's own evidence).
3. Question 683's refusals are a second item the plan did not have: found by the comparison, asked, built after 15 minutes without an answer, confirmed by the owner afterwards (683 (a), 16:34Z).
4. Question 683 (a) is built per use, not per definition, and question 684 was withdrawn, so that no existing `expect:` line changes. The orchestrator had first told the test-mutator to re-expect three files under the 15-minute rule; the agent
   refused (its definition forbids it), and the permission was withdrawn.
5. `heldgroup_lend_strcpy_into_range_param_wrong.c` (question 681) also got a changed check line (the byte read into a local first): the move alone did not stop the timeouts.
6. No lint of the baseline and no mutation lane: no emitted Viper changed and no new check row exists.
7. The orchestrator ordered c3b's differential before the build was frozen (its directory was there, its README not); withdrawn before anything ran.
8. Five audit reads: A (679, full), B (679's fixes scoped, pass; 683 full, blocking), C (683 scoped, blocking), D (one fix scoped, blocking), E (two rules scoped, pass). Audit E's over-refusal (a `defined` test of a string
   macro after another name in a condition) is fail closed and was open after three rounds on the item: pinned (`source_defined_string_macro_after_name.c`), home M8, committed (decision 4 of the re-plan of 2026-12-04).
9. The full check was started three times. The first run (08:53Z, `2e0ad030`) stopped after 45 s in its lint stage: `scripts/mutate.py --validate` lexes every must-verify test of `tests/scalar` and takes neither raw strings nor names outside
   ASCII. Four of the new tests moved to `tests/annotations` and one was rewritten (`72ca8497`); every lint and self-test stage was then run on its own, and the check started again (09:33Z, `72ca8497`, 10 jobs).
   The orchestrator stopped that run at 10:28Z in its test stage (3,126 PASS lines, no FAIL): ten heavy proofs at once used about 35 GB on this 30 GB machine, swap nearly full, and an out-of-memory kill could have
   taken the two other sessions with it. The third run (10:28Z, 7 jobs, this workstation: the box's load was about 2,200) was a little over half through its test stage at 16:32Z (14,438 PASS lines, no FAIL) when the
   owner asked, and it was stopped: he moved the check to the box, whose load had dropped to 24. The fourth run (16:35Z to 19:01Z, the box, 64 jobs, `72ca8497`) is the one reported: green.
   More than the usual 24 jobs outside the night window: his word (a holiday, the box nearly idle). M4.7's runs overlapped it until about 17:48Z; nothing timed out.
10. The orchestrator's estimate for the third run (six hours) was wrong: by its rate it needed ten to eleven. It did not look at the box again while that run went on. The green check ended at 19:01Z, but the background watcher had died without a message and the orchestrator read the result only at 21:53Z,
   when the owner wrote.

## Expectation corrections (new tests of this session only, question 160)
Listed in `reports/test-mutator-679-report-3.md`, `test-mutator-679b-report-4.md` and `-6.md`. No existing `expect:` line changed.

## Not checked
Any of this on macOS. Upstream EDG for the differences other than the digit separator and the lone carriage return. The generated comparison was not repeated on the builds after c1.
