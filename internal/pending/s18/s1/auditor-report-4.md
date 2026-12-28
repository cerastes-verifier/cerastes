# Re-read H-R2 (Opus), S18 session 1, snapshot 0adbb48c85, binary frozen/h1c: PASS
The finding of Re-read H-R is closed. I found no accepted program that is wrong. No blocking and no should-fix finding; three notes.

## Notes
1. **Note.** Pragmas, `#include_next` and `#embed` above the cut still rest on the reader alone (record item 25 says so). The evidence is now wider than "two audits found no such text": see "Attacked", the fuzz.
2. **Note.** Two of the new nets have only a self-test: the end-line check (src/driver/two_readings.cpp:1890) and the name and kind cross-check (:1897, exit 3). No real program I built reaches either, so no end-to-end test can pin them today.
3. **Note, older rule, not this diff.** English with an apostrophe in a skipped group above an include (`#if 0` / `it's` / `#endif`, also `#error can't`) is refused as an unterminated literal. `base` and h1b do the same.

## The questions
1. **Closed.** pair/a.c and every q5_*, q6_* and m* form that report 3 lists as accepted are refused by h1c (re-run); pair/b.c is accepted. q6_undef_raw.c stays accepted: in C, `R"("` is a plain string, and gcc and clang in c23 read that shape alike (a GNU C mode does not; the page verifying.adoc:1482 excludes it).
2. **No use is left that I could turn into an acceptance.** I read each one in the code. After `one_reading` a wrong entry must be wrong in all four readings. No other code read the `directives` that `pp_identifiers` no longer fills.
3. **The last include** is right in every form tried: an empty header, one without a last newline, one whose content is all skipped, a wrapper of headers already read, a second include that opens nothing or opens again, `#if`/`#else` around it, a computed one, includes joined by a comment or a backslash.
4. **No ordinary program newly refused or sent to exit 3** among 200 files of ordinary or odd forms, C and C++: 155 accepted by h1b and by h1c, 45 by neither (older rules, or my forms are wrong). They hold digit separators, apostrophes, character constants, CR LF, no last newline, BOM, `$` names, spliced names, includes over lines. Of 20,000 fuzzed programs h1c refuses 13 that h1b accepts, all with the "two readings" text (zi/q11_*): two were wrong, the other 11 were harmless and hold the odd number and quote.
5. **The new texts are right.** In 19 of 19 fuzzed refusals the number and its quote stand on a line above the reported one. One report a line. p/t1.cpp now says "finish it in that header".

## Attacked, not broken
- 120 shapes that could hide a `#pragma pop_macro("N")` from the reader (k/, C and C++): control characters, splices with blanks, trigraphs, UCNs, raw strings, skipped groups, literals. Every accepted one reads `N` alike in the front end, gcc -std=c23 / g++ -std=c++20 and clang.
- Fuzz, about 57,000 generated programs on h1c, compared with the front end's output and, where accepted, gcc and clang: hidden pragma, `#undef` and `#define`, false include entries, a header's `#ifdef` of a name the primary defines. About 2,500 accepted with the header open, all alike; no exit 3.
- Calibration: the include fuzz finds h1b's bug by itself (3 programs in 24,000: zi/z7_547.c, q11_755.c, q11_8557.cpp) and none in h1c.
- `__COUNTER__` in an `#if` above the include: refused by an older rule. `#include_next`, `#import`, `#assert`, `#sccs`, a linemarker, UTF-16: refused.
- The nine literal and false-include tests in the worktree's tests/annotations: each gives the expected outcome and line on h1c, with the no-prover hook.
- Self-test of h1c: `--selftest` 1460 checks passed; cerastes-vir-selftest 0 problems. No inhale, assume or axiom in the diff.

## Weak or not done
- The fuzz for a macro call around the include (`DROP(`) is weak: h1b passes it too. That form rests on q5_* and the self-test.
- No proof was run: there was no pair to show. Not re-run: the corpus, run_tests.py, check.sh, formatting. I did not read the documentation pages.
- The fuzz covers directive lines, not the scan of a header's identifiers beyond the `#ifdef` form.
Scripts: fuzz*.py, gen*.py, run*.sh in this directory; most generated programs are deleted (fixed seeds).
