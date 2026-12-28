# soundness-auditor (Opus), round P2: the re-read of part P after the Fable audit (time box 60 minutes)

Read S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1); S/auditor-report-p.md (the findings; programs in S/audit-p/src with v.sh, b.sh); record 0083 item 4, (a) to (e), and "The property" in
/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0083-the-cxx-library-that-the-build-links.md; questions 2141, 2144 to 2147 in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/questions.md; S/edg-backend-B-report-3.md.
**Scope: what changed since the Fable audit:** the vlibc headers: `diff -r S/frozen/p-v1/vlibc/include /home/matt/Documents/cerastes/vlibc-cstdlib/include`; the scripts vlibc_contracts.py and
check_vlibc_headers.sh in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library against S/frozen/p-v1/tree/scripts; the suppression of #541 in src/driver/verify_main.cpp. Driver: S/frozen/p-v3/ (README; if it is not there yet, S/frozen/p-v2b/, which
also holds a check of question 2145 that has been withdrawn).
1. **F1 closed?** The helper macro: its gate (__CERASTES__, __THROW, __GLIBC__), the operand `noexcept((labs)(__j))`: can the type of one of the functions still differ between the front end and g++ or
   clang, after any order of includes and declarations, #undef or #define of the macros that the gate reads, a program's macro of the helper's name or of a function's name
   (`#define labs`), a program's own declaration before or after, extern "C++", a namespace, C23? Function by function, the eight of <string.h> too, by a static assertion on the exact type.
2. Is the operand evaluated, looked up or instantiated in a way that changes the program (overloads declared before the header, ADL, a deleted overload)?
3. **F3 closed?** Does the shim still define, undefine or redefine any macro of the platform's, or leave one of its own behind (the helper)? push/pop of each name it uses.
4. N1 (the macOS guards only under __APPLE__), and the forwarder with the changed headers.
5. The contracts say nullptr: is each contract the same as before otherwise (tests/vlibc/trusted_contracts.txt, six lines)? Does the encoder read it alike in C23 and C++?
6. The suppressed warning #541: does it hide an event that another check leaned on?
Known, stated: 2130's rest, 2127, 2145 (vlibc's own names; session 2), 2147's second sentence, F7.
2 verifier runs at a time, through S/tools/memrun; 6 front-end workers. Scratch: S/audit-p2/. You edit nothing. The report in the hand-back: the verdict first, at most 45 lines.
