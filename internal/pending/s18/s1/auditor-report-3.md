# Re-read H-R (Opus), S18 session 1, snapshot 6c3cbb0a65, binary frozen/h1b: BLOCKING
B1 itself is closed. The route Audit H left open (question 2) exists: a bogus entry moves the last include up. It is in h1 too, so h1b did not introduce it.

## Findings
1. **BLOCKING, unsound, C and C++. `include_at`, src/driver/two_readings.cpp:1918; range from `include_end_line`, src/backend/pp_scan.cpp:692.**
   `m_directives` is the union of four readings, and `include_at` returns the FIRST include entry whose range holds the front end's line. The wide-separator reading
   (no compiler's) reads `0'$'` on as a number, so `/* '` is a literal to it and the next line `# /*/` a directive, whose comment runs to the `*/` of the true include line.
   Its range holds that line, it stands first, and `m_last->line` becomes the bogus `#` line. `judge_directives`, `judge_live_text` and the
   macro-line cross-check all stop there; the return-marker check uses the same `include_at`, so it agrees. pair/a.c:
       #include <cerastes.h>
       #define U 0'$' /* '
       # /*/
       #define N 4
       # /* x */ include "hm.h"
       int cap(void) { return 4; }
   hm.h: `#ifndef N / #define N 3 / #endif`, `int cap(void) CERASTES_ENSURES(r, r == N);`. **Pair with real proofs:** pair/a.c `verified`, pair/b.c (proves `use() == 3`) `verified`,
   the gcc-built program returns 1.
   - Mechanism: with the `#define N 4` above the bogus line (p/m4.c) it is refused, and the text says the include is on line 4 (it is on 5). A blank after the `0` (pair/a_ctl_blank.c), no `#` on line 3 (p/m2.c), `include` before the comment (p/m3.c): refused at the `#define`.
   - Also accepted (no-prover hook): a call around an include (p/q5_cmt), in a skipped group (q5_cmt_if0), a high byte or `\u00e9` for the `$` (q5_cmt_hi, q5_cmt_ucn), a hidden `#undef` (q6_undef_E), an include of another header between (q6_two_E), a C++ raw string for the comment (q5_raw.cpp, q5_raw_if0.cpp). An ASCII letter for the `$` is refused by 0074 (q6_plain_num). Live tokens are still refused (N1, q6_decl_E).
   - Direction (not my call): the cut is an exemption too, so it needs the narrowest reading: take the entry with the greatest `line` among those that hold the line, and refuse where the entries that hold it start on different lines. The sentence in edg-backend-3's report, section 2, "a scan that misses it ... refuses, or exit 3; never accepts" is wrong. Needs a must-fail test for each of `#define`, `#undef` and `DROP(`, and a self-test of `include_at` over two readings.
2. **Should fix, text only. src/driver/two_readings.cpp:2271 (`judge_header_ends`, the `m_stream.continued ?` choice).** Where a header leaves a bracket open and its last token is a `}`, the way out is wrong: p/t1.cpp says "a `{` is not closed: write a `;` after it in that header". Choose by what `end_what` names (`unfinished` first).

## The questions
1. B1: closed by the principle, not only its examples. An exempt call must start and end on one logical line by the raw text, on which every reading that lists a directive says if/elif/include; no `#include` can lie inside it.
2. No: finding 1.
3. No use now skips where it refused: I read every one. `include_line_for`'s fallback only picks a report line; the new "goes over lines" path always reports. Finding 1 was accepted before as well.
4. One report a line holds (p/u1.c, three lines). Wrong way out: finding 2 only.

## Attacked, not broken (each as .c and .cpp unless one is named)
- 46 forms p/q1_*: splices with blanks, CR LF, a lone CR, FF, VT, NUL, NBSP, a trigraph, `\\`; a splice in a raw string and in a comment; `#if` in a skipped raw string and in a call's arguments; calls open at the end of `#if`, `#elif`, `#include`; misread literals on seven directive kinds. Many end in a front-end error. Those that reach the prover have a real comment or skipped raw string there.
- p/q2_*, q3_*, q4_*, q6_undef_*: `#define` names behind splices, comments, UCNs; 29 literal forms before `#undef`, `DROP(` and `#define`; joined directives; pragma words; `_Pragma` in a macro; a linemarker. The q3_undef_* set is weak (the front end's error comes first); q6_undef_* replaces it for 11 forms.
- p/q4_join_inc_inc (`#include "hz.h" \` then `#include "hc.h"`) is accepted: the output shows hz.h only, as if the second line were not there.
- raw/a.cpp and a_control.cpp refused at `DROP(` (reproduced). Accepted forms still pass: p/v1 to v4, t6.c. No inhale, assume or axiom in the diff.

## Not done
- Corpus counts, the self-test count (1446), formatting and drafts.py: not re-run. No fix was built, so the direction in 1 is reasoned, not tested.
- The snapshot holds no test files; I did not read the test-mutator's drafts.
