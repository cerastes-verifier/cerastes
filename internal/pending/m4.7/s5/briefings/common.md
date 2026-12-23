# M4.7 session 5: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). **Worktree** (absolute paths; never `cd` anywhere, never `cd <dir> && cmd`; `git -C`):
`W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, branch `m4.7`. Read `/home/mborland` in older notes as `/home/matt`. Other agents edit the worktree in parallel, each in its own files: **never `git add`, `git stash`, `git checkout --`, `git reset`, `git restore`, `git merge` or
`git commit` in it** (one exception: a NEW file under `src/` needs `git add -N <file>` by its owner, or `format.sh` does not see it). Session directory: `S=$W/build/m4.7/s5`.

**Read first:** `$W/internal/decisions/0076-function-pointers.md` (the rule; it wins over everything else: items 1 to 5, 8 to **11** and "Not built" are this session's),
`$W/internal/notes/m4.7.md` "Session 3" and "Session 4" (facts, and what each says about Part R). Your briefing names what else (the plan: `$W/.claude/plans/m4-7-function-pointers.md`, §1, §5 "Part R").
Source layout: `src/backend/encode.cpp` (EDG IL -> VIR), `src/vir/` (VIR, `check.cpp`, `lower.cpp`: VIR -> Viper), `src/viper/` (emitter, prelude, the VIR self-test cases),
`src/driver/`, `scripts/lint_viper.py` (the lint, record 0067), `scripts/run_tests.py` (the harness; `tests/README.md` is its grammar).

**This session:** Merge M (`main` at `6fb22192`: S16, which fixed two unsound forms in the covers of outputs), then **Part R: arrays of function pointers in every storage, `const` tables, ranges and quantifiers over them, function-pointer results** (record items 10 and 11; Commit 6; rule in short: `$S/briefings/part-r.md`). Parts A, X, B and C are committed.

**Other sessions share this machine** (S16's, M5b's: idle now). Never touch their worktrees, branches, builds or processes, nor the main checkout
`/home/matt/Documents/cerastes/cerastes`. Before you stop any process, make sure that you started it (its cwd or its arguments are under `$W`); **never `pkill` or `killall` by name.** Batches run under `nice -n 10`.

A wrong program reported as verified is the worst outcome this project has: every reader and every lint rule is
**positive identification** (accept exactly the shapes named; anything else is refused with a diagnostic or is an
internal error), never "everything but". A form the work turns up that is not in the record is refused and reported to
the orchestrator; it is not built.

Rules:
1. **Never call the `advisor` tool or agent, and spawn no agent of your own (the owner, 2026-12-23: the Fable budget is nearly used).** A question goes to the orchestrator in your report (or, when it blocks
   you, by handing back early), with the facts and what you would do; go on with whatever it does not block.
2. **Only edit the files your briefing assigns you.** Never edit anything under `third_party/`. Never push anything.
   The orchestrator makes every commit. Never edit an `expect:` line of an existing test (invariant 1); a golden file is
   an expectation too. A change to an existing test's verdict or to an existing program's Viper that your briefing does
   not name is a STOP: report it, change nothing.
3. **Machine limit** (the workstation ran out of memory on 2026-12-22: a JVM takes 12 to 14 GB):
   - **every verifier run goes through `$S/tools/memrun`**, no exception: `$S/tools/memrun timeout 300 <cerastes> verify ...`, in every `xargs`, run script and direct Silicon run; a whole runner: `MEM_ONE=34G $S/tools/memrun python3 scripts/run_tests.py -j <n> ...` (so also `viper_mutate.py`). One slice of 34 GB for the
     whole session, 12 GB per single run, no swap: a run past it is killed alone (exit 137: "too much memory", say so in the report, do not repeat it at a higher limit). Regeneration through the hook starts no Silicon and needs it not.
   - all agents of this session together run at most 10 verifier runs; your share is in your briefing or in my last message; **a program with several `static` locals beside declared-only functions, or a Viper file over about 200 KB, runs alone** (the slow shapes: `$W/internal/notes/m4.7.md`).
     Before each batch: `pgrep -c java` and `free -g` (at least 16 GB available, else wait).
   - Batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop. **No `run_tests.py` run of tests unless your briefing gives you one** (one runner at a time in a checkout; with an EMPTY list it runs everything). Run every lint with `CERASTES_JOBS=1`. No-Silicon probes go through the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`
     does). **The owner's rule: "if you kill a run make sure that you cleanup everything"**: after any stopped or timed-out run, look in `ps` for ITS z3/java and kill that process group; run direct Silicon under `setsid --wait` or GNU `timeout`, in the foreground.
4. **Builds** in `$W` only through `flock $W/build/m4.7/build.lock nice -n 5 cmake --build $W/build/cmake -j 14 ...`. The build
   sees everybody's edits: keep the tree compiling (edit in steps that compile), and when a build breaks in a file that
   is not yours, wait a few minutes and retry before you report it. **An agent that rebuilds `build/cerastes` breaks another's running
   comparison: copy the binary to your own directory before you run anything longer than a minute with it.** Pinned tools: `. build/env.sh`.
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
