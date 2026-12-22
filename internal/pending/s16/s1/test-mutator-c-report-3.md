# test-mutator-c, S16 session 1, report 3: tests for conditions (T) and (H) (Commit R-D), before the second build

## Outcome
8 test files added in $S/lane-c/tests/memory (26 lane C files now; not added to git), pre-registered in prereg.md. No Silicon run of them. No header of the 18 earlier files changes.
[R] --check-headers (lane-c): 11030 of 11030 ok. [R] the 8 files are accepted and lowered in both modes (no-Silicon hook on frozen/base); the 4 positives pass the four native compiles.
[R] In the two holder pairs the callee's contract has the group's rows (getk: K's; get: the literal's), so (H) is really exercised.

| positive (verified, native-ok) | twin under negative/ (one error) | pins |
|---|---|---|
| heldgroup_pred_reads_kept_call_abort (n1) | _vacuity: check @ L45 | (T), C1: keeping callee, a holder's call, abort() |
| heldgroup_alias_reads_kept_loop_abort (n8) | _vacuity: check @ L37 | (T), C2: keeping callee, a loop reading q[0], abort() |
| heldgroup_pred_reads_cell_holder_callee | _wrong: check @ L40 (`v == 'z'`) | (H), C1 |
| heldgroup_alias_reads_holder_callee | _wrong: check @ L27 (`v == 2`) | (H), C2 |

One change from the brief: `if (p == K) return getk(p);` is **rejected** (`K == p` is M8, record 0075 item 11, `cerastes-unsupported_expression`). The test uses `const int *k = K; if (p == k) return getk(p);`. The advisor's Needs 1 wrote the same form: tell il-analyst-c3 if its probe is that one.

## What the keeping twins of the holder pairs report
[I] Not tests. With (H) failing the lend takes the own amount, f's Viper is the base's, and a keeping callee with f promising is the shape of T-C1's r3reads keep on the base: internal check beside `permission`, exit 3. No `expect:` can say that, so each twin is a wrong
value instead: one `check` error on a path through the lend. It also discriminates: with (H) dropped the older text fails the call itself (advisor Q4 why 2, by argument; il-analyst-c3 measures it), so the twin would report more than its one error.
The two keeping programs are in scratch keepholder/ (c1_keep.c, c2_keep.c) to run at resume and replace the [I].

## The 18 earlier files against (T) and (H) [R, read]
All meet both. In every one the lend is followed by no call and no loop (CERASTES_CHECK and return only; a check is not a call), and no lending callee names a literal or a read-only array. No rewrite.
The correct keepers (reads_kept) keep the own amount for want of the promise; the owns file is not a reads-cell site.

## Sweep expectations under the new rule (in prereg.md)
- IMPROVED: negative/heldgroup_alias_reads_char_lit_keep, negative/heldgroup_alias_reads_int_ro_keep (both modes).
- SAME-TEXT: lend_reads_cell_char_lit (+_wrong, _vacuity), lend_reads_cell_int_ro (+_wrong), lend_literal_local_and_param (+_wrong), alias_reads_char_lit, alias_reads_int_ro, alias_or_cond (+_wrong), alias_join (+_wrong).
- SAME: every other file, among them alias_literal_reads_char ((H)), the loop_reads pairs ((T)), control_reads_cell_int_lit (no group of the field), reads_char_keep_beside_int (no promise), the kept and holder files.
- FINDING / STOP / MISSING: none. The one FINDING I predicted for the filed rule (keep_beside_int) goes away with the promise.
The scripts are unchanged; the job list is generated from the tree, so the new files are in it (147 files, 588 runs, now; re-generated at resume).

## Not covered
No test of the other side of (T): a call followed by `return` inside a loop keeps the older text (il-analyst-c2 §3 found it the one loop shape that improves); no label/goto/switch case; finding 3 (a structure pointee under C2). Self-test cases are il-analyst-c3's.

## Processes
None of mine running. No git add.
