# M4.6 session 6: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). **Worktree** (run every command
from it, absolute paths): `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, branch `m4.6` at
`cfe85aa1` (= `main`, pushed). **The worktree holds Part C2 uncommitted** (`src/` changes, `const_array_*` tests,
`selftest_cases69.inc` with `git add -N`): never `git add`, `git stash`, `git checkout --` or `git reset` anything.
**The main checkout `/home/mborland/Documents/cerastes/cerastes` is the owner's: never edit, build or run anything
there**; use absolute paths under `$W` and `git -C $W`. **The owner runs an EDG side session in another terminal**
(the EDG fork `~/Documents/compiler`, its worktrees and its own cerastes worktree): never touch those, and leave
machine headroom for it. Session directory: `S=$W/build/m4.6/s6`. The approved plan:
`.claude/plans/m4-6-chars-and-strings.md` (§1, §2, §5). **Record 0075** (`internal/decisions/0075-chars-and-strings.md`)
is the rule text and wins over the plan.

The row (M4.6, "Chars and strings"): string atoms, string literals and `const` arrays as read-only storage, vlibc's
`<string.h>`, heap `char` buffers, `main(argc, argv)`, three VeriFast ports, the tutorial chapter. Committed so far:
Commits R, 1 to 5 (Part C1, string literals: `e51c70e7`) and a self-test fix (`dc7d606b`). **This session (6):**
Commit 6 (Part C2, `const` arrays: built and audited in session 5, owed its lint rows), then Part P (the ports, Commit
7) and Part H (heap `char` buffers, Commit 8), and a small fix of question 640's refusal.

**Inputs of earlier sessions** are under `internal/pending/m4.6/s1/` to `s5/` (designs, audit reports, briefings,
reports). `internal/notes/m4.6.md` "Session 1" to "Session 5" hold what later parts must know. **Paths of the form
`build/m4.6/s5/...` in those files are gone**; the saved copies are in `internal/pending/m4.6/s5/` (not every file was
saved). Write every output under `$S`; never write under `internal/pending/`.

A wrong program reported as verified is the worst outcome this project has: every rule is **positive
identification** (accept exactly the shapes named; anything else is refused with a diagnostic or is an internal
error), never "everything but". A form the work turns up that §1 of the plan does not list is refused at its C line,
pinned, with home M8 or S15, and reported to the orchestrator as a deviation; it is not built.

Rules (the plan's §7 and the handoff's §4):
1. **Never call the `advisor` tool.** A question goes to the orchestrator in your report (or a message), with the
   facts and what you would do; go on with whatever it does not block.
2. **Only edit the files your briefing assigns you.** `src/`, `tests/`, `scripts/`, `doc/` each have one owner. Never
   edit anything under `third_party/`. Only a vlibc-owner writes in the vlibc clone (none this session). Never commit
   in cerastes, never push anything: the orchestrator commits. Never edit an `expect:` line of an existing test
   (invariant 1); a golden file is an expectation too. A retired test is deleted in the working tree (`rm`), never
   `git rm`. A change to an existing test's verdict, an existing program's Viper or map, or a self-test case's verdict
   is a STOP: report it, change nothing.
3. **Machine limit: at most 12 concurrent verifier runs in all** (a `cerastes verify`, a Silicon `java`, a
   `run_tests.py` or `viper_mutate.py` worker each count; 16 cores, 29 GB; the workstation was OOM-killed twice; the
   owner's side session uses some of it). A `strcmp`-heavy Silicon run takes 4 to 5 GB: budget by memory too. Your
   share is in your briefing. Batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop.
   **One `run_tests.py` runner at a time in the session:** ask the orchestrator before you start one. No-Silicon
   probes go through the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`
   does). A mutation lane keeps its Viper in a private `--vpr-dir`. `scripts/lint_viper.py` starts up to
   `$CERASTES_JOBS` JVMs: run every lint with `CERASTES_JOBS=1`. **The owner's rule: "if you kill a run make sure that
   you cleanup everything"**: after any stopped or timed-out run, check `ps` for its z3/java and kill the process group;
   run direct Silicon under `setsid` or GNU `timeout`.
4. **Builds** only through `flock $W/build/m4.6/build.lock cmake --build build/cmake ...` (nothing builds while a suite
   run is going). **No test run on a build that a queued fix will replace:** the orchestrator says when a binary is
   frozen (`$S/frozen/<name>/`); tests and probes use the frozen binaries (`--cerastes <frozen>/cerastes` or a copy of
   `build/env.sh` pointing at them), never `build/cerastes` while someone may rebuild it. Pinned tools: `. build/env.sh`.
5. **Reports:** write each report to `$S/<role>-report-<k>.md` (k = 1, 2, ...) as well as handing it back (the
   harness may refuse a second hand-back: the file is what reaches the orchestrator). Lead with the outcome; mark
   every claim [R] (read in code or output you produced this session, with file:line or the command) or [I]
   (inferred). Keep the hand-back short (the outcome, decisions you need, the report's path).
6. **State file:** keep `$S/<role>-state.md` current (what is done, what is in progress, the exact next step, the
   files you changed, processes you started). A fresh agent replaces you from it at about 350k tokens of context.
7. **Processes:** stop every process you start (Silicon `java`, `z3`, `cerastes`, waiters, `until` loops) before you
   hand back. Never leave a shell waiting in the background across a hand-back. Check for a running tool with
   `ps -eo args | awk '$1 ~ /python/ && /run_tests.py|viper_mutate.py|lint_viper.py/'`. Containers only with
   `docker run --init`, named for what they are.
8. **Permissions:** if a permission is denied, stop that action and report it; do not work around it.
9. **Report what happened:** a check that did not run is "not run"; a FAIL or UNCLEAR is never rounded up; when a
   tool's output disagrees with what was expected, quote the output.
10. Times: `date -u`. C++ tool code in the owner's Boost style (`CLAUDE.md`); `scripts/format.sh --check`. Tests and
    doc examples are never formatted. `run_tests.py` reads a body comment that starts `// twin:`, `// expect:` or
    `// mode:` as a header line: write `// S61 twin:` or similar in bodies.
11. **Expectations:** a must-fail C test names one error at one line for one cause; a new test's `expect:` line may
    be corrected after its first run only with the reason written in its header (question 160), each listed in your
    report. Invariant 2: every encoding rule gets at least one must-verify and one must-fail test.
12. Scratch files go under `$S/<your role>/`, never `/tmp`. Look at `git -C $W status --short` for odd entries at the
    worktree's root after a tool run (a regeneration once took `--help` as its output directory and wrote 9,162 files
    into `./--help`).
13. **Design before code** (invariant 6): an agent with a design phase writes its design file and waits for the
    orchestrator's go file (named in its briefing) before editing `src/`.
