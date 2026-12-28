# soundness-auditor (Opus), round P3: the last change of vlibc's headers (time box 35 minutes)

Read S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1); S/auditor-report-p2.md; record 0083 item 4 (c) to (e) in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0083-the-cxx-library-that-the-build-links.md; S/edg-backend-B-report-4.md (if it is there).
**Scope:** `diff -r S/frozen/p-v3/vlibc/include /home/matt/Documents/cerastes/vlibc-cstdlib/include` and the diff of scripts/vlibc_contracts.py between S/frozen/p-v3/tree and /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library. Driver: S/frozen/p-v4/.
The operand form `noexcept(noexcept(<call>))` became a plain `noexcept` where `__gnu_linux__` is defined, with push_macro and pop_macro around `noexcept` and the helper's name.
1. The types of the 17 functions again (your predecessor's ty.cpp, tyv.cpp, ty.c in S/audit-p2/src), over every row against g++ 16, g++ 15 and clang 21, in his 28 forms or a sample that covers each header and order.
2. The gate: can a program make cerastes and a compiler see different values of __gnu_linux__ (define, undef, push/pop_macro, -D/-U; which of these does cerastes refuse)? Is it defined in the front end, g++ and clang alike, in C23 and C++20?
3. push_macro/pop_macro of a keyword and of the helper: is every macro of the program's the same after the header as before, in cerastes and in the compilers; can a program that has pushed the same names itself lose or gain one (the stack);
   does the listing of pragmas (record 0011's closed list, the driver's gate) see them alike?
4. P2's findings 1, 2, 3 (v4, v5, v6, v7, v12), 4 (r2, all nine functions): which are closed now, which stay? The self-test of finding 1 on p-v4.
5. A declaration with a plain `noexcept` after a program's own declaration without it, and the reverse: accepted where g++ and clang accept; no other type.
Known, stated: 2130's rest, 2127, 2145, 2147's second sentence, item 4 (e)'s "not closed".
2 verifier runs at a time, through S/tools/memrun; 6 front-end workers; keep outputs short. You edit nothing. The report in the hand-back: the verdict first, at most 30 lines.
