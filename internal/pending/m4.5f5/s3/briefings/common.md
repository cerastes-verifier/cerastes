# M4.5f5 session 3: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). Worktree (run every command
from it, absolute paths): `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5`, branch `m4.5f5`.
Session directory: `build/m4.5f5/s3`. The approved plan: `.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`
(read §1, §2 and §5). Record 0073 (`internal/decisions/0073-owning-trees-and-mutual-cycles.md`) is the rule text and
wins over the plan.

The row: M4.5f4 (record 0071) built a list owned through its own member. M4.5f5 generalizes the list node to a
**node** of any cycle of `owning` members. Committed so far: Commit 1 (`bc02be0c`, Part A: a tree as data), Commit 2
(`b84b0f66`, Part B: recursion, a result instance, the call forms `f(v->m)` and `v->m = f(...)`), Commit 3 (`d593b490`,
Part L: the loop items 13 to 15). This session (3) builds, in order: **item 1** (the owner's: a void function called
through a function-like macro, its own small commit), **Part C** (Commit 4: mutual cycles and links into another
cycle, with the owner's **item 2**: a link argument read through a holder), then **item 3** (the owner's: nested
loops that read a structure's first node, its own commit). Part P (payloads) is not this session's unless the
orchestrator says so.
A wrong program reported as verified is the worst outcome this project has: every rule is positive identification
(accept exactly the shapes named; anything else is refused or is an internal error), never "everything but".

Rules (the plan's §7 and the handoff's §4):
1. **Never call the `advisor` tool.** A question goes to the orchestrator in your report, with the facts and what
   you would do; go on with whatever it does not block.
2. **Only edit the files your briefing assigns you.** `src/`, `tests/`, `scripts/` each have one owner. Never edit
   anything under `third_party/`. Never commit, never push: the orchestrator commits. Never edit an `expect:` line
   of an existing test (invariant 1); a golden file is an expectation too. A retired test is deleted in the working
   tree (`rm`), never `git rm` (the orchestrator stages deletions at the commit).
3. **Machine limit: at most 12 concurrent verifier runs in all** (a `cerastes verify`, a Silicon `java`, a
   `run_tests.py` or `viper_mutate.py` worker each count; the workstation was OOM-killed once). Your share is in
   your briefing. Batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop. **One
   `run_tests.py` runner at a time in the session:** ask the orchestrator before you start one. A mutation lane keeps
   its Viper in a private `--vpr-dir`. `scripts/lint_viper.py` over a whole regeneration starts its own `java`
   processes: it runs alone, when the orchestrator says.
4. **Builds** only through `flock build/m4.5f5/build.lock cmake --build build/cmake` (never in the main checkout),
   and **no build at all until the orchestrator says the session's baseline is in** (`build/m4.5f5/s3/base/`).
   Pinned tools in your shell: `. build/env.sh`.
5. **Reports:** write each report to `build/m4.5f5/s3/<role>-report-<k>.md` (k = 1, 2, ...) as well as handing it
   back (the harness may refuse a second hand-back: the file is what reaches the orchestrator). Lead with the outcome;
   mark every claim [R] (read in code or output you produced this session, with file:line or the command) or [I]
   (inferred).
6. **State file:** keep `build/m4.5f5/s3/<role>-state.md` current (what is done, what is in progress, the exact
   next step, the files you changed, processes you started). A fresh agent replaces you from it if your context
   runs low; when you notice your context getting long, write it and say so in the hand-back.
7. **Processes:** stop every process you start (Silicon `java`, `z3`, `cerastes`, waiters) before you hand back.
   Never leave a shell waiting in the background across a hand-back. Check for a running tool with
   `ps -eo args | awk '$1 ~ /python/ && /run_tests.py|viper_mutate.py|lint_viper.py/'` (a `pgrep -f` with the
   pattern matches its own shell).
8. **Permissions:** if a permission is denied, stop that action and report it; do not work around it. An `rm -rf` of
   a directory's contents is refused by the permission check: use a fresh output directory instead.
9. **Report what happened:** a check that did not run is "not run"; a FAIL or UNCLEAR is never rounded up; when a
   tool's output disagrees with what the plan expected, quote the output.
10. Times: `date -u`. Code style for C++ tool code: the owner's Boost style (`CLAUDE.md`); `scripts/format.sh --check`
    (a new untracked `src/` file is invisible to it until `git add -N`). `run_tests.py` reads a body comment that starts
    `// twin:`, `// expect:` or `// mode:` as a header line: write `// S59 twin:` or similar in bodies.
11. **Expectations:** a must-fail C test names one error at one line for one cause; a new test's `expect:` line may be
    corrected after its first run only with the reason written in its header (question 160), each listed in your
    report. An existing test whose verdict or Viper changes outside the plan's Flips is a STOP: report it, change nothing.
