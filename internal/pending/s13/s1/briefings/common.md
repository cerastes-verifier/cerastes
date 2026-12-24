# S13 session 1: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). **Worktree** (absolute paths; **never `cd` anywhere**, in a Bash call neither `cd <dir> && cmd`; only inside a script file; use `git -C`):
`W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13`, branch `s13`. Session directory `S=$W/build/s13/s1`. Read `/home/mborland` in older notes as `/home/matt`. Other agents edit the worktree in parallel, each in its own files: **never `git add`, `git stash`, `git checkout --`,
`git reset`, `git restore`, `git merge` or `git commit` in it** (one exception: a NEW file under `src/` needs `git add -N <file>` by its owner, or `format.sh` does not see it).

**This session** (plan `$W/.claude/plans/s13-deeper-folds.md`: read all of its §1, §2, §3 and the lines of §5 about you): cerastes closes every node a function opened (Part F: item 17, the nested fold on demand; Commit 1) and opens a node reached through links (Part V: item 18, the inserted `unfold` over a chain; Commit 2).
**The rule** is record 0073, "Amended by S13", items 17 and 18 (`$W/internal/decisions/0073-owning-trees-and-mutual-cycles.md`); until it is filed the same text stands in the plan's §2. Once filed it wins over the plan. Background: record 0071 items 6 to 9, 12, 14 and "Listed limits"; record 0073 items 6 to 11, 13, 14, 16;
the spikes `$W/internal/pending/s13/planning/spikes.md` with `programs/` and `tools/` beside it, and `cold-read.md` (its findings 1 and 2 are the (C1) and (C2) of item 17). Line numbers in the plan are of `6064d2edf2` (the same source as this branch's start): find a place by its function's name.
Source layout: `src/backend/encode.cpp` (EDG IL -> VIR), `src/vir/` (VIR, `check.cpp`, `lower.cpp`: VIR -> Viper), `src/viper/` (emitter, prelude, the VIR self-test cases), `src/driver/`, `scripts/lint_viper.py` (the lint, record 0067), `scripts/run_tests.py` (the harness; `tests/README.md` is its grammar).

**M4.7's session 7 is live on this machine** (`.claude/worktrees/m4.7`). Never touch its worktree, branch, lane, slice, builds, containers or processes, nor the main checkout. Before you stop any process, make sure that you started it (its cwd or its arguments are under `$W`); **never `pkill` or `killall` by name.** Batches run under `nice -n 10`.

A wrong program reported as verified is the worst outcome this project has: every reader and every lint rule is **positive identification** (accept exactly the shapes named; anything else is refused with a diagnostic, keeps today's outcome, or is an internal error), never "everything but". A form the work turns up that is not in the record is not built: report it.

Rules:
1. **Never call the `advisor` tool or agent, and spawn no agent of your own.** A question goes to the orchestrator in your report (or, when it blocks you, by handing back early), with the facts and what you would do; go on with whatever it does not block.
2. **Only edit the files your briefing assigns you.** Never edit anything under `third_party/`. Never push anything. The orchestrator makes every commit. Never edit an `expect:` line of an existing test (invariant 1) unless your briefing lists that file as an approved flip; a golden file is an expectation too. A change to an existing test's verdict,
   or to an existing program's Viper that your briefing does not name, is a STOP: report it, change nothing. No `inhale`, no axiom, no changed condition of an existing row.
3. **Machine limits.**
   - *This workstation* (it ran out of memory three times; a Silicon JVM can take 12 to 14 GB): **at most 6 verifier runs at a time for the whole session** while M4.7 is live (your share is in your briefing), and never more than 20 on the machine: `pgrep -c java` and `free -g` (at least 14 GB available, else wait) before each batch.
     **Every verifier run goes through `$S/tools/memrun`**, no exception: `$S/tools/memrun timeout 300 <cerastes> verify ...`, in every `xargs`, run script and direct Silicon run; a whole runner: `MEM_ONE=20G $S/tools/memrun python3 scripts/run_tests.py -j <n> ...`. The slice `cerastes-s13.slice` holds 20 GB for the session, 12 GB a run, no swap:
     a run past it is killed alone (exit 137: "too much memory", say so, do not repeat it at a higher limit). Regeneration through the hook starts no Silicon and needs it not.
   - *The old computer* (`ssh mborland@192.168.1.167`; lane `~/cerastes-lanes/s13`, never `base` or another's): the targeted test runs of development, at most 10 at once for the session. Before a run: `uptime; free -g; pgrep -c java; docker ps`, and again a minute into it; the later one backs off if another session works there. A memory limit of 24 GB
     on the container or slice; the boot ID (`cat /proc/sys/kernel/random/boot_id`) before and after: a run that a reset cut is discarded.
   - Batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop. **One `run_tests.py` runner per machine**; only the runs your briefing gives you (with an EMPTY list it runs everything). Lints with `CERASTES_JOBS=1` unless your briefing gives a share. No-Silicon probes go through the regeneration hook
     (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py` does).
   - **The owner's rule: "if you kill a run make sure that you cleanup everything"**: after any stopped or timed-out run, look in `ps` for ITS z3/java and kill that process group; run direct Silicon under `setsid --wait` or GNU `timeout`, in the foreground.
4. **Builds** in `$W` only through `flock $W/build/s13/build.lock nice -n 5 cmake --build $W/build/cmake -j 14 ...`. The build sees everybody's edits: keep the tree compiling (edit in steps that compile); when a build breaks in a file that is not yours, wait a few minutes and retry before you report it. **An agent that rebuilds `build/cerastes` breaks
   another's running comparison: copy the binary to your own directory before you run anything longer than a minute with it.** Pinned tools: `. $W/build/env.sh`. `run_selftests.py`, and `test_run_tests.py` whole, rebuild `build/`: only under the same lock.
5. **Never pass `--help` (or any first argument but an output directory) to `cerastes-vir-selftest`**: it writes thousands of files into a directory of that name.
6. **Reports:** write each report to `$S/<role>-report-<k>.md` as well as handing it back (the hand-back may be lost: the file is what reaches the orchestrator). Lead with the outcome; mark every claim [R] (read in code or output you produced this session, with file:line or the command) or [I] (inferred). Hand back at most 40 lines: the outcome, the
   decisions you need, the report's path.
7. **State file:** keep `$S/<role>-state.md` current (done, in progress, the exact next step, files changed, processes started). A fresh agent replaces you from it when your context runs low: say so in your report when you pass about 300k tokens.
8. **Processes:** stop every process you started before you hand back; never leave a shell waiting in the background across a hand-back.
9. **Permissions:** if a permission is denied, stop that action and report it; do not work around it.
10. **Report what happened:** a check that did not run is "not run"; a FAIL or UNCLEAR is never rounded up; when an output disagrees with what was expected, quote the output.
11. Times: `date -u`. C++ tool code in the owner's Boost style (`CLAUDE.md`, Conventions); `scripts/format.sh` lays it out (run it only on your own files). `run_tests.py` reads a comment line that starts `// twin:`, `// expect:`, `// mode:` (and the other header keys of `tests/README.md`) as a header line, in a test and in a `.vpr` file alike:
    never start a description or a body comment with a header key.
12. Scratch files go under `$S/<your role>/`, never `/tmp`. Write nothing under `internal/` or `doc/` unless your briefing gives you the file.
