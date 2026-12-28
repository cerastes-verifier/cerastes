# edg-backend-A, briefing 3: a user's header that the front end passed by (question 2129)

You are a fresh instance. Read: S/briefings/common.md; record /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/decisions/0011-verify-driver.md, "Amendment (2026-12-28 ...)", the last section
(it is the rule: build exactly it); question 2129 in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/questions.md. **Why it matters:** an ordinary project hits it: `-I include` with an own
limits.h, search.h or regex.h verifies another program than the one that is built. It is unsound in main today.
**You own:** src/backend/system_read.{h,cpp}, verify_config.{h,cpp}, diagnostics.{h,cpp} (one tag), back_end.cpp (the call), src/driver/verify_main.cpp
(only what hands over the list of directories), src/driver/selftest.cpp (rows of your own). Part T's edits in verify_main.cpp and selftest.cpp are in W,
uncommitted and under audit: do not touch their lines. Everybody else's files: tests/ and scripts/*.py are test-mutator's, scripts/*vlibc* are
edg-backend-B's.
**Where:** report_program_files_read_as_system (system_read.cpp) already walks every file record and knows the program's `#include` line
that reached one. The comparison "is there another file of this name in a user directory" is a pure function over paths: put it where
selftest.cpp can call it, with fixtures in a temporary directory.
**Think about, and test each:** several D that are prefixes of F (/usr/include and /usr/include/x86_64-linux-gnu); `-I` with a relative
path, `..`, a symbolic link, a trailing slash; `-I` of a system directory itself (same physical file: harmless; what is refused today
stays refused by the same message); I/N a directory, unreadable, dangling; a file with the same bytes; F reached only by a system
header; F read more than once or guarded; the primary file itself; a header the user names by its absolute path; both modes; under each row of
--stdlib=; vlibc's shim (N = stdlib.h) and <vlibc/stdlib.h> with another vlibc checkout on the path; <cerastes.h> with another
cerastes's include directory on the path, same bytes and other bytes; `#include "limits.h"` with the file beside the program (accepted: no
record under D). Does any existing run of check.sh pass a -I? (scripts/test_run_tests.py, the class with `-I{shadow}`, must keep every outcome.)
Also look, and report without building: `__has_include_next(<x.h>)` in a system header sees the user's directories, which stand last for the front
end and first for the compilers. Does an installed header take another arm by it while no file of the user's is read?
**Evidence to reproduce first:** /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/pending/cxx-library/s1/advisor-probes/confirm/c4_user_dir_shadow.c with -I .../advisor-probes/U2.
**Build** in a directory of your own (cmake with a copy of W/build/cmake's cache values), not in W/build: the binaries there are being read by others.
Then W/build once at the end, when the orchestrator says so.
**Net:** the driver's self-test; the probes above, each with its outcome in a table; no program without -I changes (the orchestrator runs the
regeneration). No prover but for five runs. Counsel: two calls at most.
Report to S/edg-backend-A-report-3.md: the diff's outline, the message text, the table, and end-to-end tests that test-mutator should add
(name, content, expected outcome).
