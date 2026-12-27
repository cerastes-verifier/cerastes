# Counsel, call 1: the checkpoint before Commit 3 (S15 session 2, Part G1)

Session: S15, session 2 (owner's request: base on m5b's Commit 1 `9e83b3fe0d`, beside the pin move's session 2, one shared full check). Plan: `$W/.claude/plans/s15-const-objects.md` (§2 row G1, §3 items 4, 6, 13, §4 "Session 2", §7, §8). State log: `$S/orchestrator-state.md`. `W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15`, `S=$W/build/s15/s2`. Never `cd`. You write nothing but your report `$S/counsel-report-1.md` (through Bash) and hand it back.

**What is committed:** `$W`'s working tree but for nothing: `src/` = snapshot g1a (`700c512348`), `scripts/` = snapshot gl1 (`30cb2fbf3f`) plus whatever Audit GL asked for, `tests/`, `doc/`, `internal/` (records 0017, 0041, 0075, 0076, 0078, `encoding.md`, `questions.md`). Part G2 lives apart in `$S/g2-wt` and is not in it.
**Evidence:** Audit G1 `$S/auditor-report-1.md`; Audit GL `$S/auditor-report-2.md`; edg-backend `$S/edg-backend-report-2.md`; il-analysts `$S/il-analyst-{v-report-2,l-report-1}.md`; lint `$S/lint-owner-report-1.md`; tests `$S/test-mutator-b-report-1.md`, `$S/t-f-g1.md`; static stages `$S/static-g1.log`; the lint suites' logs `$S/orch/test_lint_viper-gl1.log`, `$S/lint-owner/test_lint_mutate.log`.

**Questions**
1. Is anything the plan's §7 and §8 ask before a commit missing or claimed without evidence? (The full `check.sh` is the joint one at the session's end.)
2. Audit G1's should-fix 1 (exit 3, "a cerastes bug", for a correct program whose pointer may be one of two `const` scalars: `pick(&K, &L)` outside `main`) is NOT in Commit 3; it is being built with Part G2 (Commit 4) in the same lowering and read by Audit G. (a) Commit 3 as it is, the limit named in the record until Commit 4 (my recommendation: fail closed, a re-read of G1 is saved, both commits land in this session); (b) hold Commit 3 for it.
3. Record 0078 item 4's clarification ("Clarified in session 2", four bullets and a list of limits) and the amendments in 0017, 0041, 0075, 0076: do they say what the code does, and does one of them change the rule rather than clarify it (then it would be the owner's)?
4. The page text (`git -C $W diff -- doc`): is a sentence false or misleading for a user?
5. Audit GL's should-fix items S1 to S4 and notes N2, N4, N5 (all tightenings of the new lint or its tests; none lets a wrong program of cerastes's own pass: each needs a Viper text that no lowering writes): taken into Commit 4 with Part G2's lint, where Audit GL2 reads them (my recommendation), or fixed in Commit 3 with a re-read of their own?
Not asked: a new audit, wider scope.
