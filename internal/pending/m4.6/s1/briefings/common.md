# M4.6 session 1: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). Worktree (run every command from
it, absolute paths): `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, branch `m4.6`, base commit
`b646f329`. Session directory: `build/m4.6/s1`. The approved plan: `.claude/plans/m4-6-chars-and-strings.md` (read
§1, §2 and the section of your part). Record 0075 (`internal/decisions/0075-chars-and-strings.md`, filed by the
orchestrator once the probes P93 and the spikes S61 are in) is the rule text and wins over the plan; until it is
filed, the plan's §2 is the rule text.

The row (M4.6, "Chars and strings", eight sessions, likely nine): **string atoms** `cerastes_string(s)` and
`cerastes_owns_string(s)` over a zero-terminated buffer of unknown length (a range whose length the encoder supplies
at each call), the term `cerastes_strlen(s)`; **string literals** and `const` arrays as read-only static storage;
**vlibc's `<string.h>`** (six contracts with verified bodies: `strlen`, `memcpy`, `memcmp`, `strcmp`, `strcpy`,
`memset`); heap `char` buffers; `main(argc, argv)` as the entry; the VeriFast ports `strlen.c`, `memcpy.c`,
`memcmp.c`; the tutorial chapter "Strings". **Session 1:** Step 0 (build, baseline, probes P93, spikes S61, the
Flips' lists), record 0075 filed, Commit R (every text that names M4.6 for a form this row does not build names its
real home: string-only), Part A (characters: plain `char`, `signed char`, `unsigned char` arrays, ranges, pointer
arithmetic and quantifiers pinned by tests; `size_t` counts pinned; an array initialized from a string literal).

A wrong program reported as verified is the worst outcome this project has: every rule is **positive
identification** (accept exactly the shapes named; anything else is refused with a diagnostic or is an internal
error), never "everything but". A form the work turns up that §1 of the plan does not list is refused at its C line,
pinned, with home M8 or S15, and reported to the orchestrator as a deviation; it is not built.

Rules (the plan's §7 and the handoff's §4):
1. **Never call the `advisor` tool.** A question goes to the orchestrator in your report (or a message), with the
   facts and what you would do; go on with whatever it does not block.
2. **Only edit the files your briefing assigns you.** `src/`, `tests/`, `scripts/`, `doc/` each have one owner. Never
   edit anything under `third_party/`. **Never write in the vlibc clone** `/home/mborland/Documents/cerastes/vlibc`
   (a side session owns its branch `m4.6-string` until Part V; read it only with `git -C <clone> show
   m4.6-string:<path>`). Never commit, never push: the orchestrator commits. Never edit an `expect:` line of an
   existing test (invariant 1); a golden file is an expectation too. A retired test is deleted in the working tree
   (`rm`), never `git rm`. A change to an existing test's verdict, an existing program's Viper or map, or a
   self-test case's verdict outside the plan's Flips (§1: F1 to F5) is a STOP: report it, change nothing.
3. **Machine limit: at most 12 concurrent verifier runs in all** (a `cerastes verify`, a Silicon `java`, a
   `run_tests.py` or `viper_mutate.py` worker each count; the workstation was OOM-killed once: 16 cores, 29 GB). Your
   share is in your briefing. Batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`; never a bare `&` loop.
   **One `run_tests.py` runner at a time in the session:** ask the orchestrator before you start one. No-Silicon
   probes go through the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`
   does); `CERASTES_JAVA=/bin/false` is ignored by the driver. A mutation lane keeps its Viper in a private
   `--vpr-dir`. `scripts/lint_viper.py` starts its own `java` (the token check): it may run beside a few verifier runs.
4. **Builds** only through `flock build/m4.6/build.lock cmake --build build/cmake` (never in the main checkout;
   nothing builds while a suite run is going). **No test run on a build that a queued fix will replace:** the
   orchestrator says when a binary is frozen (`build/m4.6/s1/frozen/<name>/`). Pinned tools in your shell:
   `. build/env.sh` (exists once the edg-backend's bootstrap is done).
5. **Reports:** write each report to `build/m4.6/s1/<role>-report-<k>.md` (k = 1, 2, ...) as well as handing it
   back (the harness may refuse a second hand-back: the file is what reaches the orchestrator). Lead with the
   outcome; mark every claim [R] (read in code or output you produced this session, with file:line or the command)
   or [I] (inferred).
6. **State file:** keep `build/m4.6/s1/<role>-state.md` current (what is done, what is in progress, the exact next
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
12. Scratch files go under `build/m4.6/s1/<your role>/`, never `/tmp` (the workstation's `/tmp` quota once stopped
    every agent's shell).
