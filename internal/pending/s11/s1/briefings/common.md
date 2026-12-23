# S11 session 1: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). **Worktree** (absolute paths; every
command from it): `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11`, branch `s11` at `ae534ff6`
(documents only over `6e27aaf7`). Session directory `S=$W/build/s11/s1`. The approved plan:
`$W/.claude/plans/s11-loop-places.md` (read §1, §2, your part of §3, §5 to §8). Source: `src/backend/encode.cpp` (EDG IL
-> VIR), `src/vir/` (VIR, `check.cpp`, `lower.cpp`: VIR -> Viper), `src/viper/` (emitter, the VIR self-test cases
`selftest_cases*.inc`), `scripts/lint_viper.py` (record 0067), `scripts/run_tests.py` (`tests/README.md` is its grammar).

**The row.** In a unit that allocates arrays of a type T, a pointer local of type `T *` used by a loop gets one range
place over its whole block (on only where the function holds the block's token: record 0065 item 19) and no place for the
one cell it points to. So a pointer to a cell the function holds without a token of its own (`int *r = &s->b`) loses its
object in the loop: `permission` on a correct program. Fail closed. **Part A** (this session) gives such a pointer the
one-cell place of record 0047 item 10 beside its range place, under `B != null && !tk_<tag>` and the usual apart
conjuncts (plan §2, 19a). Part B (a null test on the other root in token-place disjointness, 19b) is session 2's unless
the orchestrator says otherwise. Evidence from the planning: `$W/internal/pending/s11/planning/` (`spikes.md`,
`cold-read.md`, `spike1` to `spike4`, `va-list.txt`).

**Two other sessions are live on this machine** (M4.6 session 10 in `.claude/worktrees/m4.6`, M4.7 in
`.claude/worktrees/m4.7`). **Touch nothing of theirs**: no write, no `cd`, no build, no kill in their worktrees,
branches, `build/`, processes, containers or box lanes. The main checkout `/home/mborland/Documents/cerastes/cerastes`
is the owner's: never edit, build or run there. The tools in `internal/pending/m4.6/s9/tools/` name M4.6's worktree:
**never run them**; use the copies in `$S/tools/`.

A wrong program reported as verified is the worst outcome this project has. Every reader and rule is **positive
identification** (accept exactly the shapes named; anything else is refused or is an internal error), never "everything
but". A form your work turns up that is not in your briefing's scope is not built: report it as a deviation.

Rules:
1. **Never call the `advisor` tool or spawn the `advisor` agent.** Questions go to the orchestrator in your report, with
   the facts and what you would do; go on with whatever they do not block.
2. **Edit only the files your briefing gives you.** Never `git add`, `git stash`, `git checkout --`, `git reset`, `git
   commit`, never push: the orchestrator commits. Never edit `third_party/`. Never edit an `expect:` line of an existing
   test (invariant 1); a golden is an expectation. A retired test is deleted or moved in the working tree (`rm`, `mv`),
   never `git rm`/`git mv`. A change to an existing test's verdict, to an existing program's Viper or map outside the
   plan's V-A list, or to a self-test case's verdict is a STOP: report it, change nothing.
3. **Machine limit: this session's agents together use at most 3 verifier runs** (a `cerastes verify`, a Silicon `java`,
   a `run_tests.py` or `viper_mutate.py` worker each count) while another session is live, and never more than 12 minus
   what `pgrep -c java` shows for the whole machine; each batch only after `free -g` shows 6 GB available. Your share is
   in your briefing. Batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop. **One
   `run_tests.py` runner at a time in the session** (Part A: the test-mutator's). Batches of more than 40 Silicon runs go
   to the box: ask the orchestrator. No-Silicon probes go through the regeneration hook
   (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py` does). Every lint run with
   `CERASTES_JOBS=1`. **The owner's rule: "if you kill a run make sure that you cleanup everything"**: after any stopped
   or timed-out run check `ps` for its z3/java and kill that process group; run direct Silicon under `setsid --wait` or
   GNU `timeout`, in the foreground. Kill only processes you started.
4. **Builds** only through `flock $W/build/s11/build.lock cmake --build $W/build/cmake -j 6`. **No test run on a build a
   queued fix will replace.** Tests and probes use frozen binaries (`$S/frozen/<name>/`), never `build/cerastes` while
   someone may rebuild it. Pinned tools: `. build/env.sh`. `run_tests.py` against a frozen directory:
   `python3 $S/tools/wrap_run_tests.py <frozen dir> [run_tests args...]`. `scripts/test_run_tests.py` runs directly.
5. **Never pass `--help` (or any first argument but an output directory) to `cerastes-vir-selftest`**: it writes
   thousands of files into a directory of that name. Look at `git -C $W status --short` for odd entries after tool runs.
6. **Reports:** write each report to `$S/<role>-report-<k>.md` as well as handing it back. Lead with the outcome; mark
   each claim [R] (read in code or in output you produced this session: file:line or the command) or [I] (inferred).
   Keep the hand-back short: the outcome, decisions you need, the report's path.
7. **State file:** keep `$S/<role>-state.md` current (done, in progress, the exact next step, files changed, processes
   started). A fresh agent replaces you from it at about 350k tokens of context.
8. **Processes:** stop every process you start before you hand back; never leave a shell waiting in the background across
   a hand-back. Containers only with `docker run --init`, named for what they are.
9. **Permissions:** if a permission is denied, stop that action and report it; do not work around it.
10. **Report what happened:** a check that did not run is "not run"; a FAIL or UNCLEAR is never rounded up; output that
    disagrees with what was expected is quoted.
11. Times: `date -u`. C++ in the owner's Boost style (`CLAUDE.md`), `scripts/format.sh --check`; tests and doc examples are
    never formatted. `run_tests.py` reads comment lines that start `// twin:`, `// expect:`, `// mode:` (and the other
    header keys) as header lines, in tests and in `.vpr` files alike: never start another comment with a header key.
12. **Expectations:** a must-fail C test names one error at one line for one cause. A new test's `expect:` line may be
    corrected after its first run only with the reason written in its header (question 160), each listed in your report.
13. Scratch files under `$S/<role>/`, never `/tmp`, never under `internal/` unless your briefing gives you a file there.
14. **Stops** (plan §8): an outcome outside a table of §2; an `expect:` line outside F1 or a golden that would change; a
    Viper or map change outside V-A; a wrong program that verifies; an `inhale`, an axiom, a domain or a trusted row; a
    change in a unit without an array; a need to edit `src/backend`, the EDG fork or vlibc. Report at once.
