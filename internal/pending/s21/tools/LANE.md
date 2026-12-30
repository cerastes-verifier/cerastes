LANE READY (2026-12-30 01:22 UTC)

The row's lane: matt@clang4.cpp.al, ~/cerastes-lanes/s21, container `cerastes-s21` (cerastes-s8:26.04, `--init --memory 40g`, checked: init=true).
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21, S = W/build/s21/s1, T = S/tools.

One run of `cerastes verify` with a frozen binary (default: the base, 6a648313a2):

    T/lane_verify.sh /abs/path/file.c [verify options, e.g. --std=c++20]
    OUT=/abs/dir T/lane_verify.sh ...     also fetches out.vpr, out.vpr.map, out.log into that directory
    LIMIT=600 ...                         time limit in seconds (default 300)
    EXTRA="/abs/a.h /abs/b.h" ...         further files beside the source
    F=<name> ...                          another frozen build, after T/lane_push.sh <name> (S/frozen/<name> and S/<name>-wt from mkwt.sh)

One Silicon run on a hand-edited .vpr, with the driver's own options:

    T/lane_silicon.sh /abs/path/file.vpr [seconds, default 300]

The last line of each is `outcome=verified|error|rejected|tool-failure|not-measured exit=N seconds=N run=<box dir>`.
`not-measured` (time limit or kill, exit 124/137) is never an outcome.  Error positions name program.vpr / the source's name.

Proved on 2026-12-30 01:20-01:22 UTC with the base:
- tests/memory/add_through_pointer.c: verified (4.0 s; --std=c++20 also verified, 4.2 s)
- tests/memory/negative/add_through_pointer_wide.c: `13: error: overflow`, exit 1 (4.5 s)
- tests/memory/block_guard_global.c (stdlib.h) and tests/memory/address_const_member.cpp (--std=c++20): verified
- lane_silicon.sh: the verified program's .vpr verifies; the failing one's gives its 1 error; with that assert edited to `assert true` it verifies
- LIMIT=2 / seconds=2: outcome=not-measured, no java or z3 left in the container, no zombie

Jobs on the box: the row has 4 jobs by day (24 for all sessions together), more from 21:00 to 05:00 UTC by the box's load
(`ssh matt@clang4.cpp.al uptime`).  Each script call is one job.  Never touch another container or directory there.
The lane holds only what one run needs (frozen binaries, include/, vlibc, silicon.jar, Z3, the EDG base directory, this
workstation's /usr/include, clang-21 and libc++ headers; the JDK 17 is the image's).  No test tree or scripts: ask
edg-backend for a suite or a mutation run.
