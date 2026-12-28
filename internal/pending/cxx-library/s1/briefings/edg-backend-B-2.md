# edg-backend-B, briefing 2 (a fresh instance): the forwarder's final text (question 2139)

Read: S/briefings/common.md; S/briefings/edg-backend-B-1.md (the same files are yours, the same rules hold); S/edg-backend-B-report-1.md and
S/edg-backend-B/state.md (your predecessor's: everything but the forwarder's text is built and tested); record 0083 item 4 in
/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/ (the text to build, exactly); S/counsel-report-1.md, B (why, and its probe S/counsel/probe.py).
**What changes:** `cstdlib` in the vlibc worktree /home/matt/Documents/cerastes/vlibc-cstdlib gets item 4 (a)'s lines; its comment says the reason in a few sentences;
vlibc's own checks and CLAUDE.md follow; here FORWARDER_DIRECTIVES in scripts/vlibc_contracts.py and its rows in scripts/test_vlibc_contracts.py.
**Prove**
1. vlibc's builds and tests as your predecessor ran them (gcc 16, clang 21 with libc++ and libstdc++; C and C++), with new checks: each library's
   guard predefined (_GLIBCXX_CSTDLIB, _LIBCPP_CSTDLIB), that guard with `#define EXIT_FAILURE 1`, the guard after <cmath>: the same names as without vlibc.
2. S/edg-backend-B/attack.py and attack_c.py again with the new text, and with pre-definitions in PAIRS (the guards, the pass-through macro, EXIT_FAILURE,
   RAND_MAX, NULL): what is left must be 2130's class only (a guard of the platform's own header); list it.
3. Routes by which _GLIBCXX_CSTDLIB becomes defined without that read, or is undefined after it: `#undef` by the program between two includes, a header of
   libstdc++ that includes <cstdlib> by quotes, freestanding, <cstdlib> of libstdc++ 14 (S/edg-backend-A/g14 holds the container's headers; else the
   container recipe is in his report 1).
4. With the prover, one at a time: verdicts/hole_cxx.cpp and hole_std.cpp refuted; the offsetof programs refuted (S/orch/offsetof, S/edg-backend-A/offsetof);
   std::malloc and std::free through <cstdlib> alone under both libraries as before; a contract through <string> alone under libc++.
5. The no-prover comparison of your predecessor's selection (old vlibc against new, libc++ and libstdc++ 16): the same result as his.
Freeze the drivers with the final vlibc compiled in as S/frozen/p-v1/ (default libc++; its --stdlib= gives the other rows), README with the sums last: build them
from a checkout of your own whose src/, include/, scripts/ are W's now. The audit and the whole-corpus proof use them.
**Hand over** the vlibc change as one diff against 3d992b4 and its commit message (no attribution trailer); you commit nothing.
**Your share:** 6 front-end workers, 2 runs with the prover. Report to S/edg-backend-B-report-2.md, the hand-back the same text, at most 50 lines.
