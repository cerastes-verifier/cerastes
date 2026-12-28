# Audit C (Opus, 60 minutes): Step 0's comparison, half B of M5b "keep what was written", session b1

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written; S = W/build/m5b-keep-written/b1. You are the soundness-auditor, read-only: write your report to a scratch file or hand it back whole; I save it as `S/auditor-report-c.md`.

**What is judged.** The same cerastes sources (96b99e7772) built on EDG `9a224d16f2` (the pin) and on `27b2162025` (the fork's branch `cerastes-keep-written`, F = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork), compared by edg-backend-B:
its report `S/edg-backend-B-report-1.md`, `S/step0/` (every list), `S/step0/differences.md`, my summary `S/comparison.md`. Plan `.claude/plans/m5b-keep-written.md` §4 Step 0; record 0084.

**Questions.** (1) Does any must-fail test, or any of the 62 wrong programs of `internal/pending/m5b-keep-written/wrong-programs.md`, verify at the tip? (2) Does any rejection vanish or change its category or line without a named fork commit that explains it? (3) Does any verified or `error` test change its outcome or its Viper? (4) Is the comparison complete:
every test in every mode it declares, exit status and standard error of the verified runs too, both readings, the `golden` and `frontend-*` files; were the two binaries built from what they claim (hashes, READMEs, the EDG commit in each)? Take your own sample of at least 40 runs, chosen by you, and compare it with the lists. (5) Can the tip make a wrong program verify that the pin refuses:
look at each fork commit's effect on the *unchanged* encoder, above all 0035 (an expression is there where there was none), 0044 (an enumerator's use is no longer its definition), 0045 and the event with its operand positions (`pp_events.cpp` reads version 1's fields).

At most 2 verifier runs at a time, through `S/tools/memrun`; the no-prover hook where it answers the question. Two other sessions work on this machine. Verdict first, then the blocking list, then notes, each with its evidence.
