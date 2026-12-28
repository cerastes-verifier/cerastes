# Audit W2a (Opus): record 0083 item 10, the names that only cerastes sees; snapshot w2 (dd1c0e93b8)

**Verdict: NOT APPROVED. Five blocking findings.** Each has a program that the frozen w2 verifies with the prover (exit 0) while g++-16, g++ (15) and
clang++-21 all return something else. All five are older than this session: w1 accepts every one of them, the base all but `a3k` and `s8`, which its libc++ stops (both compared at the front end only). They are still
blocking, because item 10 says it closes this class. Only finding 2 and the second half of finding 1 need a reserved name of the platform's; `a1b` needs nothing unusual at all.

P = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s2/audit-w2-scratch/a/p. Tools beside it: `v.sh` (PROVE=1 runs the
prover, CB=w1|base another binary), `n.sh` (the builds), `cmp.py` (w1 against w2). Lines are of the snapshot's files.

## Blocking
1. **A `<vlibc/...>` line counts as "the build reads F" where the build reads nothing from it.** `files_of_include`, src/backend/late_checks.cpp:570-603, and
   `own_guards`, :607-625: they ask whether the guard in this unit is the header's, not whether this line brought it.
   - `P/a1b.cpp`: `#include <string>`, `#include <vlibc/cstdlib>`, `#ifdef VLIBC_CSTDLIB`. Verified: 1. Builds: 2. In a build `_GLIBCXX_CSTDLIB` is already defined, so the
     forwarder takes its first arm and never defines its guard; for cerastes `<string>` had already reached the forwarder. `P/s/s6.cpp` puts an index past the end
     of an array in the other arm: verified, and UBSan reports "index 1 out of bounds". Also `P/a1.cpp` (`<cstdlib>`), `P/s/s1.cpp`, `P/s/s4.cpp` (the line in quotes).
   - `<vlibc/stdlib.h>`, C++ with a reserved name: `P/a2.cpp` (`#define _GLIBCXX_STDLIB_H` around it, then a bare `<stdlib.h>`), `P/s/s8.cpp` (bare `<stdlib.h>`,
     `#undef _STDLIB_H`, then the line): `CERASTES_H` verified 1, builds 2. `P/s/s5.cpp` (own `vlibc_abs(long)`): verified 1, builds 7. `P/s/s7.cpp` (own `namespace cerastes`): 1, builds 2.
   - Possible fix: `<vlibc/cstdlib>` counts only where the definition of `VLIBC_CSTDLIB` stands in the record that this very line opened. For the other two: no
     `<vlibc/...>` line counts in a unit where a program file writes `_STDLIB_H`, `_GLIBCXX_STDLIB_H`, `_GLIBCXX_CSTDLIB`, `_GLIBCXX_HOSTED`, `_STRING_H` or libc++'s like. The filed text has the same gap.
2. **A name counts as the platform's though the platform declares it only later.** `NameCollector::place`/`names`, late_checks.cpp:442-456, and the record's words "in this unit".
   `P/a3k.cpp`: `#define _STDLIB_H` and `_GLIBCXX_STDLIB_H`, `<stdlib.h>`, both undefined, `decltype(labs(1L))` over a `M::labs(int)`, and at the end `<string>`. Verified 1, builds 2. Without the last
   include the rule refuses it (`P/a3l.cpp`). `P/a3e.cpp` is the same with `<stdlib.h>`. So 2130/2152's closing holds only without a later platform read. The switch of finding 1 (a program that writes a platform guard) closes it too: no platform exemption there.
3. **`cerastes` is hidden by a `[[` that is only a macro argument.** src/backend/pp_scan.cpp:1735-1755 and annotation_checks.cpp:3362.
   `P/a7.cpp`: `#define SECOND(a, b) b`, `SECOND([[, namespace cerastes { int string(const void*); })`, and a using-directive the same way. Verified 1, builds 2. `P/a7c.cpp` closes the `]]` as a third argument: the same. So asking for
   the closing `]]` is not enough. Possible fix: keep the text test and add the IL's (a namespace definition, alias, using-directive or using-declaration of `cerastes` whose position is in a program file), as the prototype had.
4. **A formed name is excused by the place of the wrong pieces.** annotation_checks.cpp:3198-3202, :3394, :3470. Two causes:
   - "Earliest" is the order of the scan, the whole primary file first, not the order of translation. `P/f/f1.cpp` with `early.h`: the header pastes `vlibc_` and `abs` before `<vlibc/stdlib.h>`; the primary file has two parameters of these names after it. Verified 1, builds 7. Without
     the two parameters it is refused (`P/f/f2.cpp`). `P/f/f8.cpp`: the same for `namespace CAT(cera, stes)`; verified 1, builds 2.
   - `pp_spell` is asked for the fewest pieces, not the earliest. `P/f/f7n.cpp`, one file: three pieces before the include, a two-piece spelling after it. Verified 1, builds 7; refused without the later pieces (`P/f/f7c.cpp`).
   - Fix: for `every_read`, order the places by translation and take the earliest over all spellings (`fewest_first` false); or never excuse a formed name.
5. **In C++ the global types of `<cerastes.h>` are no names of the rule**: `cerastes_seq_tag_` and `cerastes_seq_any_`. late_checks.cpp:521-533. `P/ty/t4.cpp`: `typedef struct cerastes_seq_tag_* P;` inside a namespace that then defines its own structure of that
   name. Verified 1, builds 2. In C both are refused (`P/ty/c1.c`). Seen with gdb on `P/nm/one.cpp`: `NameCollector::place` is never called with either name, though `--il_display` of `<cerastes.h>` shows both at file scope (`needed: FALSE`). Why the
   collector does not get them is not determined (my guess: the verify run drops types nothing needs); a trace of `collect_entry` would settle it. An enumerator or a variable added to F later could be missed the same way.

## Should fix
6. No test sees findings 1 to 5. `header_name_vlibc_cstdlib_own_guard.cpp` passes only because no `<cstdlib>` stands above. Each needs a must-fail test (invariant 2). For finding 5 a sweep: every identifier that F declares, one `#ifdef` a line, in C and
   in C++, against the refused lines (`P/nm/all.c`, `all.cpp`; it found the two types at once).
7. In C the name `cerastes` is refused too (`P/oc/o10.c`, a member `int cerastes;`; w1 accepts it, the builds run it), with a text about a namespace that C does not have. late_checks.cpp:770-773 should ask for C++. The record gives a reason for C++ only.
8. doc/modules/ROOT/pages/verifying.adoc, "Names that only cerastes sees": "Include `<cerastes.h>` at the top of the file and none of this concerns you" is false for vlibc's names (`vlibc_abs` needs `<vlibc/stdlib.h>`); `VLIBC_CSTDLIB` is not mentioned.

## Notes
9. `#undef VLIBC_STDLIB_H` after `<vlibc/stdlib.h>`, then `<stdlib.h>`: exit 3, an internal inconsistency (`P/u/u2.c`, `u2.cpp`). Fail closed, but a program causes it.
10. `#include <cerastes.h>` inside a macro's arguments counts, and cerastes accepts the program; g++ and clang do not compile it (`P/lx/arg1.cpp`, `arg2.cpp`). No wrong binary.
11. A program with its own `PRE(...)` wrapper and `PRE(cerastes::owns(*p))` behind a bare `<stdlib.h>` is refused now (`P/oc/o7.cpp`). It worked only through the leak; the record's "refused though right" covers it.

## By the points
1. Names: the sweep over 251 identifiers of F in both languages. In C no declared or defined name of F is missed; in C++ finding 5's two. 2. The place: no hole in 49 lexical shapes (raw strings, comments, splices, digraphs, trigraphs, carriage return, null, computed and
   `#import` forms), 18 shapes of reopened files, self-inclusion and `__CERASTES__` groups, 15 of nested, empty and spliced includes; the listing never said live for a line that a compiler skips, but for `#ifdef __CERASTES__`, which the record states. `#line` is refused. `-I` with an
   own `cerastes.h` is refused; a `-D` whose body holds a name, `-DH=<cerastes.h>` with `#include H` and `-UCERASTES_H` are refused. The hole is what the line brings (finding 1). 3. Reads: splices, universal names, `defined` in a macro, `__CONCAT`, `__VA_OPT__`, ten spellings of `push_macro` and `_Pragma`: refused; finding 4 remains. 4. The namespace: finding 3.
5. Ordinary code: 15 small projects (guarded headers, `#pragma once`, the `__CERASTES__`/`#else` pattern, a bare header above): accepted as in w1, but for `o7`, `o10` and `o12`, which no compiler builds. `#if __has_include(<cerastes.h>)` is refused by an older rule.
6. The refactoring: 84 `config_read_*` tests, w1 against w2: 7 differ, all by this session's changes (`_GLIBCXX_ASSERTIONS`, the wide functions, group H's text). Every sixth of 4325 tests that include these headers (721): 10 differ, one new test of finding W1-1, nine because w1 looks for the fixture directory in its
   own checkout. No unexpected flip in that sample.

**Reproduced from the implementer's report:** `--selftest` 1683 passed; the hook `include_evidence` over the 47 `header_name` tests, no mismatch, each refused or accepted as its header says (43 compared by script, 4 by hand). No inhale, assume or axiom added; src/vir and src/viper unchanged.
**Not determined:** the other five sixths of the tests; the full run_tests.py; macOS; `--stdlib=libc++` for findings 1 to 5 (one variant, `P/s/s3.cpp`, agrees with the build); his timings; the cause in finding 5.
