# Audit G (M4.5f3 session 3): ghost locals, ghost assignments, item 17 (one full round, 90 minutes)

You are the soundness-auditor (read-only). **Never call the `advisor` tool** (the owner's Fable budget is nearly spent
this week; this audit runs on Opus by the owner's choice). Write nothing but your notes and probes under
`build/m4.5f3/s3/audit-g/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s3/auditor-report-2.md` (as well as handing it back). Machine share: at most 4 verifier
runs, and none while a `run_tests.py` or `viper_mutate.py` run is active (the orchestrator tells you in this briefing's
last line whether one is). Batches only through `xargs -P`. Stop every process you start. Time box: 90 minutes; lead
with the verdict.

**What you read:** the snapshot `refs/tmp/f3-s3-snap-g1` (commit `e5bc352e`) in the audit worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit` (checked out there), against Commit 4
`6cbd327f`: `git -C <audit worktree> diff 6cbd327f e5bc352e -- src tests internal/encoding.md scripts/test_run_tests.py`. The
binaries built from exactly that tree are in the audit worktree's `build/` (`. build/env.sh` there; `build/cerastes
verify <file> [--keep-vpr]` works from it). Record 0074 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`)
items 13 to 18 (what Part G builds: items 13 (b), 15, 17 and item 18's sweep both ways), 19 (the lint) and 1 to 6
(the sequence surface a ghost value uses). The plan's §1 and §5 ("Part G"). The design and reports:
`build/m4.5f3/s3/il-analyst/g-vir-form.md` (the VIR form, `check.cpp`'s rules G1 to G10, the lowering, G6 = item 17's
held row), `il-analyst-report-2.md`, `edg-backend-g-report-1.md` and `-2.md` (the reader, the sweeps, the proofs),
`lint-owner-report-*.md`, `test-mutator-g-report-*.md` (the first run and its corrections). Audit E's report
`auditor-report-1.md` (its SF1, SF2 and N4 were handed to Part G: check them).

**The question:** can a program with ghost code verify when the program another compiler builds (every ghost
attribute erased) can fail, or can ghost code change what cerastes makes of real code? Attack record 0074 item 18's
condition (i) with programs, in C23 and C++20: a ghost value reaching code through an initializer, a condition, an
argument, an address, a macro, `sizeof`/`typeof`/`decltype`, a default argument, a `case`; a ghost statement with an
effect on memory, a real local, a parameter or a global (`=`, `++`, compound assignment, a call, `malloc`, `new`,
`throw`, a statement expression); a ghost name that shadows or is shadowed by a real one, in both orders, in nested
blocks and in a loop; a real call, `++` or allocation inside `G`. **Loops:** a ghost assignment that a loop's havoc
misses (inside a nested loop, a `switch` in a loop, after a `continue`/`break`, in a `do` loop); the automatic range or
`sq_in` invariant of a ghost local (vacuity, wrong bounds). **Jumps:** a `goto`/`switch`/`break` that skips a ghost
local's initializer and then reads it. **Item 17:** a getter in a `check` or a ghost value over an instance not held,
held only on one path, folded or unfolded between, freed, or of another predicate; the held row against Viper's own
check of the getter's precondition. **The sweeps:** every placed ghost entity is one the reader accepted or is refused
(a header function, a `static inline` in a system header, a function never called, a member function, a lambda); the
post-encoder sweep stops the run before Silicon; the reverse sweep. **The narrowings:** a ghost local of a type the
record refuses (bool, enum, pointer, array, qualified, struct, bit-precise) and inside `cerastes_forall`, each refused.
**The lint** (Audit AL-style, within the box): hand-written Viper that passes the new rules while holding a `Seq[Int]`
local, an assignment or an `sq_in` invariant the encoder never writes. **Tests:** does each new must-fail test fail for
the one cause it names; does each refusal of the record have its pin; were any `expect:` corrections of the first run
(question 160) made where the build, not the record, decided?

Lead with the verdict (blocking / should-fix / notes), mark each claim [R] (read in code or output you produced) or [I]
(inferred), and give each finding a program that shows it.

**Scope note:** the lint is NOT in this snapshot (the lint-owner is still finishing it); its rules get their own scoped
read (Audit GL) afterwards, so skip the lint paragraph above. The frozen build is `g1` (cerastes e963c6bd1de5,
cerastes-fe 82e383db91cf, cerastes-vir-selftest 701fa2bc1a32), copied into the audit worktree's `build/`. The first
run's results: `build/m4.5f3/s3/test-mutator-g-report-1.md` (432 + 43 passed after the question-160 corrections it
lists). `include/cerastes.h` is unchanged since Commit 4. **No `run_tests.py` or `viper_mutate.py` run is active now;
none will start until your report is in** (the lint-owner's `lint_viper.py` runs start one `java` each).
