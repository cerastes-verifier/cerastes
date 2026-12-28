# Advisor call 1 (Fable; the session's one): the rule text of record 0083 before it is filed

**Session:** the C++ library row, session 1. Plan: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/.claude/plans/cxx-library.md (approved by the owner 2026-12-26; its §2 is the
source of the record's items). State log: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/orchestrator-state.md. Your report: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/advisor-report-1.md is written by me from your
hand-back (you cannot write).
**What you read:** /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0083-the-cxx-library-that-the-build-links.md (a draft; not filed, no code exists).
**Kind of call:** the design read of a record before Commit R. It blocks Commit R and all code of the row.

## Sources
- The planning's evidence: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/pending/cxx-library/planning/README.md, reports/cold-read-1.md, reports/cold-read-2.md (two
  earlier designs of item 4 were unsound; each was found by a cold read).
- Step 0's measurements on today's base: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-A-report-1.md (sweep, values with wide strings, the global namespace, public
  macros over one library, libstdc++ 14) and /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/il-analyst-report-1.md (the tests; may come while you read).
- The records amended: 0011 items 2, 3, 4 (the closed list of configuration macros) and 9; 0046 items 2 to 4; 0020's amendment of
  2026-12-26, item 6; 0084 C1 and C6. Question 2032 and 2100 to 2125: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/questions.md.
- Code that carries the rules: src/driver/verify_main.cpp (build_edg_command, about line 495, and what follows to 760),
  src/backend/config_macros.cpp, src/backend/system_read.cpp, src/backend/encode.cpp (library_class_in, reject_library_size),
  third_party/vlibc/include/vlibc/, scripts/vlibc_contracts.py.

## What differs from the approved §2 (please test each)
1. Item 7 speaks of macros too (question 2032, given to this row by the owner on 2026-12-27) and says that the closing holds only for
   the library that the success line names.
2. Item 7 says that no complete list of values folded otherwise exists, and names EDG bug 0043.
3. Item 7 ends 0084's excuse by position ("a library class's size that a system header writes in its own text"): is that right once the
   value is the build's? Session 3 builds it.
4. Item 8: group H's new measurement includes names that arrive through other headers.
5. Item 4 (c) and item 10: two holes that Step 0 found on 2026-12-28, unsound, older than the row, in main, confirmed by me with the
   prover and with binaries (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/orch/offsetof/, /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-A/offsetof/). Questions 2126 and 2127 went to the owner at 04:52Z; the
   plan's rule 2116 allows no more change in vlibc without his word. Test both rules as hard as the rest.
6. Item 4's check now compares the whole set of public macros, not only the planning's seven bits, which had missed offsetof.
7. Item 7: EDG bug 0043 is reached through libc++'s wide-string comparison in constant expressions (34 rows of 948); a check that is
   "red on any differing row" would be red there from its first day. The text names them as known rows. Is that right, or must the
   wide comparisons be refused where a constant is read (record 0084 refuses every way we tried)?

## Questions
- **Q1.** Attack item 4 as a proof: is there a way to include a header, a predefined or `-D`'d guard, an order, or a header of
  libstdc++ 14 to 16 or libc++ (18 to 21) by which cerastes, with the exact forwarder, sees a declaration, an overload or a macro
  that the build with `-I <vlibc>/include` does not, or the reverse? Look at: the macro _GLIBCXX_INCLUDE_NEXT_C_HEADERS already
  defined by an outer header when the forwarder defines and undefines it; the guard VLIBC_CSTDLIB defined by the program; the
  shim's `#include_next` before the guard run many times; a user directory given by -I that holds a stdlib.h or a cstdlib of its own.
- **Q2.** Item 1 and 5: files of one library read while another row is chosen (an absolute `#include "/usr/include/c++/15/..."`, or
  -I of it). My view: such a file is under /usr/include, so it is a system file by path today, and the version check of item 5 sees
  only the version macro; the build reads the same absolute path. Is a refusal owed when a file under another row's directories is
  read? Recommended: refuse it (fail closed, no consumer), exit status 2, in session 2 with item 5.
- **Q3.** Item 7's support for macros is an argument ("the same headers"), and for values a check. Should the row also keep a check for
  public macros over one library (front end, clang, g++ after each standard header; a public name that differs and is not on
  0011's closed list is red)? Evidence: Step 0's item 6. Recommended: yes, in session 3's stdlib_values.py, if Step 0 shows that
  the list is short enough to be explained name by name.
- **Q4.** Item 3's rule for reading a compiler's answer: what answer passes it and yet lets cerastes read another library than that
  compiler does? (Audit C attacks the code in session 4; here only the rule.)
- **Q5.** Item 6: a program for which the line passes in cerastes and in the compiler, though the build's library differs in a size, a
  type or a macro; and the exemption's condition.
- **Q6.** Items 4 (c) and 10. For (c): does the __need_ protocol hold with clang's, gcc's, glibc's and the macOS SDK's <stddef.h> and with
  libc++ 18 to 21's wrapper, and can a later `#include <stddef.h>` of the program lose something by it? For 10: a program that tests
  such a name by another way (a macro argument, `__has_include`, stringizing, a use that is no conditional), and a correct ordinary
  program that the rule would refuse.
- **Q7.** Anything that the text forgets to refuse or to state.

Rule on each with the change of text that you want, word for word where you can. Say for each finding whether it is unsound or fails
closed, and which session's part it touches.
