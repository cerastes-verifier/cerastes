# test-mutator-A, part 1: `wrong-programs.md`

Read first: `S/briefings/common.md`; the plan "Inventory" in "What the planning found", §1 D5, §2 C, §3 "test-mutator-A" and T-W, §4 Commit 2's sentence on the 62 programs; `P/inventory-wrong-programs.md`; `W/internal/decisions/0020-side-effects-and-sequencing.md` from its "Amendment (2026-12-26" on.

**Write `W/internal/pending/m5b-keep-written/wrong-programs.md`** (this one document you may write in W): the 62 wrong programs as one table of 62 rows, in the inventory's order: a stable row number and name; the report it comes from; the program's file (path relative to `P/wrong/` or `W/internal/pending/...`, checked to exist, and its function where a file holds several);
language and mode; what the front end says, what the compilers say (g++ 16, clang 21), one line on the cause; its state today: refused by which rule and message (question number), pinned by which test under `W/tests/` (checked to exist: 17 are expected to have one of their own, 12 more a sibling, 33 none), or verified; and the rule of §2 C, or today's rule, that is expected to refuse it once half B is built (C1 an unexplained constant; a visible call; 1615; C6 `noexcept` of the library; C3's template arguments with record 0024 item 6; ...).
A head of at most 25 lines says what the list is for (every row is a must-fail test at the end of half B), the counts and how they were checked. The numbers must add up to the plan's (62; 17, 12, 33): where they do not, say so and list the rows in question.

**Check the state by running, not by copying:** each program through the frozen verifier's refusal path without a prover: `S/pin/cerastes verify <file> --cerastes_verify_selftest=silicon_timeout` is the no-Silicon hook (see how `W/scripts/regen_vpr.py` calls it, with which options and environment; the binary's paths are baked in, and reading `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/env.sh` for its environment is allowed). A program that is encoded gets as far as Silicon there (that is "verifies today or would be proved": say "accepted"), a refused one names its rule.
Compile and run the short programs with g++ 16 and clang 21 only where the inventory's claim about the value has no evidence.

A row whose program nothing in §2 C and no rule of today would refuse once its expression is kept: at the top of your report, with your reading of why. Report `S/test-mutator-A-report-1.md`.
Part 2 comes later (the fork's tests for the field and the event); you will be resumed for it.
