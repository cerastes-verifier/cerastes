# M4.6 session 7: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). **Worktree** (run every command
from it, absolute paths): `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, branch `m4.6` at
`506c145d` (= `main`, pushed). The worktree was clean at the session's start; other agents edit it in parallel (each
in its own files): **never `git add`, `git stash`, `git checkout --`, `git reset` or `git commit` anything.** The main
checkout `/home/mborland/Documents/cerastes/cerastes` is the owner's: never edit, build or run anything there. Session
directory: `S=$W/build/m4.6/s7`. The approved plan: `.claude/plans/m4-6-chars-and-strings.md` (§1, §2, §6). **Record
0075** (`internal/decisions/0075-chars-and-strings.md`) is the rule text and wins over the plan. Source layout:
`src/backend/encode.cpp` (EDG IL -> VIR), `src/vir/` (VIR, `check.cpp`, `lower.cpp`: VIR -> Viper), `src/viper/`
(emitter, prelude, the VIR self-test cases `selftest_cases*.inc`), `src/driver/`, `scripts/lint_viper.py` (the lint,
record 0067).

The row (M4.6, "Chars and strings") is in its seventh session: Commits R and 1 to 8 are in (string atoms, literals,
`const` arrays, vlibc's `<string.h>`, the ports, heap `char` buffers). **This session:** Part M, `main(int argc, char
**argv)` as the program's entry (record 0075 item 17, with question 596's `ARGV_LIVE`), Commit 9; and two small items
the owner's defaults ask for first: the lint's grouping hole (question 654) and the push tier's parts in CI
(question 656), each its own commit.

**Inputs of earlier sessions** are under `internal/pending/m4.6/s1/` to `s6/` (designs, audit reports, briefings,
reports; S61's fixtures in `internal/pending/m4.6/s1/s61/fixtures/`). `internal/notes/m4.6.md` "Session 1" to
"Session 6" hold what later parts must know. **Paths of the form `build/m4.6/s6/...` in those files are gone**; the
saved copies are under `internal/pending/m4.6/s6/`. Write every output under `$S`; never write under `internal/`
unless your briefing gives you a file there.

A wrong program reported as verified is the worst outcome this project has: every rule is **positive
identification** (accept exactly the shapes named; anything else is refused with a diagnostic or is an internal
error), never "everything but". A form the work turns up that §1 of the plan does not list is refused at its C line,
pinned, with home M8 or S15, and reported to the orchestrator as a deviation; it is not built.

Rules (the plan's §7 and the handoff's §4):
1. **Never call the `advisor` tool.** A question goes to the orchestrator in your report (or a message), with the
   facts and what you would do; go on with whatever it does not block.
2. **Only edit the files your briefing assigns you.** `src/`, `tests/`, `scripts/`, `doc/` each have one owner. Never
   edit anything under `third_party/`. Never write in the vlibc clone. Never commit in cerastes, never push anything:
   the orchestrator commits. Never edit an `expect:` line of an existing test (invariant 1); a golden file is an
   expectation too. A retired test is deleted in the working tree (`rm`), never `git rm`. A change to an existing
   test's verdict, an existing program's Viper or map, or a self-test case's verdict is a STOP: report it, change
   nothing.
3. **Machine limit: at most 12 concurrent verifier runs in all** (a `cerastes verify`, a Silicon `java`, a
   `run_tests.py` or `viper_mutate.py` worker each count; 16 cores, 29 GB; the workstation was OOM-killed twice). A
   `strcmp`-heavy Silicon run takes 4 to 5 GB: budget by memory too. Your share is in your briefing. Batches only
   through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop. **One `run_tests.py` runner at a time in
   the session:** ask the orchestrator before you start one. No-Silicon probes go through the regeneration hook
   (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py` does). A mutation lane keeps its Viper in
   a private `--vpr-dir`. `scripts/lint_viper.py` starts up to `$CERASTES_JOBS` JVMs: run every lint with
   `CERASTES_JOBS=1`. **The owner's rule: "if you kill a run make sure that you cleanup everything"**: after any
   stopped or timed-out run, check `ps` for its z3/java and kill the process group; run direct Silicon under `setsid`
   or GNU `timeout`.
4. **Builds** only through `flock $W/build/m4.6/build.lock cmake --build $W/build/cmake ...` (`-j` as your briefing
   says). **No test run on a build that a queued fix will replace:** the orchestrator says when a binary is frozen
   (`$S/frozen/<name>/`); tests and probes use the frozen binaries (`--cerastes <frozen>/cerastes` or a copy of
   `build/env.sh` pointing at them), never `build/cerastes` while someone may rebuild it. Pinned tools: `. build/env.sh`.
   `run_tests.py` reads `build/env.sh` and cannot be told another binary: run it through a wrapper (session 6's
   `internal/pending/m4.6/s6/` notes; `internal/notes/m4.6.md` "Session 6": a copy of `env.sh` with `CERASTES_VERIFY`
   and `CERASTES_FE` pointed at the frozen directory, `run_tests.ENV_SH` set to it, then `main`).
5. **Never pass `--help` (or any first argument but an output directory) to `cerastes-vir-selftest`**: it writes
   thousands of files into a directory of that name (it happened twice in session 6). Look at `git -C $W status
   --short` for odd entries at the worktree's root after any tool run.
6. **Reports:** write each report to `$S/<role>-report-<k>.md` (k = 1, 2, ...) as well as handing it back (the
   harness may refuse a second hand-back: the file is what reaches the orchestrator). Lead with the outcome; mark
   every claim [R] (read in code or output you produced this session, with file:line or the command) or [I]
   (inferred). Keep the hand-back short (the outcome, decisions you need, the report's path).
7. **State file:** keep `$S/<role>-state.md` current (what is done, what is in progress, the exact next step, the
   files you changed, processes you started). A fresh agent replaces you from it at about 350k tokens of context.
8. **Processes:** stop every process you start (Silicon `java`, `z3`, `cerastes`, waiters, `until` loops) before you
   hand back. Never leave a shell waiting in the background across a hand-back. Check for a running tool with
   `ps -eo args | awk '$1 ~ /python/ && /run_tests.py|viper_mutate.py|lint_viper.py/'`. Containers only with
   `docker run --init`, named for what they are.
9. **Permissions:** if a permission is denied, stop that action and report it; do not work around it.
10. **Report what happened:** a check that did not run is "not run"; a FAIL or UNCLEAR is never rounded up; when a
    tool's output disagrees with what was expected, quote the output.
11. Times: `date -u`. C++ tool code in the owner's Boost style (`CLAUDE.md`); `scripts/format.sh --check`. Tests and
    doc examples are never formatted. `run_tests.py` reads a body comment that starts `// twin:`, `// expect:` or
    `// mode:` as a header line: write `// S61 twin:` or similar in bodies.
12. **Expectations:** a must-fail C test names one error at one line for one cause; a new test's `expect:` line may
    be corrected after its first run only with the reason written in its header (question 160), each listed in your
    report. Invariant 2: every encoding rule gets at least one must-verify and one must-fail test.
13. Scratch files go under `$S/<your role>/`, never `/tmp`.
14. **Design before code** (invariant 6): an agent with a design phase writes its design file and waits for the
    orchestrator's go file (named in its briefing) before editing `src/` or `scripts/`.
