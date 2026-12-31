# test-mutator-7, report 2: the run on b3

Outcome: all 80 new or changed files give their expected lines on b3 in both modes. No must-fail twin verifies. One pre-existing internal error found (below).
Run: `tm7/rtt.py S/b3-wt/build/env.sh tm7/times.tsv -j 2 --vpr-dir build/s19/s2/tm7/vpr $(cat tm7/files.txt)` under `tools/memrun`, this workstation, load 25 to 34. First run 230 passed, 6 failed (3 files, my or the drafts' sources); after the changes below the 3 files pass (tm7/run2.log, run3.log). native-ok: clang 36, GCC 36.

## Pre-existing internal error (not Part B)
A callee that keeps the lent range, at a call that also lends the address of a local, ends in exit 3 ("internal check: Silicon's own check of the precondition of `blk_adv`", liveness cell of the range's block) instead of `permission`. Same on base 6a648313a2, a2 and b3, with and without a string literal. Fail closed. Probes: tm7/probe/kept_nolit.c, kept_lit.c, keptA.c.
    void blk_adv(const char **o_s, const char *s0, unsigned long n0)
        REQUIRES(owns(*o_s) && reads_range(s0, n0))  ENSURES(owns(*o_s) && *o_s == s0 + n0);
    const char *adv(const char *s, unsigned long n)  REQUIRES(reads_range(s, n))  ENSURES(res, reads_range(s, n) && res == s + n)
    { const char *t = s; blk_adv(&t, s, n); return t; }
In b3 the failing caller's Viper still writes the minimum out after inhaled lm__ variables, where the right program's has named steps.

## Changes after the first run (no expect line's category or line changed)
- negative/call_lend_range_local_literal_kept.c: the range-keeping callee hit the error above. Now the callee keeps the local's cell and gives the range back (`ENSURES(reads_range(s0, n0))`): `permission` L17, one error. Base gives exit 3 on this one too; b3 reports it. Pins line reworded.
- negative/forall_reject_pointer_reads_opened.c: two `set_but_not_used` warnings (mine); `[[maybe_unused]] int k = s[0].v;` on the declarations' lines.
- negative/forall_or_right_check_dangling.c (session 1's draft): warning on `p`; `[[maybe_unused]]` on L19.
Originals: tm7/{kept,reads,dangling}.orig.

## Failing Viper row of my new twins (c23, tm7/rows/)
| twin | row |
|---|---|
| forall_pointer_elements_positions_null | L222 the loop invariant with the quantifier (entry) |
| forall_pointer_elements_positions_null_caller | L130 the call's `requires` assert `!(c > 0) ==> forall` |
| call_lend_range_local_literal_kept | L142 `perm(v_t__2.v_ptr_schar) > none` (the read of `t` at return) |
| call_lend_range_local_literal_written | L130 the call's range permission of the value field |
| call_lend_held_result_literal_twice | L145 `perm(v_p__0.v_int) == write` at the second call |
Rows of the drafts' twins: session 1's test-mutator-4 report (b1; not read again).

## What a mutation run would leave alive (by reading; viper_mutate.py not run)
- The drafts: as in session 1's report.
- The refusal files add no Viper.
- The two-places twins hold the range's permission row, the cell's whole-permission row and the read after the call. They do not exercise the `none < amount` / `amount < write` rows of the named amounts, the separation rows (two distinct blocks) or the liveness-share rows of the call; whether older Part A tests hold those I did not check.

## Seconds per file (refusals 0.1 s; longest 16.9 s; none needs tests/long/)
| file | expected | c23 s | c++20 s |
|---|---|---|---|
| negative/pred_loop_reject_instance_do_while.c | rejected call_in_annotation @ L74 | 0.1 | 0.2 |
| doc:annotations/forall_positions.c | verified; native-ok | 5.6 | 5.6 |
| call_lend_held_result_literal.c | verified; native-ok | 5.0 | 5.5 |
| call_lend_range_local_literal.c | verified; native-ok | 6.6 | 6.5 |
| do_while_pure_read.c | verified; native-ok | 5.2 | 4.7 |
| forall_and_under_or.c | verified; native-ok | 7.2 | 6.2 |
| forall_arm_check.c | verified; native-ok | 4.9 | 5.2 |
| forall_arm_invariant.c | verified; native-ok | 6.8 | 5.7 |
| forall_call_argument.c | verified; native-ok | 7.4 | 7.0 |
| forall_call_member_argument.c | verified; native-ok | 16.9 | 16.4 |
| forall_do_while.c | verified; native-ok | 6.0 | 4.9 |
| forall_guard_reads.c | verified; native-ok | 5.2 | 5.7 |
| forall_left_of_or.c | verified; native-ok | 5.7 | 5.7 |
| forall_left_of_or_pure.c | verified; native-ok | 4.3 | 4.3 |
| forall_or_right_check.c | verified; native-ok | 5.0 | 5.5 |
| forall_or_right_invariant.c | verified; native-ok | 7.4 | 7.6 |
| forall_pointer_elements_positions.c | verified; native-ok | 7.9 | 7.7 |
| forall_pure_first_loop.c | verified; native-ok | 14.3 | 11.8 |
| forall_pure_first_way.c | verified; native-ok | 7.6 | 6.6 |
| negative/call_lend_held_result_literal_twice.c | error permission @ L24 | 7.3 | 7.4 |
| negative/call_lend_range_local_literal_kept.c | error permission @ L17 | 7.2 | 7.5 |
| negative/call_lend_range_local_literal_written.c | error permission @ L16 | 6.5 | 6.3 |
| negative/do_while_pure_read_dangling.c | error lifetime @ L25 | 6.0 | 7.0 |
| negative/forall_and_under_or_check.c | error check @ L19; error out-of-bounds @ L19 | 11.7 | 8.6 |
| negative/forall_and_under_or_do_while.c | error invariant-entry @ L48; error out-of-bounds @ L48 | 12.7 | 8.8 |
| negative/forall_and_under_or_invariant.c | error invariant-entry @ L32; error out-of-bounds @ L32 | 12.1 | 9.3 |
| negative/forall_arm_check_false.c | error check @ L18 | 8.2 | 6.6 |
| negative/forall_arm_check_guard.c | error check @ L29 | 7.9 | 6.7 |
| negative/forall_arm_check_past.c | error out-of-bounds @ L18 | 7.8 | 7.7 |
| negative/forall_arm_invariant_false.c | error invariant-preserved @ L19 | 7.2 | 7.8 |
| negative/forall_arm_invariant_past.c | error out-of-bounds @ L20; error permission @ L20 | 8.2 | 6.7 |
| negative/forall_call_argument_negative_element.c | error precondition @ L33 | 8.5 | 9.8 |
| negative/forall_call_argument_past.c | error permission @ L40 | 8.9 | 9.3 |
| negative/forall_call_member_argument_negative.c | error precondition @ L36 | 16.6 | 15.4 |
| negative/forall_do_while_false.c | error invariant-entry @ L18 | 8.6 | 8.2 |
| negative/forall_do_while_guard.c | error invariant-entry @ L29 | 9.2 | 8.7 |
| negative/forall_do_while_past.c | error permission @ L18 | 8.5 | 8.3 |
| negative/forall_guard_reads_range.c | error permission @ L18 | 10.7 | 9.4 |
| negative/forall_guard_reads_unframed.c | error permission @ L18 | 8.8 | 8.3 |
| negative/forall_left_of_or_caller.c | error precondition @ L25 | 11.2 | 10.8 |
| negative/forall_left_of_or_invariant_false.c | error invariant-preserved @ L43 | 12.9 | 11.1 |
| negative/forall_left_of_or_pure_wrong.c | error postcondition @ L18 | 7.9 | 8.2 |
| negative/forall_left_of_or_right_row.c | error division-by-zero @ L33 | 11.6 | 10.3 |
| negative/forall_left_of_or_unframed.c | error out-of-bounds @ L33 | 11.4 | 11.4 |
| negative/forall_or_right_check_dangling.c | error lifetime @ L24 | 9.2 | 6.2 |
| negative/forall_or_right_check_false.c | error check @ L18 | 10.9 | 9.6 |
| negative/forall_or_right_check_guard.c | error check @ L29 | 11.3 | 9.9 |
| negative/forall_or_right_check_past.c | error out-of-bounds @ L18 | 11.2 | 9.1 |
| negative/forall_or_right_check_uninit.c | error uninitialized @ L22 | 9.8 | 8.6 |
| negative/forall_or_right_invariant_false.c | error invariant-preserved @ L19 | 10.6 | 10.9 |
| negative/forall_or_right_invariant_missed.c | error invariant-preserved @ L35 | 10.9 | 11.5 |
| negative/forall_or_right_invariant_past.c | error out-of-bounds @ L20; error permission @ L20 | 12.2 | 10.8 |
| negative/forall_pointer_elements_positions_null.c | error invariant-entry @ L37 | 11.5 | 10.1 |
| negative/forall_pointer_elements_positions_null_caller.c | error precondition @ L26 | 12.0 | 10.1 |
| negative/forall_pure_first_loop_wrong.c | error precondition @ L27 | 16.3 | 15.1 |
| negative/forall_pure_first_way_wrong.c | error check @ L21 | 12.8 | 11.8 |
| negative/forall_reject_cast_or.c | rejected unsupported_annotation @ L17 | 0.1 | 0.2 |
| negative/forall_reject_condition_check.c | rejected unsupported_annotation @ L17 | 0.1 | 0.2 |
| negative/forall_reject_condition_invariant.c | rejected unsupported_annotation @ L18 | 0.1 | 0.1 |
| negative/forall_reject_do_while_member_and_load.c | rejected unsupported_expression @ L28; rejected unsupported_annotation @ L39 | 0.1 | 0.1 |
| negative/forall_reject_do_while_unindexed_read.c | rejected unsupported_annotation @ L30; rejected unsupported_annotation @ L42; rejected unsupported_annotation @ L54 | 0.1 | 0.1 |
| negative/forall_reject_double_not_check.c | rejected unsupported_annotation @ L17 | 0.1 | 0.1 |
| negative/forall_reject_negative_positions.c | rejected unsupported_annotation @ L25; rejected unsupported_annotation @ L32; rejected unsupported_annotation @ L40; rejected unsupported_annotation @ L48 | 0.1 | 0.1 |
| negative/forall_reject_not_or_check.c | rejected unsupported_annotation @ L17 | 0.1 | 0.1 |
| negative/forall_reject_not_or_requires.c | rejected unsupported_annotation @ L15 | 0.1 | 0.1 |
| negative/forall_reject_or_atom.c | rejected unsupported_annotation @ L15 | 0.1 | 0.1 |
| negative/forall_reject_or_forall_check.c | rejected unsupported_annotation @ L17 | 0.1 | 0.2 |
| negative/forall_reject_or_forall_contract.c | rejected unsupported_annotation @ L15 | 0.1 | 0.1 |
| negative/forall_reject_or_instance.c | rejected unsupported_annotation @ L21 | 0.1 | 0.1 |
| negative/forall_reject_pointer_elements_opened.c | rejected unsupported_annotation @ L28; rejected unsupported_annotation @ L43; rejected unsupported_annotation @ L58; rejected unsupported_annotation @ L69; rejected unsupported_annotation @ L78; rejected unsupported_annotation @ L86; rejected unsupported_annotation @ L95; rejected unsupported_annotation @ L106; rejected unsupported_annotation @ L116; rejected unsupported_annotation @ L126 | 0.2 | 0.1 |
| negative/forall_reject_pointer_reads_opened.c | rejected unsupported_annotation @ L47; rejected unsupported_annotation @ L59; rejected unsupported_annotation @ L71; rejected unsupported_annotation @ L84 | 0.1 | 0.1 |
| negative/forall_reject_pure_first_do_while.c | rejected unsupported_annotation @ L24 | 0.1 | 0.1 |
| negative/forall_reject_pure_first_ghost.c | rejected unsupported_annotation @ L23 | 0.1 | 0.1 |
| negative/forall_reject_pure_first_global.c | rejected unsupported_annotation @ L26 | 0.1 | 0.1 |
| negative/forall_reject_pure_first_local_array.c | rejected unsupported_annotation @ L24 | 0.1 | 0.1 |
| negative/forall_reject_pure_first_parameter.c | rejected unsupported_annotation @ L24 | 0.1 | 0.1 |
| negative/forall_reject_pure_first_pointer_local.c | rejected unsupported_annotation @ L25 | 0.1 | 0.2 |
| negative/forall_reject_pure_requires_arm.c | rejected unsupported_annotation @ L15 | 0.1 | 0.1 |
| negative/forall_reject_pure_requires_left_of_or.c | rejected unsupported_annotation @ L15 | 0.1 | 0.1 |
| negative/forall_reject_pure_requires_or_right.c | rejected unsupported_annotation @ L15 | 0.1 | 0.1 |
