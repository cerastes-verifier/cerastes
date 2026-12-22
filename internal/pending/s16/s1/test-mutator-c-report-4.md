# test-mutator-c, S16 session 1, report 4: the runs on frozen/c2 and the predicate sweep

## Outcome
[R] No must-fail program verified, and no program that verifies on the base fails on c2.  Sweep: 294 pairs, IMPROVED 4, SAME-TEXT 30, SAME 260, FINDING 0, STOP 0, MISSING 0.
[R] Lane C's 26 test files on c2, both modes and native compiles: every one passes (156 passed, 0 failed, counting the corrected pair's rerun).

## The one correction (also Audit C's item)
heldgroup_alias_reads_kept_loop_abort.c failed its first c2 run in c++20 on an EDG warning alone (#550 "v" set but never used; c23 passed, verification reached Silicon).
The loop now reads `(void)q[0];` with no variable; same shape (keeping call, loop reading q[0], abort).  The positive's `expect:` is unchanged; the vacuity twin's line moved L37 -> L35, with the reason in both headers (question 160).
Reruns: positive 10 passed, twin 2 passed, both modes, no warning.  [R] The corrected positive still discriminates: frozen/base exit 0, frozen/c1 exit 3 (c23).

## The keeping holder probes (scratch, no tests): measured, replacing report 3's [I]
| probe | c2 and base, c23 and c++20 |
|---|---|
| c1_keep (the callee reads a literal and keeps) | exit 3: internal check :31 + permission :34 |
| c2_keep (the callee reads K and keeps, under `p == k`) | exit 3: internal check :16 only (predicted internal + permission) |
The same on base and c2 ((H): the own amount).  So a value-check twin is the right choice for these two pairs.

## Predicate sweep (tree: snapshot 3dedd2fc + appended predicate; 147 files, both modes, base and c2; run here)
- IMPROVED, as predicted: negative/heldgroup_alias_reads_char_lit_keep and ..._int_ro_keep, both modes (base: internal check, exit 3; c2: one permission).
- SAME-TEXT (same outcome, the lend reads the older text): alias_join(+_wrong), alias_or_cond(+_wrong), alias_reads_char_lit, alias_reads_int_ro, lend_literal_local_and_param(+_wrong),
  lend_reads_cell_char_lit(+_wrong,_vacuity), lend_reads_cell_int_ro(+_wrong), and TWO I HAD NOT PREDICTED: negative/heldgroup_lend_alias_literal_callee_writes and ..._reads_cell_int_ro_callee_writes.
  I had read `put` as requiring `owns`; it requires `reads`, so these are C1 sites by the rule.  Outcome unchanged (the callee's own write error).
- SAME: the rest (every holder, kept, loop and owns file among them).
- "lane!=header": none.  Nothing with a text difference other than a removed own-amount term.
Results: $S/test-mutator-c/sweep/{triage.txt, out/, worker1.log, worker2.log, jobs-ordered.txt}.

## Runs, processes, deviations
- One worker under lane-c.slot, a second under edg.slot after your message.  The second worker's last job then waited 19 min on edg.slot (another holder); I killed my worker and its waiting flock (exit 143, mine),
  removed the claim and ran that job under lane-c.slot.  No other process touched.
- The detached checkout is removed (git worktree remove --force: it held only the appended predicates).
- About 660 verifier runs in all this phase, never more than two of mine at once.  None of mine running.  No git add.
