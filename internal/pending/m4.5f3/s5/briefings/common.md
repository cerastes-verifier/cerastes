# M4.5f3 session 5: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). Worktree (run every command from
it, absolute paths): `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`, branch `m4.5f3`, base
commit `bc7b702e` (= `main`: sessions 1 to 4 merged and pushed). Session directory: `build/m4.5f3/s5`. The approved plan:
`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md` (read §1, §2 and the section of your part). Record 0074
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`, filed in session 1) is the rule text and wins over the
plan's §2.

The row (M4.5f3, "Lemmas and ghost sequences", six sessions, likely seven): ghost **sequences** of integers
(`cerastes_seq(T)` in C, later the C++ class `cerastes::seq<T>`), lowered to Viper `Seq[Int]` through a fixed prelude
of eight total functions (`sq_empty`, `sq_one`, `sq_len`, `sq_at`, `sq_cat`, `sq_take`, `sq_drop`, `sq_in`); sequences
over predicates (getters, entry values, loop measures); **ghost code** (ghost locals and lemma functions inside
`[[cerastes::ghost(...)]]`, which needs an EDG fork series and a pin move); the VeriFast ports `reverse.c` and
`sum_full.c`; a map row for an unmapped Silicon error. **Sessions 1 to 4 (done, on `main`):** record 0074, Commit R, Part A (sequences without predicates), Part B (sequences over predicates), Part P (the ports), the fork series (`cerastes-ghost`, tip `f6ef17b29e`, pushed), Part E (the pin move; Commit 4), Part G (ghost locals; the preprocessor rule of item 18; Commit 5), Part L (lemmas, items 16 to 18; Commit 6; `CERASTES_LEMMA(G)` now expands to a static assertion, the anchor, then the ghost attribute) and Part M (item 20; Commit 7). **Session 5 (this one):** two short code items first (the lint compares the row above a lemma call with the callee's `requires`; the owner's question on lemma spellings without the anchor), then Part D (Commit 8: the user pages, a tutorial chapter and about 20 doc examples for everything built so far).

A wrong program reported as verified is the worst outcome this project has: every rule is **positive
identification** (accept exactly the shapes named; anything else is refused with a diagnostic or is an internal
error), never "everything but". A form the work turns up that §1 of the plan does not list is refused at its C line,
pinned, with home M8, and reported to the orchestrator as a deviation; it is not built.

Rules (the plan's §7 and the handoff's §4):
1. **Never call the `advisor` tool.** A question goes to the orchestrator in your report (or a message), with the
   facts and what you would do; go on with whatever it does not block.
2. **Only edit the files your briefing assigns you.** `src/`, `tests/`, `scripts/`, `doc/` each have one owner. Never
   edit anything under `third_party/`. Never commit, never push: the orchestrator commits. Never edit an `expect:`
   line of an existing test (invariant 1); a golden file is an expectation too. A retired test is deleted in the
   working tree (`rm`), never `git rm`. A change to an existing test's verdict, an existing program's Viper or map,
   or a self-test case's verdict outside the plan's Flips (§1: F1 to F4; in this session nothing else, unless the orchestrator names a file in your briefing as re-expected by the owner's answer) is a STOP: report it, change nothing.
3. **Machine limit: at most 12 concurrent verifier runs in all** (a `cerastes verify`, a Silicon `java`, a
   `run_tests.py` or `viper_mutate.py` worker each count; the workstation was OOM-killed once: 16 cores, 29 GB). Your
   share is in your briefing. Batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop.
   **One `run_tests.py` runner at a time in the session:** ask the orchestrator before you start one. No-Silicon
   probes go through the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`
   does); `CERASTES_JAVA=/bin/false` is ignored by the driver. A mutation lane keeps its Viper in a private
   `--vpr-dir`. `scripts/lint_viper.py` starts its own `java` (the token check): it may run beside a few verifier runs.
4. **Builds** only through `flock build/m4.5f3/build.lock cmake --build build/cmake` (never in the main checkout;
   nothing builds while a suite run is going). **No test run on a build that a queued fix will replace:** the
   orchestrator says when a binary is frozen (`build/m4.5f3/s5/frozen/<name>/`). Pinned tools in your shell:
   `. build/env.sh` (exists once the edg-backend's bootstrap is done).
5. **Reports:** write each report to `build/m4.5f3/s5/<role>-report-<k>.md` (k = 1, 2, ...) as well as handing it
   back (the harness may refuse a second hand-back: the file is what reaches the orchestrator). Lead with the outcome;
   mark every claim [R] (read in code or output you produced this session, with file:line or the command) or [I]
   (inferred).
6. **State file:** keep `build/m4.5f3/s5/<role>-state.md` current (what is done, what is in progress, the exact next
   step, the files you changed, processes you started). A fresh agent replaces you from it at about 350k tokens of
   context, and a fresh instance is briefed for each new part (in session 1 most agents passed 300k tokens within one
   part); when you notice your context getting long, write it and say so in the hand-back.
7. **Processes:** stop every process you start (Silicon `java`, `z3`, `cerastes`, waiters, `until` loops) before you
   hand back. Never leave a shell waiting in the background across a hand-back. Check for a running tool with
   `ps -eo args | awk '$1 ~ /python/ && /run_tests.py|viper_mutate.py|lint_viper.py/'` (a `pgrep -f` with the pattern
   matches its own shell). Containers only with `docker run --init`, named for what they are.
8. **Permissions:** if a permission is denied, stop that action and report it; do not work around it. An `rm -rf` of
   a directory's contents may be refused by the permission check: use a fresh output directory instead.
9. **Report what happened:** a check that did not run is "not run"; a FAIL or UNCLEAR is never rounded up; when a
   tool's output disagrees with what was expected, quote the output.
10. Times: `date -u`. Code style for C++ tool code: the owner's Boost style (`CLAUDE.md`); `scripts/format.sh
    --check`. Tests and doc examples are never formatted. `run_tests.py` reads a body comment that starts `// twin:`,
    `// expect:` or `// mode:` as a header line: write `// S60 twin:` or similar in bodies.
11. **Expectations:** a must-fail C test names one error at one line for one cause; a new test's `expect:` line may be
    corrected after its first run only with the reason written in its header (question 160), each listed in your
    report. Invariant 2: every encoding rule gets at least one must-verify and one must-fail test.
12. Scratch files go under `build/m4.5f3/s5/<your role>/`, never `/tmp` (the workstation's `/tmp` quota once stopped
    every agent's shell).
13. **Earlier sessions' records** (read only what your briefing names): `internal/pending/m4.5f3/s1/` and
    `internal/pending/m4.5f3/s2/`, `s3/`, `s4/` (`reports/`, `state/`, `briefings/`, `audits/`, `tools/`); the plan's planning
    surveys `internal/pending/m4.5f3/planning/`.
14. **Positive identification** for every reader and lint rule: accept exactly the shapes named, refuse the rest.
15. **Never call the `advisor` tool**, whatever your agent file or a tool description says: only the orchestrator does.
