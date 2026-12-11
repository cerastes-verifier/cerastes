# Audit E (M4.5f3 session 3): the EDG pin move and the interim refusal of ghost code, 30 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool** (the owner's Fable budget is nearly spent
this week; this audit runs on Opus by the owner's choice). Write nothing but your notes and probes under
`build/m4.5f3/s3/audit-e/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s3/auditor-report-1.md` (as well as handing it back). Machine share: at most 2 verifier
runs, none while a `run_tests.py` run is active (ask the orchestrator in your report if you need one). Stop every
process you start. Time box: 30 minutes of work; lead with the verdict.

**What you read:** the snapshot `refs/tmp/f3-s3-snap-e` (commit `b5fc164f`) (below) in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`, against its parent `99aa3ed7`:
`git -C /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit diff 99aa3ed7 b5fc164f -- src include tests third_party/edg internal/encoding.md`. The binaries built from
exactly that tree are in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit/build/` (`cerastes`, `cerastes-fe`, `cerastes-vir-selftest`; `. build/env.sh` there
points at them; `scripts/cerastes-fe.sh` and `build/cerastes verify <file>` work from `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`). The EDG source at the
new pin is `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit/third_party/edg` (the series' tip `f6ef17b29e` of the fork branch `cerastes-ghost`; the series is
documented in `internal/upstream/attribute-registration.md` §5.15 and was audited by Audits F to F4 last session,
`internal/pending/m4.5f3/s2/audits/auditor-report-2.md` to `-6.md`: do not re-audit the fork). Record 0074
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 13, 14, 18, 21. The plan's §5, "Part E".
The edg-backend's report `build/m4.5f3/s3/edg-backend-report-2.md` (the proofs: F4, the sweep's coverage).

**The question (the plan: "nothing spec-only is encoded"):** with this pin and this registration, can any spec-only
routine, variable or statement (anything written inside `[[cerastes::ghost(...)]]`, `CERASTES_GHOST`, `CERASTES_LEMMA`)
reach the encoder, or change what the encoder makes of real code, without the `ghost` refusal? Attack it with programs
(C23 and C++20): a lemma never called; a ghost local in an unreachable block, a loop body, a nested block, a `switch`
arm; a ghost assignment or call statement; a file-scope and a namespace-scope ghost variable; ghost code inside a
`pure` function's or a predicate's body, a getter, a contract's lambda (`forall`); ghost code inside a template, a class
member, a `constexpr` function (EDG should refuse these: confirm it is an error, not a silent drop); the attribute
written through another macro, through `_Pragma`, with `__attribute__` spellings, with the `[[cerastes::ghost]]` form
without an argument or with two; a ghost entity in a header the program includes (a system header and a user one).
Does the refusal run before any encoding on every path (the driver's `verify`, the walker, the regeneration hook), and
does a `ghost` error always end the run with no verdict? Does the pin move change anything for programs with no ghost
code (the F4 proof: read how it was run; spot-check it)? Is `ghost` among the protected macro names consistently (the
back end's `is_protected_macro_name`, the driver's `is_cerastes_name`)?

Lead with the verdict (blocking / should-fix / notes), mark each claim [R] (read in code or output you produced) or [I]
(inferred), and give each finding a program that shows it.

**Setup notes.** The audit worktree's `build/env.sh` points `CERASTES_INCLUDE_DIR` at the session worktree's
`include/` (the binaries compare the header's path; its `cerastes.h` equals the snapshot's while you work: no Part G
change touches it before Commit 4). `third_party/*`, `build/edg` and `build/tools` are symlinks to the session
worktree's. Part G is being built in the session worktree meanwhile: read source in the audit worktree only. A
`run_tests.py` pass over the 111 walker golden tests, `tests/edg-smoke` and the 7 `ghost_e_*.c` pins runs on the same
binaries now (`build/m4.5f3/s3/e/run-e.log` when done). The test-mutator's report on the pins:
`build/m4.5f3/s3/test-mutator-report-1.md` §1 to §3.
