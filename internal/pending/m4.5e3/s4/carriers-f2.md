# Carriers of Commit 6's (F2) limits (record 0082 item 11; rules.md (f)), mutator-carriers, finished by mutator-final

Method: Viper of the tests emitted by the frozen binaries (`cerastes verify --keep-vpr`, c23): `S/frozen/m1` for the plants of `S/mutator-carriers/plant_f2.py` (`mutator-carriers/f2/plant/`), `S/frozen/m3`
for those of `S/mutator-final/plant_final.py` (`mutator-final/f2/plant/`); each on the pinned Silicon (`S/tools/verdict.py` through `memrun`; `*.verdict`). Rows are C lines.
Lint verdicts: `X/scripts/lint_viper.py` blob 12acfe9ad4 (LINT F2 READY, 18:44Z), each file alone; every unplanted text of both sets lints clean (`mutator-final/lint/`). A plant that the lint REFUSES is no limit.
L numbers are lint-owner3's final list (`S/lint-owner3-report-1.md`).

Tests: N = `X/tests/memory/negative/`.

| limit (lint-owner3 / rules.md (f)) | the fault planted (name) | lint | test and row that turns red |
|---|---|---|---|
| L4 same wrong member array in every place of a clause, `p->a` for `q->a` | `l1a_p_for_q` (trigger, slot reads, ghost, with the tie of the source's `q->val[0]`) | clean | N `forall_member_facts_wrong.c`: `division-by-zero @ L74` lost |
| L4 another member of one object (`w->val` as `w->t.val`) | `l1b_member_for_member` | clean | the same file: `@ L93` lost |
| L4 another global (`gt.val` as `gu.val`) | `l1c_global_for_global` | clean | the same file: `@ L111` lost |
| L4 a global for a parameter (`p->val` as `gt.val`) | `l1d_global_for_param` | clean | the same file: `@ L102` lost |
| L4 in a `check` (member 1 as member 0) | `l1e_code_member_check` (final), `l1e_code_member` (m1 text) | clean | N `forall_member_two_arrays_wrong.c`: `check @ L21` lost (file verifies) |
| L4 in a loop invariant | `l1e_code_member_loop` | clean | N `forall_member_two_arrays_loop_wrong.c`: `invariant-entry @ L22` lost (file verifies) |
| L8 tie at another index: `p[1].val[0]` tied into the family of `p->val` | `l2a_tie_other_index` | clean | N `forall_member_facts_wrong.c`: `division-by-zero @ L50` lost |
| L8 tie of another member: `w->val[0]` into the family of `w->t.val` | `l2b_tie_other_member` | clean | the same file: `@ L84` lost |
| framing row of a member block dropped, the only row of its ghost (`f__wf`) | `l3a_past` | REFUSED (no framing row for the ghost) | no limit; N `forall_member_contract_wrong.c` `permission @ L123` stays a must-fail |
| the same, the method's only quantified row | `l3b_no_atom`, `l3c_other_structure`, `l3d_same_type`, `l3e_range_limit` | REFUSED (ghost domain used by no `__wf`) | no limit; `forall_member_contract_wrong.c` `L101`, `L107`, `L115`, `forall_member_range_limit.c` `L20` |
| the same, the state after a call, `gt.val` and `p->val` (the lane's gap) | `p4_post_global`, `p5_post_formal` | REFUSED (no framing row for `.._post`) | no limit; N `forall_member_post_past_wrong.c` `permission @ L24`, `L35` (the dropped row verified before the test) |
| framing row of a member block dropped in a loop | `l3f_heap_loop` | REFUSED (flag line's test is no framing test) | no limit; N `forall_member_heap_loop.c` `permission @ L27` |
| L10 a framing row dropped where another row names the same ghost: a second clause's count | `p1_second_clause` (c23, c++20) | clean | N `forall_member_two_clauses_wrong.c`: `permission @ L28` lost |
| L10 the current read's row beside the `old` read's | `p2_current_read` (c23, c++20) | clean | the same file: `permission @ L35` lost |
| bound row dropped, `check` | `l4a_check_bound` | REFUSED | no limit; `forall_member_code_wrong.c` `out-of-bounds @ L45` |
| flag row dropped, `check` | `l4b_check_flag` | REFUSED | no limit; the same file `uninitialized @ L56` |
| bound row dropped, loop | `l4c_loop_bound` | REFUSED | no limit; the same file `out-of-bounds @ L89` |
| flag row dropped, loop | `l4d_loop_flag` | REFUSED | no limit; `forall_member_loop_unwritten_wrong.c` `uninitialized` |
| NOT ON THE FINAL LIST: application's interval over the array part one element wider, in the permission row | `l5a_interval_wider` | clean | N `pure_member_contract_wrong.c`: `permission @ L52` lost; `precondition @ L52` (the block-length row) in its place |
| L9 row of a callee's quantified clause at `p->a` dropped from `f__wf`/a method | `l6a`, `l6b`, `l6c` | clean | N `pure_member_quantified_wrong.c`: `precondition @ L43`, `L49`, `L56` lost, one each |
| L1 (`check` half) the same row reading the dummy | `l6d_check_dummy` | clean | the same file: `precondition @ L69` lost; unmapped `application.precondition` in its place (the driver refuses the run) |
| L1 (`check` half) a `check`'s row whose read is the dummy | `l7a_check_dummy` | clean | N `forall_member_chain_wrong.c`: `check @ L25` lost, NOTHING in its place |
| L1 a call's row | `l7b_call_dummy` | clean | the same file: `precondition @ L45` lost; `internal` in its place |
| L1 a function-pointer conversion's row | `l7c_conv_dummy` | clean | the same file: `function-type:precondition @ L63` lost |
| L2 application's obligation lines in a loop dropped: the callee's quantified clause | `l9a_app_obligation` | clean | N `forall_member_app_loop_wrong.c`: `precondition @ L30` lost (verified outright on the m1 draft of one function) |
| L2 the same: the flag rows | `p3_inloop_flags` (c23, c++20) | clean | the same file: `uninitialized @ L49` lost; unmapped `application.precondition` in its place (the driver refuses the run, exit 3) |
| L3 a narrowed test of a member array's place named through `t__`, inside a pointer's quantifier in a loop | `l3_loop_temporary` | clean | N `forall_member_loop_alias_wrong.c`: `invariant-entry @ L24` lost (file verifies) |
| L11 a test narrowed by a further conjunct (in a formal's `ensures` and return row) | `l11_narrowed` | clean | N `forall_member_alias_wrong.c`: `postcondition @ L43` lost (file verifies but for `L27`) |
| a wider disjunct over a member block in a formal's framing row; a narrower one in its read chain (old L7, rules of 18:20Z) | `l8a_part_wider`, `l8b_part_narrower` | REFUSED (not over the whole array) | no limit; `forall_member_alias_wrong.c` `permission @ L27` stays a must-fail |

## Without a carrier
L5 (an unheld member array's read is the dummy: its trigger and ghost's block are not judged) and L6 (a `check`'s `wildcard` row's index over another base of equal value): no verdict depends on either, by lint-owner3's list and Audit ML; no test can turn red.

## What stands behind
`l5a`, `l6d`, `l7b` and `p3` cannot verify a wrong program: the `len(block)` precondition row, or Silicon's own precondition of the call or function application, still fails. `l7a` (a `check`'s quantifier row) has nothing behind it: L1's sentence "Silicon's own precondition stands behind" holds for a call, not for a `check`.
All other faults marked "lost" leave the program verified or the source row gone.

## Not planted
A fact (c) or a range-atom (d) added for a member root; a ghost name with a step dropped or added; a count narrowed by one (fails closed or is refused by form): rules.md (f) gives each to a lint rule, not to a test.
