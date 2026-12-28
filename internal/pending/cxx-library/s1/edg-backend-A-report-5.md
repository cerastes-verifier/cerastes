# edg-backend-A, briefing 5 (Audit Q2's F1 to F3): built; TWO WRONG PROGRAMS STILL VERIFY with -I (both older than the rule; not fixed: rule text, your decision)
1. `-I inc` with `inc/stdc-predef.h` (`#define MINE 1`), a program that reads `a[1]` under `#ifdef MINE`: verified; gcc and g++ preinclude <stdc-predef.h> through -I and overflow (clang does not). S=build/cxx-library/s1; files S/edg-backend-A/q2140b/think/predef/. Recommend: refuse such a -I like F3's (add the name beside stdarg.h in private_directory_refusal; /usr/include is on the driver's list, so it stays). Two lines and a self-test row.
2. `-I inc` with `inc/bits/string_fortified.h`, `#include <string.h>`: verified; gcc -O2 (fortify) includes <bits/string_fortified.h> in a branch the front end does not take, and overflows. think/opt/. No reading can show it. Recommend: state it under "Not closed" (a user file under an internal name of the C library).
Also, narrower: `-I /usr/include/c++/15/backward -I inc` with inc/backward_warning.h verifies under the default libc++ (g++ drops that -I; think/gpp/). Refused with --stdlib=libstdc++-15, so record 0083 item 7 covers it. gcc's include-fixed (absent here) would be alike: no stdarg.h.

**Built, as the record says** (two_readings.{h,cpp}, verify_main.cpp, selftest.cpp, diagnostics.def; not committed; W/build not rebuilt):
- F1: the third reading is erased, compared with the erased reading. F2: a file it opens and the run did not (name, canonical path, bytes) is refused: `a compiler reads "X", whose text cerastes has not checked`. F3: a -I that holds stdarg.h and is not on the driver's list is refused on the command line.
- One wording change of mine: the diagnostic's tail is now "so the program that is built MAY not be the program that cerastes read" (tokens can be equal under F2). test_run_tests.py matches only up to "given with -I first".
- Self-test 1588 passed (both builds; +22). One row of this item's own, uncommitted, changed by the rule: two different files of equal tokens now refused. vir-selftest 5938/1895; format conforms; no warning from our sources.

**Proof** (all under S/edg-backend-A/q2140b/):
- Audit programs, driver with prover + gcc/clang ASan (audit-m.txt pin, audit-p.txt part P): er, er2, er3, cfg, cfg2, pie, gccdir refused; late refused by config_macro_read. Verified with an overflow only: once (pragma once), gch, dbg under libc++ (all stated), and on the pin build F4's two (out-of-bounds with P). gates.py: 78 of 78 refused with -I.
- fuzz.py, P build: 5000 plain 0 differ (1186 accepted); 5000 include_next 4 differ from clang (3 opened: question 2142's class), 0 from gcc.
- Random macro comparison, 2000 each: pin 697 accepted, 8 differ, all the shim by its path (F4); P 1253 accepted, 0 differ (was 1438: the new refusals sampled are a copy of string.h with an added comment, and a copy of libstdc++'s <cmath> in -I that reaches <math.h> the run never opened: F2 as written).
- Documented -I orders (matrix-{m,p}.txt), C and C++ under default, libc++, libstdc++, -15, -16: own checkout `-I <vlibc>/include/vlibc` alone and with include + cerastes/include accepted; second checkout of cerastes/include accepted; second vlibc with other bytes refused; with P's build P's second copy accepted.
- Ordinary project, three own headers in -I (proj/), C and C++, both builds: verified, no new message.

**Finding for the pin:** with today's vlibc pin, `-I <vlibc>/include` ALONE (ordinary-compilers.adoc's way for <vlibc/stdlib.h>) is REFUSED (`cerastes reads "/usr/include/stdlib.h" where a compiler reads ".../stddef.h"`; report 4's build too; c1 verified): in the third reading that header's #include_next lands on the shim, the same file, and the guard ends the chain. With part P's vlibc it is accepted. So the pin move is owed with this rule, or this is a regression a user meets.
**Older, seen on the way (fail-closed):** any user header under a non-ASCII directory ends in exit 3 `internal error in the check of the includes` (c1 too, without -I; the front end writes "é" in a line marker as `303251`).
**For test-mutator / pages:** the new message form above; a wrapper header in -I (`#include_next` plus an unused macro or `#warning`) is now refused, a byte-equal copy is not; verifying.adoc's "if only the second one opens a file of yours" also holds for a system file.
Frozen: S/frozen/q2140b/ (pin 3d992b4) and S/frozen/q2140b-p/ (part P, vlibc copy inside), README sums last. Not run: check.sh, run_tests.py, check_vlibc_headers.sh, macOS, libstdc++ 14. Counsel: 0. No process of mine is left (the running x2140/mut drivers are test-mutator's).

## Addendum (coordinator's decisions)
- A -I that holds stdc-predef.h and is not on the driver's list is refused, with its own reason; self-test rows for each name and for /usr/include. Self-test 1590 (both builds), vir-selftest 5938/1895, format conforms.
- predef/ refused on both builds; -I /usr/include accepted; documented orders (49/70 pin, 78/98 P) same verdicts as before; ordinary project verified, no new message.
- Re-frozen S/frozen/q2140b/ and q2140b-p/ (READMEs last). P's vlibc: include/ and src/ of p-v1, vlibc-cstdlib and the frozen copy are equal by sha256.
- bits/string_fortified.h: nothing built (the coordinator states it in the record).

## Addendum 2 (Audit Q3's N1 and N2)
- N1: a -I whose name, as written or canonical, holds a byte outside 0x20..0x7e is refused; line_marker now reads `\n` as a newline (`\"` and `\\` were right). The auditor's 13 N1 cases refused by both frozen drivers.
- Cost: a project in a directory with a non-ASCII name, verified with a relative -I, verified before (tried on the earlier q2140b) and is now refused (the canonical name).
- N2: platform, named and driver directories are compared by st_dev and st_ino. Under bwrap (his layout) -I bnd and -I loc are refused by both drivers; q2140 accepts both. The self-test rows for N2 cannot tell this from the canonical path without mounts; only the bwrap run does.
- Self-test 1604 (both), vir-selftest 5938/1895, format conforms; ordinary project verified, no new message; documented orders 49/70 and 78/98, verdicts unchanged. Re-frozen q2140b, q2140b-p (same P vlibc copy).

## Addendum 3 (N1 narrowed)
- Refused only for a spelling handed to the front end: the -I as written, and the canonical name where the driver writes it (`link/..`). There the user's spelling is NOT kept: the front end takes `..` out textually to find repeats (and include history compares names the same way), so it is refused with that reason.
- The ordinary project under a directory named é, from inside it with -I include, C and C++: verified on c1, q2140b, q2140b-p (every --stdlib=). The 13 N1 programs refused by both. Self-test 1613, vir-selftest 5938/1895, format conforms. Re-frozen.

## Addendum 4 (the last two freezes)
- encode.cpp restored to HEAD (the diff stays in internal/pending/cxx-library/s1/draft-2145/encode.diff, equal to what was taken out). 541 added to --diag_suppress (question 2147). --cerastes_print_edg_command carries it (same builder); scripts/cerastes-fe.sh (walk mode) has no suppression list at all. check_vlibc_headers.sh line 81's own --diag_suppress=541 for an older pin is now double (harmless; lines 79 to 81 can go).
- S/frozen/p-v3/ (self-test 1522) and S/frozen/final/ (1613), vir-selftest 5938/1895 on each, exit_redeclared_after.c verified silently in c23 and c++20 (libc++, libstdc++). final: ordinary project (also under é) verified with no message; documented orders 78/98, the own and the second checkout all accepted, only the older P text refused.
- Commit 2's one hunk: S/edg-backend-A/c2-verify_main.diff (git apply --check passes on HEAD).
