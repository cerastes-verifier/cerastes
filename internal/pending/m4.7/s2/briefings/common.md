# M4.7 session 2: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). **Worktree** (run every command
from it, absolute paths; never `cd` into another worktree): `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7`,
branch `m4.7` at `fa759b07`. Other agents edit it in parallel, each in its own files: **never `git add`, `git stash`,
`git checkout --`, `git reset`, `git restore` or `git commit` in it** (one exception: a NEW file under `src/` needs
`git add -N <file>` by its owner, or `format.sh` does not see it). Session directory: `S=$W/build/m4.7/s2`.

**Read first:** `$W/internal/decisions/0076-function-pointers.md` (the rule; it wins over everything else: items 1 to 7,
18 and "Not built" are this part's), `$W/internal/notes/m4.7.md` (facts with file and line; "Session 1"),
`$S/briefings/interface.md` (the VIR interface between the encoder and the lowering), the plan's §4 "Part A"
(`$W/.claude/plans/m4-7-function-pointers.md`). Your briefing names what else.
Source layout: `src/backend/encode.cpp` (EDG IL -> VIR), `src/vir/` (VIR, `check.cpp`, `lower.cpp`: VIR -> Viper),
`src/viper/` (emitter, prelude, the VIR self-test cases), `src/driver/`, `scripts/lint_viper.py` (the lint, record
0067), `scripts/run_tests.py` (the harness; `tests/README.md` is its grammar).

**This session builds Part A** (Commit 1): plain function types, function-pointer values as parameters, arguments and
locals whose address is not taken (`const` ones too: question 722), conversions of a function's name, the dispatcher
`fnptr_call_<k>` with the trusted `fnptr_ext_<k>`, calls through a pointer, the refusal of a recursion through one.
**Not in this part, refused with a message that names the form** (a form a later part of this row builds says "M4.7,
not built yet"; a form of "Not built" names its home, M8 unless the record says otherwise): contract types (Part B),
what this unit did not convert (item 8, Part X), members, globals, `static` locals, address-taken locals, pointers to
function pointers (Part C), arrays and results (Part R).

**Other execution sessions are live on this machine:** M4.6 session 10 (worktree `.claude/worktrees/m4.6`, box lane
`~/cerastes-e1e2/base`) and S11 (worktree `.claude/worktrees/s11`). Never touch their worktrees, branches, builds,
processes, containers or lanes; never edit, build or run anything in the main checkout
`/home/mborland/Documents/cerastes/cerastes`. A `java`, `z3`, `cerastes` or `run_tests.py` process may be THEIRS: before
you stop any process, make sure that you started it (its cwd or its arguments are under `$W`); **never `pkill` or
`killall` by name.**

A wrong program reported as verified is the worst outcome this project has: every reader and every lint rule is
**positive identification** (accept exactly the shapes named; anything else is refused with a diagnostic or is an
internal error), never "everything but". A form the work turns up that is not in the record is refused and reported to
the orchestrator; it is not built.

Rules:
1. **Never call the `advisor` tool or agent.** A question goes to the orchestrator in your report (or, when it blocks
   you, by handing back early), with the facts and what you would do; go on with whatever it does not block.
2. **Only edit the files your briefing assigns you.** Never edit anything under `third_party/`. Never push anything.
   The orchestrator makes every commit. Never edit an `expect:` line of an existing test (invariant 1); a golden file is
   an expectation too. A change to an existing test's verdict or to an existing program's Viper that your briefing does
   not name is a STOP: report it, change nothing.
3. **Machine limit: all agents of this session together run at most 5 verifier runs** (a `cerastes verify`, a Silicon
   `java`, a `run_tests.py` worker, a lint JVM each count), and never more than 12 minus the ones the other sessions
   run. Your share is in your briefing; the baseline's script (`$S/tools/baseline.sh`) holds 3 of the 5 until
   `$S/base/steps.txt` ends with `ALL` (about 02:45Z). Before each batch: `pgrep -c java` and `free -g` (at least 6 GB
   available, else wait). Batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop. **No
   `run_tests.py` run of tests unless your briefing gives you one.** Run every lint with `CERASTES_JOBS=1`. No-Silicon
   probes go through the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`
   does). **The owner's rule: "if you kill a run make sure that you cleanup everything"**: after any stopped or
   timed-out run, look in `ps` for ITS z3/java and kill that process group; run direct Silicon under `setsid --wait` or
   GNU `timeout`, in the foreground.
4. **Builds** in `$W` only through `flock $W/build/m4.7/build.lock cmake --build $W/build/cmake -j 8 ...`. The build
   sees everybody's edits: keep the tree compiling (edit in steps that compile), and when a build breaks in a file that
   is not yours, wait a few minutes and retry before you report it. Pinned tools: `. build/env.sh`. The base binaries
   are `$S/frozen/base/` (ready when its README exists).
5. **Never pass `--help` (or any first argument but an output directory) to `cerastes-vir-selftest`**: it writes
   thousands of files into a directory of that name.
6. **Reports:** write each report to `$S/<role>-report-<k>.md` (k = 1, 2, ...) as well as handing it back (the hand-back
   may be lost: the file is what reaches the orchestrator). Lead with the outcome; mark every claim [R] (read in code or
   output you produced this session, with file:line or the command) or [I] (inferred). Keep the hand-back short: the
   outcome, the decisions you need, the report's path.
7. **State file:** keep `$S/<role>-state.md` current (done, in progress, the exact next step, files changed, processes
   started). A fresh agent replaces you from it when your context runs low: say so in your report when you pass about
   300k tokens.
8. **Processes:** stop every process you started before you hand back; never leave a shell waiting in the background
   across a hand-back.
9. **Permissions:** if a permission is denied, stop that action and report it; do not work around it.
10. **Report what happened:** a check that did not run is "not run"; a FAIL or UNCLEAR is never rounded up; when an
    output disagrees with what was expected, quote the output.
11. Times: `date -u`. C++ tool code in the owner's Boost style (`CLAUDE.md`, Conventions); `scripts/format.sh` lays it
    out (run it only on your own files, and only when nobody else is mid-edit in them). `run_tests.py` reads a comment
    line that starts `// twin:`, `// expect:`, `// mode:` (and the other header keys of `tests/README.md`) as a header
    line, in a test and in a `.vpr` file alike: never start a description or a body comment with a header key.
12. Scratch files go under `$S/<your role>/`, never `/tmp`. Write nothing under `internal/` or `doc/` unless your
    briefing gives you the file.
