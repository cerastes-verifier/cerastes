# M4.6 session 3: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). Worktree (run every command from
it, absolute paths): `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, branch `m4.6`, base commit
`31ca9b27` (= `main` = `origin/main`). Session directory: `build/m4.6/s3`. The approved plan:
`.claude/plans/m4-6-chars-and-strings.md` (read §1, §2's items 12 to 15, §4's Part V). **Record 0075**
(`internal/decisions/0075-chars-and-strings.md`) is the rule text and wins over the plan: read its items 12 to 15
closely (item 14's paragraph "The helper's own contract (question 597; S61 (c))" is this session's first piece of
work), and items 3 to 7 with their "As built" paragraph (the string atoms, committed in session 2).

The row (M4.6, "Chars and strings"): string atoms over a zero-terminated buffer of unknown length, string literals
and `const` arrays as read-only storage, **vlibc's `<string.h>`** (six contracts with verified bodies: `strlen`,
`memcpy`, `memcmp`, `strcmp`, `strcpy`, `memset`), heap `char` buffers, `main(argc, argv)`, three VeriFast ports, the
tutorial chapter. Sessions 1 and 2 committed Commit R, Part A (characters, Commit 1) and Part B (the string atoms,
Commit 2). **Session 3 (this one): Part V**, the library, in this order:
1. **The lift of question 597** (record 0075 item 14): a `cerastes_forall` under `!`, as the right operand of `||`, is
   accepted in a read `pure` function's `ensures` and nowhere else (`r == cerastes_forall(...)` stays refused). Its own
   record text (written by the orchestrator from the design), tests, audit round and commit.
2. **V1** (items 12 to 14: a byte-range library routine, `restrict` on a trusted library declaration, vlibc's
   `<string.h>`): Commit 3.
3. **V2** (item 15: vlibc's own sources verified, the self-test option): Commit 4 (likely next session).
Beside them, a time-boxed spike (the handoff's question on slow two-string callers).

**Inputs of earlier sessions** are saved under `internal/pending/m4.6/s1/` and `internal/pending/m4.6/s2/` (their
scratch under `build/` is deleted): read every input path written `build/m4.6/s1/X` or `build/m4.6/s2/X` in a saved
report or briefing as `internal/pending/m4.6/s1/X` or `internal/pending/m4.6/s2/X`. Write every output under
`build/m4.6/s3/`; never write under `internal/pending/`.

A wrong program reported as verified is the worst outcome this project has: every rule is **positive
identification** (accept exactly the shapes named; anything else is refused with a diagnostic or is an internal
error), never "everything but". A form the work turns up that §1 of the plan does not list is refused at its C line,
pinned, with home M8 or S15, and reported to the orchestrator as a deviation; it is not built.

Rules (the plan's §7 and the handoff's §4):
1. **Never call the `advisor` tool.** A question goes to the orchestrator in your report (or a message), with the
   facts and what you would do; go on with whatever it does not block.
2. **Only edit the files your briefing assigns you.** `src/`, `tests/`, `scripts/`, `doc/` each have one owner. Never
   edit anything under `third_party/`. **Only the vlibc-owner writes in the vlibc clone**
   `/home/mborland/Documents/cerastes/vlibc` (everyone else reads it, `git -C <clone> show <rev>:<path>`). Never
   commit in cerastes, never push anything: the orchestrator commits. Never edit an `expect:` line of an existing test
   (invariant 1); a golden file is an expectation too. A retired test is deleted in the working tree (`rm`), never
   `git rm`. A change to an existing test's verdict, an existing program's Viper or map, or a self-test case's verdict
   is a STOP: report it, change nothing.
3. **Machine limit: at most 12 concurrent verifier runs in all** (a `cerastes verify`, a Silicon `java`, a
   `run_tests.py` or `viper_mutate.py` worker each count; the workstation was OOM-killed once: 16 cores, 29 GB). Your
   share is in your briefing. Batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop.
   **One `run_tests.py` runner at a time in the session:** ask the orchestrator before you start one. No-Silicon
   probes go through the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`
   does); `CERASTES_JAVA=/bin/false` is ignored by the driver. A mutation lane keeps its Viper in a private
   `--vpr-dir`. `scripts/lint_viper.py` starts up to `$CERASTES_JOBS` JVMs (the token check): run every lint with
   `CERASTES_JOBS=1`.
4. **Builds** only through `flock build/m4.6/build.lock cmake --build build/cmake` (nothing builds while a suite run is
   going). **No test run on a build that a queued fix will replace:** the orchestrator says when a binary is frozen
   (`build/m4.6/s3/frozen/<name>/`). Pinned tools in your shell: `. build/env.sh`.
5. **Reports:** write each report to `build/m4.6/s3/<role>-report-<k>.md` (k = 1, 2, ...) as well as handing it
   back (the harness may refuse a second hand-back: the file is what reaches the orchestrator). Lead with the
   outcome; mark every claim [R] (read in code or output you produced this session, with file:line or the command)
   or [I] (inferred). Keep the hand-back short (the outcome, decisions you need, the report's path).
6. **State file:** keep `build/m4.6/s3/<role>-state.md` current (what is done, what is in progress, the exact next
   step, the files you changed, processes you started). A fresh agent replaces you from it at about 350k tokens of
   context; when you notice your context getting long, write it and say so in the hand-back.
7. **Processes:** stop every process you start (Silicon `java`, `z3`, `cerastes`, waiters, `until` loops) before you
   hand back. Never leave a shell waiting in the background across a hand-back. Check for a running tool with
   `ps -eo args | awk '$1 ~ /python/ && /run_tests.py|viper_mutate.py|lint_viper.py/'` (a `pgrep -f` with the
   pattern matches its own shell). Containers only with `docker run --init`, named for what they are.
8. **Permissions:** if a permission is denied, stop that action and report it; do not work around it. An `rm -rf` of
   a directory's contents may be refused by the permission check: use a fresh output directory instead.
9. **Report what happened:** a check that did not run is "not run"; a FAIL or UNCLEAR is never rounded up; when a
   tool's output disagrees with what was expected, quote the output.
10. Times: `date -u`. Code style for C++ tool code: the owner's Boost style (`CLAUDE.md`); `scripts/format.sh
    --check`. Tests and doc examples are never formatted. `run_tests.py` reads a body comment that starts `// twin:`,
    `// expect:` or `// mode:` as a header line: write `// S61 twin:` or similar in bodies.
11. **Expectations:** a must-fail C test names one error at one line for one cause; a new test's `expect:` line may
    be corrected after its first run only with the reason written in its header (question 160), each listed in your
    report. Invariant 2: every encoding rule gets at least one must-verify and one must-fail test.
12. Scratch files go under `build/m4.6/s3/<your role>/`, never `/tmp` (the workstation's `/tmp` quota once stopped
    every agent's shell).
13. **Design before code** (invariant 6): an agent with a design phase writes its design file and waits for the
    orchestrator's go file (named in its briefing) before editing `src/`. The orchestrator writes the record text
    from the design.
