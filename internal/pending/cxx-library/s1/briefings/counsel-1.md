# Counsel call 1 of the orchestrator: the checkpoint before Commit 1 (part T), and the forwarder's rule (part P)

Session: the C++ library row, session 1; plan /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/.claude/plans/cxx-library.md (section 3, "Commit 1, part T" and "Commit 2, part P"). State log:
/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/orchestrator-state.md. Report: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/counsel-report-1.md is saved by me from your hand-back.

## A. Commit 1 (blocks the commit)
Candidate tree: `git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library show --stat refs/tmp/cxxlib-s1-c1` (parent: HEAD, whose last commits are documents). Checks: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/c1-checks.log (being
written), /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/proof-t1/result.txt with my notes below, S/auditor-report-t1.md (approve), S/test-mutator-report-1.md, S/edg-backend-A-report-2.md.
Proof: 37,378 Viper files and maps identical, 25 tests (50 files) and 32 refusal texts more from the driver's own checkout, identical; 6,758
refusal texts identical. The front-end tests' refusals (about 300 runs) were not compared; the EDG command line is byte-identical.
Four choices of the test-mutator beyond his briefing (his report, "Choices beyond the briefing"): I would accept all four.
Findings I would leave for session 2, in internal/notes/cxx-library.md: his item 2; audit T1's F4 (one more assert in ci-linux.sh), F5
(tomllib on macOS); edg-backend-A's 2 (no libstdc++ row when clang selects an unmeasured GCC: what is Linux's default then?).
Question: is anything missing before this commit, or wrongly deferred?

## B. The forwarder's text (blocks part P; rule text, so only your opinion: I decide and Audit P, Fable, attacks it)
Record 0083 item 4 (a) as filed: `#include_next <cstdlib>` before the guard, then the shim's <stdlib.h> under libstdc++'s pass-through macro.
Found by edg-backend-B (S/edg-backend-B/verdicts/hole_cxx.cpp, hole_std.cpp; his state file S/edg-backend-B/state.md; his report comes): a program
that defines the C++ library's own guard (_GLIBCXX_CSTDLIB, _LIBCPP_CSTDLIB) before <cstdlib> gets nothing in its build, and with the forwarder
<stdlib.h> in cerastes: `#ifdef EXIT_FAILURE` verifies the wrong arm. The base refutes it: the hole is new with the forwarder.
Options:
 1. The forwarder includes the shim only `#ifdef EXIT_FAILURE` (the platform's <stdlib.h> was really read). A program that defines the guard
    AND EXIT_FAILURE itself passes it (EXIT_FAILURE is an ordinary name before <stdlib.h> is included).
 2. The same with several names of the platform's header at once (EXIT_FAILURE, RAND_MAX, MB_CUR_MAX and its own guard).
 3. The forwarder never reads the platform's header: it includes only the contracts (a file of vlibc's that holds the shim's part below its
    #include_next), so that the platform's names come from the library's <cstdlib> or not at all. More change in vlibc than 2123.
 4. No forwarder (2121's option b): std::malloc through <cstdlib> alone has no contract under libstdc++; six tests are tied to libc++.
My inclination: 3 if it is small (the shim's headers split in two files), because it removes the class; else 1 with the rest stated.
Question: which, and is there a fifth? Please try them on paper against: <cstdlib> then <stdlib.h>, the reverse, <string> alone under libc++
(which reaches <cstdlib> and <stdlib.h>), each guard predefined, and the record's own property.
