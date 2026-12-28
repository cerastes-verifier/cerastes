# soundness-auditor (FABLE), Audit P: vlibc's shim and its forwarder <cstdlib> (record 0083 item 4)

Read S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1); record 0083 item 4 whole in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0083-the-cxx-library-that-the-build-links.md; questions 2121, 2123, 2126, 2130, 2131,
2138 to 2141 in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/questions.md; S/edg-backend-B-report-1.md and -2.md; S/counsel-report-1.md, B. The vlibc diff and the scripts' diff: named at the end.
Frozen driver with the final vlibc: S/frozen/p-v1/ (its README names the checkout); --stdlib=libc++ is its default, libstdc++, libstdc++-15 and -16 the other rows.
**The question (the plan's words):** a route or a predefined guard by which cerastes sees a declaration, an overload or a macro that the build does not, or the
reverse. The build is g++ 16 and 15 over libstdc++, clang 21 over both libraries, with only `-I <vlibc>/include`, or without vlibc at all.
**Six texts of this item were unsound,** each found by an attack and confirmed by a run: the shim behind the library's directories; the plain forwarder; the guard
before the #include_next; the unconditional #undef; the read of <stdlib.h> without the library's; the library's guard alone (route2.cpp). So look for the seventh:
1. The forwarder's two tests (_GLIBCXX_CSTDLIB became defined, _STDLIB_H is defined): a sequence in which both hold and the shim's read of <stdlib.h> still adds a
   name, an overload or a macro: partial reads of glibc's <stdlib.h> (__need_ forms), an earlier <stdlib.h> through extern "C++" or a namespace, #undef of any reserved
   name between two includes, #pragma push_macro/pop_macro of a guard, a header of libstdc++ 14, 15, 16 that includes <cstdlib> or <stdlib.h> in an unusual way
   (<bits/std_abs.h>, <cmath>, <math.h>, <complex.h>, <tgmath.h>, <parallel/...>, <ext/...>).
2. The headers' own test (d): a route by which the platform's header IS read and the contracts are missing is fail closed; a route by which it is not read and the shim's
   part stands is not. Both headers, C23 and C++20.
3. A contract that attaches to another declaration than the one the program calls: overloads of abs, div, memchr, strchr in namespace std and at global scope; using
   declarations; a program's own function of the name.
4. The check scripts/shim_fingerprint.py: what kind of difference does it not see (types, default arguments, noexcept, attributes, templates, a macro's effect)? Is a listed
   leftover hiding a real one? Is a row skipped in silence?
5. scripts/vlibc_contracts.py: a vlibc header that a later pin could bring, passes the script and breaks the property.
6. Does the change let any program verify that the base refused, beyond the six <cstdlib> tests? (The comparison: S/edg-backend-B/, report 2.)
Known and stated: 2130 (a program that defines the platform's own guard itself), 2127 (the names of <cerastes.h>), the C++ library's identity (item 7).
**Time box: 120 minutes; 2 verifier runs at a time, through S/tools/memrun; 6 front-end workers.** Scratch: S/audit-p/. You edit nothing and spawn no agent.
**Report** in the hand-back: the verdict first, then findings (blocking / should fix / note; unsound or fail closed; program, command, the binary's answer), at most 70 lines.
**The material:** the vlibc change S/edg-backend-B/vlibc-cstdlib-forwarder-v2.diff (worktree /home/matt/Documents/cerastes/vlibc-cstdlib, uncommitted, against 3d992b4); the scripts:
`git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library show 7d50560a86adbe65d992f017a9e0a8e2cabd444b -- scripts` (shim_fingerprint.py is new); part P's tests: `git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library show --stat 7d50560a86adbe65d992f017a9e0a8e2cabd444b -- tests`. The attack logs: S/edg-backend-B/p2/. The frozen driver's README names its checkout.
