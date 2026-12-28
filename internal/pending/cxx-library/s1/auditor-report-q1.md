# Audit Q1 (Opus): question 2129 (saved by the orchestrator from the hand-back)

**VERDICT: NOT APPROVED. Wrong programs still verify with `-I`; F1 and F2 are blocking.** 2138's exemption (i) to (iii) held in every order I tried, except beside a "same bytes" file (F3) or a shim included by its path (F4).
"Verified" below = frozen driver, with prover. "Refuted" = that compiler's ASan binary reads out of bounds. Every program has `int a[1]`, and returns `a[1]` under a macro that only the unread file defines.
S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1, A = S/audit-q, Q = S/audit-q-wt. Run in the named directory: `S/tools/memrun S/frozen/q2129/cerastes verify <-I ...> <file>`.

**Findings**
1. **BLOCKING, unsound (attack 4): an include that the front end skips leaves no record.** Q/src/backend/system_read.cpp:195 walks records only. EDG finds a file again by inode and skips it by its guard (`find_include_history`, lexical.c).
   - A/a4/curs.c, `-I inc`: `<curses.h>` then `<ncurses.h>`; /usr/include/ncurses.h is a link to curses.h, and inc/ncurses.h is the user's. Verified; refuted by gcc and clang. `<ncurses.h>` alone is refused.
   - No link is needed: A/al/b.c (`</usr/include/x86_64-linux-gnu/../regex.h>`, then `<regex.h>`), verified and refuted. A/a4/dots.c (`<linux/../regex.h>`) passes the gate (no prover run) and is refuted.
   - Fix: take the names from the front end's `--trace_includes`, which lists skipped includes too (seen for curs.c). The canonical name alone does not give the alias.
2. **BLOCKING, unsound (attack 3): "same bytes" and "same physical file" are not harmless when the header has a quoted include.** Q/src/backend/verify_config.cpp:389 and :399; record 0011 lines 745-747 are wrong.
   - I/drm/radeon_drm.h is a copy of the system's, and its `#include "drm.h"` finds /usr/include/drm/drm.h here. I/drm/drm.h does not exist, so the compiler goes on to I/drm.h. Only `drm/drm.h` is looked up in I.
   - Verified, refuted by both: A/b/drm (copy), A/b/lnk (symbolic link), A/b/inp (linux/input.h).
   - Fix for F2 and F3: harmless only if the text has no quoted include and no `#include_next`. Keep cerastes.h by name (it has `#include "cerastes_run.h"` in a skipped branch), and vlibc's headers under (i) to (iii).
3. **Should fix, unsound, contrived: the same rule with `#include_next` of another name.** I1 = a copy of libstdc++ 16's `<cstdlib>`, I2 = the shim. The compiler goes I1/cstdlib, then the shim; the front end passes the shim by.
   - `#ifdef offsetof` and `#ifdef VLIBC_STDLIB_H` verified, refuted by g++ and clang++ (A/cx, `--stdlib=libstdc++`). With part P's vlibc, g++ still defines VLIBC_STDLIB_H; offsetof is gone.
4. **Should fix, unsound, older: the shim included by the absolute path of the driver's own checkout.** Its `#include_next` lands on the shim again, the guard skips it, and the platform's header is not read.
   - A/abs/p.c (`-I inc`, inc/uabs.h) and A/vb/abs.c (no `-I`): `#ifdef EXIT_SUCCESS` verified, refuted by both. A vendored copy beside the program is refused (`annotation_reserved_library`).
   - Part P closes it: with P's copy as the shim, the front end defines EXIT_SUCCESS. Needs a test with P.
5. **Should fix, unsound: `-I` that names a clang header map.** A/hmap, `-I m.hmap` maps regex.h to the user's file: verified, refuted by clang; gcc ignores it. verify_config.cpp:373 takes ENOTDIR as harmless, and selftest.cpp:385 pins that. Fix: refuse a `-I` that exists and is no directory (verify_main.cpp:329).
6. **Should fix, unsound with gcc: a precompiled header.** A/gch: inc/regex.h.gch without inc/regex.h: verified, refuted by gcc. Fix: look for I/N.gch too.
7. **Should fix: the message gives unsound advice** (Q/src/backend/diagnostics.def:171; record 0011 line 764): "or verify without that directory". A/a4/only.c without `-I` is verified, and the binary built with `-I inc` overflows. Say "verify **and build** without it".
8. **State in the record and on the page (unsound, the row's own subject):** the rule sees only the library that cerastes reads. A/dbg: `<vector>`, inc/debug/debug.h (an ordinary name): verified by default (libc++), refuted by g++; `--stdlib=libstdc++` refuses it.
9. **Note, unsound, contrived: EDG's suffix list is `::stdh:`.** `<foo>` with i1/foo.stdh and i2/foo reads the first (A/sfx/p: verified, refuted by both). Fix: `--incl_suffixes` without `stdh`.
10. **Note:** `-I =dir` is accepted as a directory named `=dir`. gcc documents `=` as the sysroot; this machine's gcc and clang do not replace it. Not determined for a gcc built with a sysroot. Refusing it is cheap.
11. **Note (invariants 2 and 8):** this tree has no harness test and no page for `user_header_passed_by`, only self-test rows (known, test-mutator's). F1 and F2 each need a must-fail test. No inhale, assume or axiom was added.

**Attacks that found nothing**
- **1, the exemption.** 5,000 random cases (17 kinds of `-I` directory, 1 to 4 a case, C23, libc++, libstdc++ 16). I compared 13 macros (platform guards, EXIT_*, VLIBC_*) in the front end's `-E` against gcc's and clang's. 1,503 were accepted, 14 differed: 8 are F4, 6 are F3. Not counted: accepted cases that a compiler rejects, and VLIBC_*/CERASTES_H defined only here (2127). The harness does show both known wrong shapes.
  With the prover: the documented order verified; two shims, and include/ first, refused. Scripts and output: A/rnd/rnd.py, rnd2.py, out-1.txt, out-2.txt.
- **2, names.** Over 37 C headers and 128 (libstdc++ 16) or 96 (libc++) C++ headers, the only name a compiler reads and the front end does not is gcc's syslimits.h, included by quotes from beside it (A/nset/out.txt). An absolute name first, or a user's link to a system header, is refused.
- **4, the rest.** `__has_include` with a differing file is refused. `#ifndef __CERASTES__` around an include verifies: documented as different on purpose.
- **5, the older check.** By reading only: any report of it already refuses the unit, and otherwise the new one runs in full. No miss found.

**6, refused without need.** Ordinary, and there is often no way round:
- The project's own menu.h, form.h, panel.h, error.h, search.h, term.h or values.h (all in /usr/include here) in a `-I` directory: rename it.
- A vendored library that is also installed in another version (zlib.h is installed here): the user can only remove the system's copy or build without his own. The page must say so.

**Reproduced:** self-test 1573 passed; the frozen sums (cerastes, cerastes-fe, src.diff); src.diff equals the audited tree. W/build/cerastes also verifies the F1, F2 and F5 programs, so they are older than this change, not caused by it.
**Not run:** macOS, frameworks, a driver with part P compiled in, libstdc++ 15 in my comparisons.
I edited nothing, spawned no agent, and none of my processes is left. My scratch is A.

