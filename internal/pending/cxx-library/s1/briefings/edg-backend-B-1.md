# edg-backend-B, briefing 1: part P, vlibc's exact forwarder <cstdlib>

Read: S/briefings/common.md; record /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0083-the-cxx-library-that-the-build-links.md item 4 (it wins over the plan); record
0046 items 1 to 4; planning/README.md, "The global namespace" and "What was tried and dropped"; planning/reports/cold-read-2.md;
questions 2121 and 2123 in internal/questions.md; /home/matt/Documents/cerastes/vlibc/CLAUDE.md (vlibc's own rules, first of all).
**Why so careful:** two earlier designs of this item were unsound. The property to keep: after every way of including the header,
cerastes sees the global names and header guards that g++ and clang see with only -I <vlibc>/include, plus the contracts. Not one more.

**vlibc.** Never work in the clone's own checkout (/home/matt/Documents/cerastes/vlibc): other sessions' checks read it, and it holds files of the owner's. Make a
worktree: `git -C /home/matt/Documents/cerastes/vlibc worktree add -b cstdlib-forwarder /home/matt/Documents/cerastes/vlibc-cstdlib 3d992b4`. There: include/vlibc/cstdlib **with exactly the directive lines of
item 4 (a)** (the planning's tried file is unsound where the program defines VLIBC_CSTDLIB or the pass-through macro: S/advisor-report-1.md, Q1);
in stdlib.h and string.h the #include_next before the guard; the sentences of CLAUDE.md on the shim directory and on every header's shape; vlibc's own tests for
both (its test layout, its CI script; C and C++, g++ 16 and clang 21, over libstdc++ and libc++ where installed). No other change.
**And question 2126 (item 4 (c); unsound, older):** both headers take from <stddef.h> only what they need: `#define __need_size_t` (and in
stdlib.h `#define __need_NULL`) directly before their `#include <stddef.h>`, as glibc's own <stdlib.h> does, so that `offsetof` and C23's
`unreachable` no longer stand behind a bare <stdlib.h> or <string.h>. scripts/vlibc_contracts.py admits exactly these lines at exactly this
place. A program that includes <stddef.h> itself, before or after, must still get all of it (test both orders, C and C++, every compiler and
library). Evidence and programs: S/orch/offsetof/, S/edg-backend-A/offsetof/.
You make no commit: hand the diff to the orchestrator. A need for more in vlibc than this is a stop.
Try-out in cerastes with CERASTES_VLIBC_SRC=/home/matt/Documents/cerastes/vlibc-cstdlib (record 0046 item 1) in a build directory under your scratch, not W/build.

**Here you own:** scripts/vlibc_contracts.py, scripts/check_vlibc_headers.sh, scripts/test_vlibc_contracts.py if a row there names the
shim directory's content (an existing row's expected value is a stop). They admit exactly the one name `cstdlib` beside *.h, C++ only,
by the forwarder's exact text, and the lines of (c) by theirs: any other line in it (a declaration, a contract, another macro, another include) fails the script.
check_vlibc_headers.sh compiles it like the headers, over every row of the table (--cerastes_print_edg_command with --stdlib=, part T).
Pages and records are the orchestrator's; list the sentences that become false (installation.adoc near 301, record 0046).

**Attack your own change before you hand it over,** in g++, clang and cerastes, both libraries: VLIBC_CSTDLIB, VLIBC_STDLIB_H and
_GLIBCXX_INCLUDE_NEXT_C_HEADERS defined by the program before the include; <cstdlib> inside extern "C++" and inside a header that
libstdc++ itself includes; the headers included twice, in every order of two; <cstdlib> read as C++ from a .c file; a user's -I
directory with a stdlib.h or a cstdlib of its own.
**Your share:** 6 front-end workers, 2 runs with the prover.
