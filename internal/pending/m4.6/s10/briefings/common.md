# M4.6 session 10: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). **Worktree** (run every command
from it, absolute paths): `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, branch `m4.6` at
`6e27aaf7` (= `main`, pushed). The worktree was clean at the session's start; other agents edit it in parallel (each
in its own files): **never `git add`, `git stash`, `git checkout --`, `git reset` or `git commit` anything.** The main
checkout `/home/mborland/Documents/cerastes/cerastes` is the owner's: never edit, build or run anything there. Session
directory: `S=$W/build/m4.6/s10`. The approved plan: `.claude/plans/m4-6-chars-and-strings.md` (§7 ensemble, §3 proofs,
§9 stop rules). Source layout: `src/backend/encode.cpp` (EDG IL -> VIR), `src/vir/` (VIR, `check.cpp`, `lower.cpp`:
VIR -> Viper), `src/viper/` (emitter, prelude, the VIR self-test cases `selftest_cases*.inc`), `src/driver/`,
`scripts/lint_viper.py` (the lint, record 0067), `scripts/run_tests.py` (the harness; `tests/README.md` is its grammar).

The row (M4.6, "Chars and strings", record 0075 accepted) closed in session 8; session 9 built questions 663 and
668. **This session (10) builds the owner's answer to question 672 (= question 667)**: a verified file's own text may
not read a **configuration macro**, a macro that cerastes's front end defines (or leaves undefined) differently from an
ordinary native build (`__EDG__`, `_FORTIFY_SOURCE`, `__OPTIMIZE__`, `__GNUC__`, `__has_builtin`, ...): what is
verified must be the program that is built. The design: `internal/pending/m4.6/s9/667/design-667.md` (its probes and
scan scripts are gone: `build/m4.6/s9` was deleted; regenerate what you need under `$S`). The owner's answers to its
questions (672): groups A to E of its §1.4 in the first build; groups F (`__cpp_*`, `__cpp_lib_*`) and G
(instruction-set macros) later, as stated residuals; a listed name in a skipped group or an unused macro body refused
too. The record: decision 0011 item 4, new sub-item "No configuration macro read in a verified file"
(`internal/decisions/0011-verify-driver.md`), written by the orchestrator before code; it wins over the design where
they differ. New diagnostic tag `config_macro_read`; `expect:` form `rejected cerastes-config_macro_read @ L<n>`.

**Inputs of earlier sessions** are under `internal/pending/m4.6/s1/` to `s9/`. `internal/notes/m4.6.md` "Session 1" to
"Session 9" hold what later work must know. **Paths of the form `build/m4.6/s9/...` in those files are gone**; the
saved copies are under `internal/pending/m4.6/s9/` where they were saved. Write every output under `$S`; never write
under `internal/` unless your briefing gives you a file there.

A wrong program reported as verified is the worst outcome this project has: every rule is **positive
identification** (accept exactly the shapes named; anything else is refused with a diagnostic or is an internal
error), never "everything but". A form the work turns up that is not in your briefing's scope is refused at its C
line, pinned, with home M8, and reported to the orchestrator as a deviation; it is not built.

Rules (the plan's §7 and the handoff's §4):
1. **Never call the `advisor` tool.** A question goes to the orchestrator in your report (or a message), with the
   facts and what you would do; go on with whatever it does not block.
2. **Only edit the files your briefing assigns you.** `src/`, `tests/`, `scripts/`, `doc/` each have one owner. Never
   edit anything under `third_party/`. Never write in the vlibc clone. Never commit in cerastes, never push anything:
   the orchestrator commits. Never edit an `expect:` line of an existing test (invariant 1); a golden file is an
   expectation too. A retired test is deleted in the working tree (`rm`), never `git rm`. A change to an existing
   test's verdict, an existing program's Viper or map, or a self-test case's verdict is a STOP unless your briefing
   pre-registers it: report it, change nothing.
3. **Machine limit: at most 12 concurrent verifier runs in all** (a `cerastes verify`, a Silicon `java`, a
   `run_tests.py` or `viper_mutate.py` worker each count; 16 cores, 29 GB; the workstation was OOM-killed twice). A
   `strcmp`-heavy Silicon run takes 4 to 5 GB: budget by memory too. Your share is in your briefing. Batches only
   through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop. **One `run_tests.py` runner at a time in
   the session:** ask the orchestrator before you start one. No-Silicon probes go through the regeneration hook
   (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py` does). A mutation lane keeps its Viper in
   a private `--vpr-dir`. `scripts/lint_viper.py` starts up to `$CERASTES_JOBS` JVMs: run every lint with
   `CERASTES_JOBS=1`. **The owner's rule: "if you kill a run make sure that you cleanup everything"**: after any
   stopped or timed-out run, check `ps` for its z3/java and kill the process group; run direct Silicon under `setsid
   --wait` or GNU `timeout`, in the foreground (a `setsid` without `--wait` detaches the probe and loses its output).
4. **Builds** only through `flock $W/build/m4.6/build.lock cmake --build $W/build/cmake ...` (`-j` as your briefing
   says). **No test run on a build that a queued fix will replace:** the orchestrator says when a binary is frozen
   (`$S/frozen/<name>/`); tests and probes use the frozen binaries (`--cerastes <frozen>/cerastes` or a copy of
   `build/env.sh` pointing at them), never `build/cerastes` while someone may rebuild it. Pinned tools: `. build/env.sh`.
   `run_tests.py` reads `build/env.sh` and cannot be told another binary: run it through
   `python3 $S/tools/wrap_run_tests.py <frozen dir> [run_tests args...]`. The harness self-test
   (`scripts/test_run_tests.py`) is run directly on `build/`, not through a wrapper (it fails on paths there).
5. **Never pass `--help` (or any first argument but an output directory) to `cerastes-vir-selftest`**: it writes
   thousands of files into a directory of that name. Look at `git -C $W status --short` for odd entries at the
   worktree's root after any tool run.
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
    doc examples are never formatted. `run_tests.py` reads a comment line that starts `// twin:`, `// expect:`,
    `// mode:` (and the other header keys of `tests/README.md`) as a header line, in a test and in a `.vpr` file alike
    (a VIR self-test case's description is its `.vpr`'s first line): never start a description or a body comment
    with a header key. Run every new self-test case through `run_tests.py`, not only the self-test binary, and
    compare every error Silicon reports, not only the first.
12. **Expectations:** a must-fail C test names one error at one line for one cause; a new test's `expect:` line may
    be corrected after its first run only with the reason written in its header (question 160), each listed in your
    report. Invariant 2: every encoding rule gets at least one must-verify and one must-fail test.
13. Scratch files go under `$S/<your role>/`, never `/tmp`.
14. **Design before code** (invariant 6): an agent with a design phase writes its design file and waits for the
    orchestrator's go file (named in its briefing) before editing `src/` or `scripts/`.
