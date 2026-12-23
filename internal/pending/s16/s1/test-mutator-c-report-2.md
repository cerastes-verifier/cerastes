# test-mutator-c, S16 session 1, phase 2 (step 1 written; sweep prepared)

## Outcome
**STOP-class finding: the rule as filed (record 0075 item 9, "Amended in S16", C1 and C2) rejects CORRECT programs that verify today.** Fail closed, not unsound. il-analyst-c2 is coding that rule now.
[R] The record says "there the correct program verifies with both texts" (C1) and argues the same for C2. My T-C1 correct programs all had a callee that gives the share back; none had a correct KEEPER.
A function holds `reads(*p)` and does NOT promise it back; it lends to a callee that keeps the share. That is correct. base (own amount) verifies; the older text reports
`permission: f does not give back the share of the string literal / read-only array`:

| program (scratch keepok/) | predicate | base | pre668 (= the filed text for this lend) |
|---|---|---|---|
| kept_lit, c23 and c++20 | yes | verified | permission :33 |
| kept_ro (static const int K) | yes | verified | permission :35 |
| kept_beside_int (the shape of suite test heldgroup_lend_reads_char_keep_beside_int.c), c23 and c++20 | yes | verified | permission :35 |
| alias_kept (`if (p == q) keepr(p);`, C2), c23 and c++20 | no | verified | permission :17 |
| kept_*_nopred (C1 does not apply: stays on the own amount) | no | verified | exit 3 |

Why [I]: where the blocks may be one, the older text lends min(perm, share)/2, which includes the group's share and may exceed the function's own amount; the callee keeps it, so the group's give-back fails. The own amount lends at most half of the function's own.
[I] pre668 stands for the filed C1/C2 text here (il-analyst-c report 1 section 2.2: equal but for parentheses; the two binaries' Viper differs only in f's lend). Re-run on frozen/c1 at resume.

**Suggested fix (mine, [I], not tested as a rule):** add to both C1 and C2: the function's `ensures` has an unguarded `reads` cell atom on the same place, one for each such `requires` atom. Then the function has promised the share back, so a keeping callee is wrong
and the older text only changes the category. Every keeping twin of T-C1 and of my tests (p3, w8k shapes) has that `ensures`; the correct keepers do not and keep the own amount, which verified them. Edge to look at: two `reads(*p)` in requires and one in ensures.

## Tests written: $S/lane-c/tests/memory (18 files, writer write_tests.py, prereg.md; not added to git)
| positive (verified, native-ok) | twin under negative/ (error) | what it pins |
|---|---|---|
| heldgroup_pred_reads_cell_char_lit | _keep: permission @ L39 | C1, literal |
| heldgroup_pred_reads_cell_int_ro | _keep: permission @ L41 | C1, read-only global |
| heldgroup_pred_owns_cell_int_lit | _keep: permission @ L39 | own amount beside a predicate (older text = two errors, the multiset check fails) |
| heldgroup_alias_reads_char_lit (w8b) | _keep (w8k): permission @ L23 | C2 |
| heldgroup_alias_reads_int_ro | _keep: permission @ L25 | C2, read-only global |
| heldgroup_alias_or_cond | _wrong: check @ L24 | narrowness, `||` |
| heldgroup_alias_join | _wrong: check @ L26 | narrowness, after the join |
| heldgroup_pred_reads_kept_char_lit | _vacuity: check @ L38 | the correct keeper, C1: **the filed rule fails it** |
| heldgroup_alias_reads_kept_char_lit | _vacuity: check @ L21 | the correct keeper, C2: **the filed rule fails it** |

Both modes each. [R] --check-headers (lane-c): 11022 of 11022 ok. The first 14 files: accepted by the front end and lowered in both modes (no-Silicon hook on base); their positives pass the four native compiles; the four keeper files pass native too.
[R] No Silicon verdict run of the first 14 files. The four keeper files ran once, c23, on base (all as their headers) and pre668 (positives permission, vacuity twins check).
If the rule is changed as suggested, no header changes. If it stays as filed, the two kept positives are against the rule and need an orchestrator decision (they are correct programs).

## Narrowness shapes that do NOT discriminate [R, scratch index/; base and pre668 both verified]
- the index shape `if (p + i == q) { i = 2; get(p + i); }` (idx_range.c): the equality gives block equality, so the older text verifies it too. It can be written but pins nothing: **not made a test**.
- `if (p == q) get(s)` and `if (s == q) get(p)` (another parameter): both verify on both. Not made tests.
- a goto into the then-branch is rejected (decision 0012, `cerastes-unsupported_statement`), so the "no label" clause has no goto case; il-analyst-c2's self-test can pin it.

## Argument forms (p + 1, &s->a, a row, the local copy, a call in a loop, a static const char group)
Not written: waiting for il-analyst-c2's measurements (briefing step 1). At resume: one pair per form it keeps.

## Predicate sweep: prepared, not run ($S/test-mutator-c/sweep/)
- sweep_prep.py <detached tree>: appends a used predicate (names s16_sweep_*) to each heldgroup_* file and writes sweep-jobs.txt. Skips heldgroup_lend_strcpy_into_range_param_wrong.c and heldgroup_pred_* (already predicate units).
  On the lane's files today: **141 files, 564 runs** (both modes, base and lane): the box. A sample of 15 appended files was accepted by the front end with the predicate emitted.
- sweep_run.sh <tree> <base cerastes> <lane cerastes> <out> <parallel>: resumable, each run under timeout in its own process group (shellcheck ok).
- sweep_triage.py <tree> <out>: SAME / SAME-TEXT / IMPROVED / FINDING / STOP / MISSING; a Viper difference that is not a removed own-amount term is a FINDING. Its classes were checked on made-up outputs (8 of 8).
- Predicted [I]: under the filed rule heldgroup_lend_reads_char_keep_beside_int.c comes out FINDING (verified on base, permission on the lane).
- At resume needs: edg-backend's box lane for lane C (the lane's and the base binaries) and the lane's commit for the detached tree.

## Deviations, processes
Verifier runs this phase: about 50 Silicon runs, one at a time under lane-c.slot, plus no-Silicon hook runs. No file outside tests/memory/heldgroup_{pred,alias}_* written in the lane. No process of mine is running.
