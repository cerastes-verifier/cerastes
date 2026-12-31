LANE READY (2026-12-30 19:45 UTC)

matt@clang4.cpp.al, ~/cerastes-lanes/s21, container `cerastes-s21` (cerastes-e1d:26.04: gcc-16, g++-16, clang-21, JDK 17; `--init
--memory 40g`; user matt).  This workstation's /usr/include and clang-21/libc++ headers are mounted over the image's; the lane's
w/ is mounted at the worktree's path.  Scripts in T = build/s21/s2/tools.  Frozen builds pushed: base, b1 (include/ and test
fixtures from s1/*-wt, where their env.sh points).

A list of tests through run_tests.py (both modes, native-ok with clang and GCC, as each header says):

    T/lane_tests.sh <frozen name> <checkout> <list file> <jobs>
    e.g. OUT=$S/<you>/runs setsid nohup T/lane_tests.sh b1 $S/b1-wt $S/<you>/x.list 4 > x.log 2>&1 < /dev/null &

- the list: test files relative to <checkout>, one a line, '#' comments; <checkout> gives tests/ and scripts/ (the twin rule runs:
  a positive test without its must-fail twin fails)
- run name <frozen>-<list base name> (RUN= for another); calling again resumes: pass/fail kept, not-measured run again; another
  build or any change under tests/ scripts/ is refused (give a new RUN=)
- the box runner is detached: killing the call leaves it going, the same call attaches.  NOWAIT=1, STOP=1, LIMIT=<s> per test (3600)
- logs: <OUT>/<run>/{results.tsv, run.log, out/<test with / as __>.log}; OUT default S/lane-runs.  Viper stays on the box
  (t/<run>/tree/build/lt/<test>/vpr)
- exit 0 all pass, 1 a fail, 75 none failed but some not measured, 2 usage.  `not-measured` is never an outcome
- jobs: the runner itself keeps all runs together to 4 (05:00-21:00 UTC) or 16 (21:00-05:00, 4 while load >= 130), 6 GB free
- it unsets the image's CERASTES_* (CERASTES_CI_PROFILE would turn an excluded test's failure into "diverges") and skips the two
  EDG staleness checks (no EDG tree there; the build is frozen).  Tests needing cpfe use this workstation's build/edg/bin/cpfe

One program (`cerastes verify`, default build: base; F=b1 for another):

    T/lane_verify.sh /abs/file.c [--std=c++20 ...]     OUT=<dir> fetches out.vpr/.map/.log; LIMIT=<s> (300); EXTRA="/abs/a.h"
    T/lane_silicon.sh /abs/file.vpr [seconds]          Silicon on a hand-edited .vpr

READ THE LAST LINE: outcome=verified|error|rejected|tool-failure|not-measured exit=N seconds=N (the script itself exits 0).
Each is one job, outside the runner's count.

A new frozen build: mkwt.sh, then lane_tests.sh pushes it (lane_verify.sh needs T/lane_push.sh <name> first).
T/lane_make.sh refreshes the shared files.  Never touch another container or directory on the box.

Proved 2026-12-30 with b1: add_through_pointer.c verified and add_through_pointer_wide.c `13: overflow`, both modes (4 s each);
6 list tests pass, 16-30 s each (struct_copy, its _int_false_alarm twin, heldgroup_loop_{callee_keeps,cell_alias_check,
literal_pointer_read,owns_range}); a wrong expect line is `fail`; LIMIT=3 is `not-measured`, no process or zombie left.
