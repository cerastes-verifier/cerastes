# edg-backend-A, briefing 4 (a fourth, fresh instance): question 2129 by comparing two readings (question 2140)

Read: S/briefings/common.md; record /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0011-verify-driver.md, the last section (the rule: build exactly it); questions 2129, 2138, 2140 in
/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/questions.md; S/auditor-report-q1.md (what refuted the first build; its programs are in S/audit-q/); src/driver/two_readings.h whole and of
two_readings.cpp what start, finish, compare_readings and the rendering need; verify_main.cpp from build_edg_command to the end of verify_command.
**You own:** src/driver/two_readings.{h,cpp}, verify_main.cpp, selftest.cpp, and the files below for taking out. test-mutator (second instance) owns tests/ and
scripts/*.py; edg-backend-B (second instance) works in the vlibc worktree.

1. **Take out the first build:** src/backend/system_read.{h,cpp}, verify_config.{h,cpp}, back_end.cpp and diagnostics.def go back to the last commit's text
   (`git -C /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library diff -- src/backend` shows only that build; nobody else has edits there), its rows in selftest.cpp and its lines in verify_main.cpp too.
   Part T's uncommitted lines in verify_main.cpp, selftest.cpp, CMakeLists.txt, tool_paths.h.in and cxx_library.* stay as they are.
2. **Build the third reading** as the record says: only when the command line has a user -I; in parallel with the other two; the comparison a plain equality of
   token sequences through the existing splitter (line markers followed for positions, not compared); the driver prints the refusal in the shape of its
   other late refusals (`#cerastes-user_header_passed_by`, the summary line). The message says that a compiler searches the -I directories first, names the
   two files where a header is the cause, and what to do: rename the header, or keep it beside the file that includes it and include it with quotes. Never
   "verify without that directory" alone: that verifies another program than the one built with it (Audit Q1, F7).
   __DATE__ and __TIME__: how do the two readings treat the clock today? The same here.
3. **-I:** a path that exists and is no directory: refused; `=<dir>`: refused. A missing directory as today.
4. The suffix list (Audit Q1, F9): if one front-end option closes it for all readings without changing any program's tokens, add it and say so; else leave it.
5. **Rows in selftest.cpp:** the comparison (equal, one token more, less, other; only a pragma; only a string), the order of the list for several -I, a platform
   directory given with -I, the refusals of 3, a third reading that fails. End-to-end tests are test-mutator's: give him the list.
**Prove:** every program of Audit Q1 (F1 to F5, F9, F10) and of S/edg-backend-A-report-3.md: refused where the binaries refute, accepted where not. His random
comparison (S/audit-q/rnd/) with the final driver: no accepted case may differ from gcc or clang in the 13 macros but by F4's class with today's
vlibc. Do both with part P's vlibc too (S/frozen/p-v1/ or, until it is there, the worktree /home/matt/Documents/cerastes/vlibc-cstdlib through
CERASTES_VLIBC_SRC in a build of your own): with it the documented -I <vlibc>/include/vlibc must be accepted; without it a refusal is expected.
Time of a run with -I before and after on three programs.
**Build** in a directory of your own, not W/build. Freeze as S/frozen/q2140/ (README with the sums last; name the checkout and the vlibc compiled in).
**Your share:** 6 front-end workers, 2 runs with the prover, at most 20 in all. Counsel: two calls.
Report to S/edg-backend-A-report-4.md, at most 50 lines, and hand the same text back; do not commit.
