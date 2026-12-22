# il-analyst-679b report 1 (M4.6 session 11): ONE HOLE in c1, in rule (6); the rest of the oracle run is clean

D = build/m4.6/s11/il-analyst-679b. EDG = compile mode (stock cpfe). "THROUGH" = frozen/c1 + no-Silicon hook answers
"Silicon did not finish within 0 seconds" (or "nothing to verify"). [R] = produced this session, [I] = inferred.

## HOLE: a `%` followed by something that expands to nothing, pasted with `:` on an `#if` line [R]
D/hole/h1.c (and h1.cpp):

    #define E
    #define J(a) a##:
    #define H(x) J(x)
    #if H(% E) cpu(x86_64)
    #define SEEN 1
    #else
    #define SEEN 0
    #endif
    int f(void) [[cerastes::ensures(r, r == 0)]] { return SEEN; }

- c1 verify --std=c23 and c++20: THROUGH.
- EDG: the condition is false. `--il_display`: the return expression is `enk_constant`, constant 0 (D/hole/h1.il 9444-9448).
- gcc-16 -std=c23 / g++-16 -std=c++20: `movl $1, %eax` (returns 1). -Wall -Wextra: only "assertions are a deprecated
  extension" and the ignored attribute. clang rejects the line.
- h2.c: `#define C(e) H(% e)` + `#if C()` (empty argument, no `E`). h3.c: `H(% __VA_OPT__(x))` in `#define C(...)`.
  Both THROUGH, gcc 1, c and c++.

Why [R, pp_scan.cpp kPercentCause branch]: the `%` is refused only when followed by `,` `)` `##` `%:%:` or last on a
define/if/elif line. Here an identifier follows it, which vanishes during argument expansion, so `%` is the last token
of the argument and `%` ## `:` forms `%:`, a gcc assertion test. EDG has `#assert` support (macro.c) with no predefined
predicate, so it evaluates the test false without a word.

Fixes, for your choice [I, none built or tested]:
1. (recommended if an EDG commit is acceptable now) EDG fork: an assertion predicate test in `#if`/`#elif` is an error in
   the cerastes configuration. Acts on the expanded tokens, so it covers every way of forming the `#` (direct, paste, -D),
   and no over-refusal beyond assertion users. Rule (6)'s `%` and `#` clauses could then go or stay.
2. Scan only: refuse a `%` followed by an identifier (or `__VA_OPT__`) too, on `#if`/`#elif` lines and in the
   replacement lists of macros such a line can reach (all origins, -D included). Cost: `#if N % ALIGN` and
   `((i) % SIZE)` in a macro used by an `#if` are refused. Restricted to lines and lists that an `#if` reaches, ordinary
   code (`x % n`) is not touched. Without the reachability restriction it would refuse `((i) % SIZE)` everywhere.
3. Scan only: refuse an `#if`/`#elif` line that reaches a macro whose list holds `##`/`%:%:`. Cost: conditions that use
   pasting macros (`UINT64_C(..)` in an `#if`) are refused.
Pin: h1.c's shape as a must-fail, `#if N % 4 == 0` as the must-verify.

## Oracle counts against c1 [R]
| set | files | divergent | divergent and THROUGH |
|---|---|---|---|
| earlier analyst's files (probe, dm, fuzz, gen2, dd, up, orch, a3) | 4,596 | 676 by markers, 260 more by -E tokens only | only known findings below |
| Audit A4's probes (without sys/: c1 took over 60 s on sys/allcpp.cpp) and every file naming cerastes, redone with -I include | 190 | 45 | 6, all known |
| my matrices: multibyte/control bytes (u/), glued before `R"(` (r/), glued before a quote or `<a//b>` (s/) | 308 + 315 + 2,266 | 0 + 22 + 124 | 0 |
| new generator gen3.py, seeds 11 (12,706) and 12 (11,308): accepted by EDG and a native c 3,617, c++ 3,176 | 24,014 | c 143, c++ 140 | 0 |
| hand probes `'$`/`'é` after a number, `#` after a splice | 64 | 2 | 0 |

The hole was found by reading the `%` branch, not by the generator.
- Divergent files that c1 refuses for ANOTHER reason only (front-end errors hide the scan): 59 gen3 files and the prior
  ones were rerun with the erroring lines blanked: each is then refused as `ambiguous_source_text` (or unterminated
  literal / state change) or no longer diverges. No hole among them (unmask.out, unmask2.out).
- The only other divergent-and-THROUGH files are report 3/4 findings that rule (1)-(6) does not name, all still open in c1:
  A `, ## __VA_ARGS__` (va.c, va2.cpp; ordinary code), B `__LINE__` (ln.c), C `#if u'a' - 98 > 0` (dm/cc15.c),
  D `#if 18446744073709551616` (dm/big1.c, hook.c), E `push_macro(P)` (dm/pm6.c), F `#pragma once` mtime (dm/oncev.c).
  Say in the record's "not covered" text whether they are meant to stay.
- No divergence from `'$`, `'é`, a splice before `#`, or invalid/odd bytes in comments and literals (EDG, gcc and clang
  split lines alike in all of them).

## Over-refusals (gen3: the three accept and agree, c1 says ambiguous_source_text): 2,219 files of 6,793 accepted
By clause (a file may count in two): (5) 785, (2) floor comment 706, (6) `#` token 282, (4d) 165, (4a) character 148,
(2) floor backslash 147, (6) `%` 144, (4a) UCN 111, (1) line end 55, (4b) after literal 24, (4b) after number 5.
These are shares of a generator built from those shapes, not of real code. Commonest ordinary-looking shape I can name:
`#include <x.h> /* comment that runs on to the next line */` (the floor, known). (5) needs code, then a multi-line
comment, then `#` on the closing line: not ordinary. Samples: D/gen3/over/.

## Not done
Phase 3 (model.py updated to the new record and compared file by file): not done. No Silicon run (the hook and EDG's IL
and generated C are the evidence). No repository file edited; no process of mine is left.
