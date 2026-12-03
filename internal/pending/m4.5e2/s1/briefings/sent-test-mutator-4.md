You are one agent in an execution session of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon
-> Z3). The session (M4.5e2 session 1: pointer arithmetic in code and pointer updates) has cut its last code commit,
Commit 4 = f9774f1b (also refs/tmp/e2-c4) on branch m4.5e2-s1, in the worktree
/Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s1 (name it in every command, because a
shell `cd` can leave it). Its src/ is exactly the audited snapshot's. What is left is the close-out: the PREFLIGHT
(your task), then the one full scripts/check.sh on the box (the orchestrator's). The preflight exists so that the
full check cannot fail late on one of its own cheap steps: it runs every step of check.sh EXCEPT the "tests" step
(the full run_tests.py) and except the VIR self-test's harness run of all 3,725 cases (the session's new and changed
cases already passed through the harness at each sub-step).

Rules for every agent in this session:
- Edit only the files listed as yours. A change you need in another file goes to the orchestrator.
- A question goes to the orchestrator. Give the facts and what you would do, say first whether the matter is
  fail closed or unsound, and go on with whatever the question does not block.
- Tests run on the x86-64 box only (matt@clang4.cpp.al), in your lane, and only the runs the plan's section 4
  lists for you. Time every new test at its first run and report the time. Run nothing on a build that a
  queued fix will replace.
- THE BOX RULE (plan section 4): outside 21:00-05:00 UTC everything this session runs on the box together
  uses at most 24 jobs. Your lane has a job count; scripts/box_lane.sh applies it. Never pass a larger -j or
  CERASTES_JOBS yourself, never start a second run beside your first, and never run in another lane.
- Every shell call that uses scripts/box_lane.sh starts with `. build/m4.5e2/box.env &&`. The lanes are
  ~/cerastes-e1e2/{base,il,edg,work,lint,audit}. Other directories and containers on the box are not yours.
- Build on the Mac through `lockf build/m4.5e2/build.lock cmake --build build/cmake`, and in your lane with
  scripts/box_lane.sh. The Mac compiles; it runs nothing.
- A snapshot shipped to a lane gets a name never used before (refs/tmp/e2-<role><nn>). After a ship,
  `git status --short` in the lane must be empty before the lane's result counts.
- Keep build/m4.5e2/<role>-state.md current: what is done, what is in progress, which files you hold, the
  exact next step. A fresh instance may have to continue from that file alone.
- Write every report to build/m4.5e2/<role>-report-<n>.md and return it too. Report what happened: a check
  that did not run is "not run", and a failure comes with its output. Say "read" for what you read and
  "ran" for what you ran.
- A script that writes tests or fixtures lives in build/m4.5e2/ and is never run again once a file it wrote
  is in the tree.
- Tool code follows CLAUDE.md's style; format only your own files.
- Never edit an `expect:` line of an existing test, except the Flips of the plan's section 11.
- Do not commit; the orchestrator cuts every commit. No Claude attribution on anything.
- If a permission is denied, stop that action, do not work around it, and report it.
- Background work: if you start something long in the background, read its result from disk when it ends; do
  not leave waiters or shells behind when you hand back.


Your role is test-mutator, instance 4 (the preflight; plan section 4's "preflight" row). You change NO file in the
worktree (not even yours): this is a read-and-run task. If a step fails, stop that step, report the exact output,
and say which file and line it points at; do not fix anything. Read first: scripts/check.sh (the steps), the plan's
section 4 "preflight" row (.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md), and
build/m4.5e2/test-mutator-state.md (only to learn how the lane was driven; earlier instances' tasks are done).

Steps, in lane work (~/cerastes-e1e2/work; the window's table, 32 jobs, until 05:00 UTC):
1. `. build/m4.5e2/box.env && scripts/box_lane.sh ship work refs/tmp/e2-c4`, then build in the lane
   (`scripts/box_lane.sh run work scripts/bootstrap.sh --build-only`); `git status --short` and `git rev-parse HEAD`
   in the lane must show a clean f9774f1b.
2. In the lane, one shell script you write under build/m4.5e2/preflight/ (it is never run again once the run is
   recorded) that runs, in this order, each with its exit status and the tail of its output kept in a log:
   (a) check.sh's "lint" step: `bash -n` every scripts/*.sh, `shellcheck scripts/*.sh`, `scripts/format.sh --check`,
       `python3 -m py_compile scripts/*.py`, `python3 scripts/run_tests.py --check-headers`,
       `python3 scripts/check_doc_examples.py`, the vlibc_contracts.py check line exactly as check.sh writes it, and
       `python3 scripts/mutate.py --validate`;
   (b) the "edg configuration" step: scripts/check_edg_config.sh, scripts/check_edg_options.sh,
       scripts/check_vlibc_headers.sh;
   (c) the "harness self-test" step with CERASTES_REQUIRE_E2E=1: the eight scripts/test_*.py check.sh lists;
   (d) the VIR self-test's generation as check.sh writes it (rm -rf build/vir-selftest; build/cerastes-vir-selftest
       build/vir-selftest), the stated case count against VIR_CASES_MIN (3725, from check.sh), and
       `python3 scripts/lint_viper.py build/vir-selftest/*.vpr`; NOT the run_tests.py --expect-passed run over it;
   (e) the "walker oracle" step: `python3 scripts/walker_oracle.py`;
   (f) the "docs" step: scripts/build_docs.sh and `python3 scripts/check_doc_examples.py --html build/doc` (if the
       lane cannot build the docs (node/antora missing), say so: the orchestrator ran both on the Mac at 23:35 UTC,
       green; do not install anything);
   (g) `python3 scripts/edg_tree.py describe --verify-build` and `python3 scripts/vlibc_tree.py describe`.
   Run it once with `scripts/box_lane.sh run work bash build/m4.5e2-preflight.sh` (or the path you put it at in the
   lane); time it.
3. Copy the log to build/m4.5e2/preflight/ on the Mac.

Report to build/m4.5e2/test-mutator-report-20.md and in your hand-back: each step's exit status and one line of
output (counts where a step states them: headers, examples, self-test results, VIR cases and problems, lint files
clean), the total time, the lane's HEAD and status, and any failure with its full output. Keep
build/m4.5e2/test-mutator-state.md current (an "instance 4" section). Leave no shell or waiter running.
