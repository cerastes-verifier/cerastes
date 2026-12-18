# M4.6 session 5: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). **Worktree** (run every command
from it, absolute paths): `W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, branch `m4.6` at
`1c9b5526` (= `main` = `origin/main`, pushed). **The main checkout `/home/mborland/Documents/cerastes/cerastes` holds
the same tree on branch `main`: never edit, build or run anything there** (a misdirected edit would be silent): use
absolute paths under `$W` and `git -C $W`, never `cd` to the main checkout. Session directory: `$W/build/m4.6/s5`. The
approved plan: `.claude/plans/m4-6-chars-and-strings.md` (§1, §2's items 8 to 11 and 18, §5's Part C). **Record 0075**
(`internal/decisions/0075-chars-and-strings.md`) is the rule text and wins over the plan.

The row (M4.6, "Chars and strings"): string atoms, string literals and `const` arrays as read-only storage, vlibc's
`<string.h>` (six contracts with verified bodies), heap `char` buffers, `main(argc, argv)`, three VeriFast ports, the
tutorial chapter. Sessions 1 to 4 committed Commit R, Parts A, B and V (Commits 1 to 4), the 597 lift, two soundness
fixes (the macro channel; question 628's refusal of a program file read as a system file) and two CI fixes.
**Session 5 (this one):** first the owner's two answers of session 4's open questions (633: the driver gives
`/usr/local/include` to the front end as an ordinary directory; 634: `line_directive_in_verify` walks the source-file
records), each with its own small commit; then **Part C** (record 0075 items 8 to 11 and 18): C1 string literals as
read-only static storage (Commit 5), C2 `const` arrays (Commit 6).

**Inputs of earlier sessions** are saved under `internal/pending/m4.6/s1/` to `s4/` (designs, audit reports,
briefings, reports, S61's fixtures in `s1/s61/fixtures/`). `internal/notes/m4.6.md` "Session 1" to "Session 4" hold
what later parts must know. Write every output under `build/m4.6/s5/`; never write under `internal/pending/`.
**Do not depend on anything under `build/m4.6/s3/`** (the owner may delete it at any time).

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
   `run_tests.py` or `viper_mutate.py` worker each count; 16 cores, 29 GB; the workstation was OOM-killed twice). A
   `strcmp`-heavy Silicon run takes 4 to 5 GB: budget by memory too (about five such at once). Your share is in your
   briefing. Batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop. **One
   `run_tests.py` runner at a time in the session:** ask the orchestrator before you start one. No-Silicon probes go
   through the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py` does);
   `CERASTES_JAVA=/bin/false` is ignored by the driver. A mutation lane keeps its Viper in a private `--vpr-dir`.
   `scripts/lint_viper.py` starts up to `$CERASTES_JOBS` JVMs (the token check): run every lint with
   `CERASTES_JOBS=1`. **The owner's rule: "if you kill a run make sure that you cleanup everything"**: after any stopped
   or timed-out run, check `ps` for its z3/java and kill the process group; run direct Silicon under `setsid` or GNU
   `timeout`. (An orchestrator watchdog kills orphaned provers; do not rely on it.)
4. **Builds** only through `flock build/m4.6/build.lock cmake --build build/cmake` (nothing builds while a suite run is
   going). **No test run on a build that a queued fix will replace:** the orchestrator says when a binary is frozen
   (`build/m4.6/s5/frozen/<name>/`). Pinned tools in your shell: `. build/env.sh`. The build sets EDG's
   `MACRO_INVOCATION_TREE_IN_IL` (Commit M): `scripts/bootstrap.sh` must have run after a checkout that crosses it
   (the harness refuses a stale `build/edg/edg-tree.stamp`).
5. **Reports:** write each report to `build/m4.6/s5/<role>-report-<k>.md` (k = 1, 2, ...) as well as handing it
   back (the harness may refuse a second hand-back: the file is what reaches the orchestrator). Lead with the
   outcome; mark every claim [R] (read in code or output you produced this session, with file:line or the command)
   or [I] (inferred). Keep the hand-back short (the outcome, decisions you need, the report's path).
6. **State file:** keep `build/m4.6/s5/<role>-state.md` current (what is done, what is in progress, the exact next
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
12. Scratch files go under `build/m4.6/s5/<your role>/`, never `/tmp` (the workstation's `/tmp` quota once stopped
    every agent's shell).
13. **Design before code** (invariant 6): an agent with a design phase writes its design file and waits for the
    orchestrator's go file (named in its briefing) before editing `src/`. The orchestrator writes the record text
    from the design.
