# T-S for F1a (test-mutator, session 1; base 104d615009; W/build env, pinned Silicon and Z3, driver flags, one verifier)

Fixtures: hand-built Viper with rows spelled as the lowering writes them at this base (prelude from the baseline's
`range_struct_contract.c.c23.vpr`; spellings also from `forall_neighbours`, `forall_copy_loop`, `forall_unindexed_read`,
`forall_ensures_three`, `forall_must_init_ensures`). Generator `test-mutator/ts/gen_ts.py`; fixtures and outputs
`test-mutator/ts/fx/`, vacuity probes `ts/vac/`. Not emitted by the tool, not linted, no inhale/assume.
Verdict column: all 29 fixtures gave their expected outcome on the first run (no header was corrected).

| fixture | expected and seen | s | failing row (twins) | probes reported |
|---|---|---|---|---|
| ts1_two_classes_1x1 | verified | 5.5 |  | 2/2 |
| ts1_two_classes_1x1_caller_fail | errors 1 | 9.8 | L111 f_call assert //PRE |  |
| ts1_two_classes_1x1_fail | errors 1 | 4.4 | L78 f_wrong ensures  |  |
| ts2_two_leaves_each_side | verified | 5.9 |  | 3/3 |
| ts2_two_leaves_each_side_fail | errors 1 | 4.1 | L78 f_cross ensures  |  |
| ts3_eight_sets_method | verified | 7.8 |  | 3/3 |
| ts3_eight_sets_method_fail | errors 1 | 4.5 | L78 f_cross ensures  |  |
| ts3_eight_sets_wf | verified | 4.9 |  | 1/1 |
| ts3_eight_sets_wf_fail | errors 1 | 5.0 | L62 f_eight__0__wf assert //DIV |  |
| ts4_nested | verified | 6.8 |  | 3/3 |
| ts4_nested_fail | errors 1 | 4.5 | L89 f_ty ensures  |  |
| ts4_nested_wf | verified | 3.5 |  | 1/1 |
| ts4_nested_wf_fail | errors 1 | 4.4 | L53 f_nested__0__wf assert //DIV |  |
| ts5_bool_ptr | verified | 5.9 |  | 3/3 |
| ts5_bool_ptr_fail | errors 1 | 4.7 | L88 f_q ensures  |  |
| ts5_bool_ptr_link_fail | errors 1 | 4.4 | L98 f_q assert //NONNULL |  |
| ts5_bool_ptr_wf | verified | 3.4 |  | 1/1 |
| ts5_bool_ptr_wf_fail | errors 1 | 3.8 | L55 f_qw__0__wf assert //DIV |  |
| ts6_fact_c | verified | 3.6 |  | 1/1 |
| ts6_fact_c_fail_no_alias | errors 1 | 4.2 | L59 f_two__0__wf assert //DIV |  |
| ts6_fact_c_fail_other_leaf | errors 1 | 4.5 | L59 f_two__0__wf assert //DIV |  |
| ts6_fact_c_wrong_cross_evidence | verified | 3.7 |  | 1/1 |
| ts7_fact_d | verified | 3.9 |  | 1/1 |
| ts7_fact_d_fail_no_keep | errors 1 | 4.5 | L57 f_keep__0__wf assert //DIV |  |
| ts7_fact_d_fail_other_leaf | errors 1 | 4.6 | L59 f_keep__0__wf assert //DIV |  |
| ts7_fact_d_wrong_cross_evidence | verified | 3.7 |  | 1/1 |
| ts8_marked_post | verified | 4.3 |  | 2/2 |
| ts8_marked_post_fail | errors 2 | 6.0 | L67 f_fill ensures ; L70 f_fill ensures  |  |
| ts8_marked_pre_fail | errors 1 | 2.9 | L43 f_marked__0__wf assert //MARKED |  |

Covered (briefing item 2): two slot classes with one leaf each (ts1) and two leaves each (ts2); the largest admitted
product, 3 classes x 2 leaves = 8 sets, in a method and in `f__wf` (ts3); nested steps (ts4); a bool and a pointer
leaf (ts5); fact (c) per leaf with twins (ts6); fact (d) per leaf with twins (ts7); a marked root with a member step (ts8).

The two `*_wrong_cross_evidence` fixtures are NOT twins: they hold a deliberately wrong fact (c) or (d) that relates two
leaves, and verify, to show that the twins beside them are sensitive to that fault (as S50's
`a2_wf_shared_unsound_evidence`). No wrong-contract twin verified. Every time is under 10 s.

Limits: hand-built text, not the lowering's; the framing and overflow rows are simplified to one path each. In
`ts3_eight_sets_wf` the clause instantiates only because all three of p[0].x, p[1].x, p[2].x have a term (one set
needs one term per binder: record 0061 item 6's limit, unchanged).
