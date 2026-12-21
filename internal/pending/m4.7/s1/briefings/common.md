# M4.7 session 1: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). **Worktree** (run every command
from it, absolute paths): `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, branch `m4.7` at
`b22e7529` (sources = `main` `6e27aaf7`; its last commit holds only planning documents). Other agents edit it in
parallel, each in its own files: **never `git add`, `git stash`, `git checkout --`, `git reset` or `git commit` in
it.** Session directory: `S=$W/build/m4.7/s1`. The approved plan: `$W/.claude/plans/m4-7-function-pointers.md`: read
its Context, §0, §1, §2 (the rule text and the Step 0 tables), §3 and §9; the later parts only where your briefing
says. The facts behind it: `$W/internal/notes/m4.7.md` and the survey reports in `$W/internal/pending/m4.7/planning/`.
Source layout: `src/backend/encode.cpp` (EDG IL -> VIR), `src/vir/` (VIR, `check.cpp`, `lower.cpp`: VIR -> Viper),
`src/viper/` (emitter, prelude, the VIR self-test cases), `src/driver/`, `scripts/lint_viper.py` (the lint, record
0067), `scripts/run_tests.py` (the harness; `tests/README.md` is its grammar).

**The row** makes C function pointers verifiable: a function type carries a contract, written on its typedef; a call
through a pointer is checked against it; the place where a function becomes a pointer is where cerastes proves that
the function meets it. **This session only prepares:** Step 0 (the baseline, the probes P94, the Silicon spikes S62,
the flips' lists, Part A's tests written but not run), record 0076, one string-only commit (Commit R), and the fork
series that lets a typedef carry `requires` and `ensures`. Nothing of the feature itself is built here.

**Another execution session (M4.6 session 10) is live on this machine.** Never touch its worktree
`.claude/worktrees/m4.6`, its branch, its `build/`, its processes, its container `m4.6-s10-check` or its lane
`~/cerastes-e1e2/base` on the box; never edit, build or run anything in the main checkout
`/home/mborland/Documents/cerastes/cerastes`. A `java`, `z3`, `cerastes` or `run_tests.py` process may be ITS: before
you stop any process, make sure that you started it (its cwd or its arguments are under `$S`); **never `pkill` or
`killall` by name.**

A wrong program reported as verified is the worst outcome this project has: every rule is **positive identification**
(accept exactly the shapes named; anything else is refused with a diagnostic or is an internal error), never
"everything but". A form the work turns up that is not in the plan's §1 is refused, pinned with home M8 and reported
to the orchestrator as a deviation; it is not built.

Rules:
1. **Never call the `advisor` tool or agent.** A question goes to the orchestrator in your report, with the facts and
   what you would do; go on with whatever it does not block.
2. **Only edit the files your briefing assigns you.** Never edit anything under `third_party/`. Never push anything.
   The orchestrator makes every commit in cerastes. Never edit an `expect:` line of an existing test (invariant 1); a
   golden file is an expectation too. A change to an existing test's verdict or an existing program's Viper is a STOP:
   report it, change nothing.
3. **Machine limit: all agents of this session together run at most 5 verifier runs** (a `cerastes verify`, a Silicon
   `java`, a `run_tests.py` worker each count), and never more than 12 minus the ones session 10 runs. Your share is in
   your briefing. Before each batch: `pgrep -c java` (your batch must keep the machine's total at 12 or less) and
   `free -g` (at least 6 GB available, else wait). Batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`; never
   a bare `&` loop. **No `run_tests.py` run unless your briefing gives you one.** Run every lint with `CERASTES_JOBS=1`.
   No-Silicon probes go through the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, as
   `scripts/regen_vpr.py` does). **The owner's rule: "if you kill a run make sure that you cleanup everything"**: after
   any stopped or timed-out run, look in `ps` for ITS z3/java and kill that process group; run direct Silicon under
   `setsid --wait` or GNU `timeout`, in the foreground.
4. **Builds** in `$W` only through `flock $W/build/m4.7/build.lock cmake --build $W/build/cmake ...`. Pinned tools:
   `. build/env.sh` (it exists once the edg-backend's bootstrap has finished; the signal is `$S/BOOTSTRAP-DONE`).
5. **Never pass `--help` (or any first argument but an output directory) to `cerastes-vir-selftest`**: it writes
   thousands of files into a directory of that name.
6. **Reports:** write each report to `$S/<role>-report-<k>.md` (k = 1, 2, ...) as well as handing it back (the hand-back
   may be lost: the file is what reaches the orchestrator). Lead with the outcome; mark every claim [R] (read in code or
   output you produced this session, with file:line or the command) or [I] (inferred). Keep the hand-back short: the
   outcome, the decisions you need, the report's path.
7. **State file:** keep `$S/<role>-state.md` current (done, in progress, the exact next step, files changed, processes
   started). A fresh agent replaces you from it when your context runs low.
8. **Processes:** stop every process you started before you hand back; never leave a shell waiting in the background
   across a hand-back. Containers only with `docker run --init`, named for what they are.
9. **Permissions:** if a permission is denied, stop that action and report it; do not work around it.
10. **Report what happened:** a check that did not run is "not run"; a FAIL or UNCLEAR is never rounded up; when an
    output disagrees with what was expected, quote the output. An outcome outside the plan's tables is a stop and a
    question, not a judgement call.
11. Times: `date -u`. C++ tool code in the owner's Boost style (`CLAUDE.md`). `run_tests.py` reads a comment line that
    starts `// twin:`, `// expect:`, `// mode:` (and the other header keys of `tests/README.md`) as a header line, in a
    test and in a `.vpr` file alike: never start a description or a body comment with a header key.
12. Scratch files go under `$S/<your role>/`, never `/tmp`. Write nothing under `internal/` unless your briefing gives
    you the file.
