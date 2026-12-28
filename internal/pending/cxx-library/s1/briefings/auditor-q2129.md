# soundness-auditor (Opus), round Q1: a user's header that the front end passed by (question 2129, with 2138)

Read S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1); record 0011's last section in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/audit-q-wt/internal/decisions/0011-verify-driver.md (the rule; also its bullet of
question 2138); S/edg-backend-A-report-3.md with its two additions; questions 2129 and 2138 in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/questions.md. The diff:
`git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library diff 3b408fbb498474d3fa6079bf30fb724cbae02938 12bf37dfa1d12b134f384cd6ed644df9b76c7f4b -- src`. Frozen driver: S/frozen/q2129/cerastes (its own checkout is /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library).
**The question:** is there still a program that verifies with `-I` directories on the command line while g++, gcc or clang with the same `-I` options (and
-I for cerastes's include) read another file under some name and the binary refutes the contract? Attack in this order:
1. The exemption of 2138, (i) to (iii): an order, a third directory, a symbolic link, a directory given twice under two names, a copy of vlibc that differs only in
   a header the program does not name, `<vlibc/stdlib.h>` against `<stdlib.h>` in one unit, a header of the user's that includes the shim by quotes.
2. The relative name N: files found by quotes beside a system header, names with `..`, directories of the list that lie in each other (/usr/include,
   its multiarch directory, c++/16 below it), a header found through a symbolic link of the system's (several in /usr/include), frameworks no.
3. "Same bytes are harmless": the same text read in another place of the search order: its `#include_next`, its `#pragma once` or guard, its quoted includes, its
   own position (__FILE__ is refused elsewhere). Is there a header with the same bytes that reads otherwise from I than from D? (libc++'s and clang's wrappers; a
   copy of /usr/include/limits.h in I.)
4. A file read and not recorded: a header that the front end skipped because of its guard or #pragma once before it was opened; `__has_include_next`; files read in the
   second reading only; #embed (refused).
5. The older check program_file_read_as_system runs first: can its passing make the new one miss, or the reverse?
6. An ordinary project that is refused without need: say how ordinary (not blocking; the page must say what to do).
Known: the user's directories stay last (record: "Not chosen"). Part P will move the shim's #include_next before its guard.
**Time box: 60 minutes; 2 verifier runs at a time, through S/tools/memrun.** Scratch: S/audit-q/. You edit nothing.
**Report** in the hand-back: the verdict first, then findings (blocking / should fix / note; unsound or fail closed; program and command), at most 60 lines.
