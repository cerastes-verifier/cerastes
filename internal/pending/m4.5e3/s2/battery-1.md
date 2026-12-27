# lint battery: lint=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/scripts, 8 files with a user quantifier or a ghost; 0 of them have problems unmutated

| class | line kind | mutants | refused | passes (example file:line) | refusal (example) |
|---|---|---|---|---|---|
| D-and-false | m assert | 7 | 7 | - | `forall` outside decision 0061 item 11: a literal `false` in the antecedent of a user quantifier: admitted onl |
| D-and-false | m ensures | 6 | 6 | - | `forall` outside decision 0061 item 11: the antecedent is not exactly the type range of the first binder's ind |
| D-and-false | m requires | 7 | 7 | - | `forall` outside decision 0061 item 11: the antecedent is not exactly the type range of the first binder's ind |
| D-and-false | wf assert | 8 | 8 | - | `forall` outside decision 0061 item 11: a literal `false` in the antecedent of a user quantifier: admitted onl |
| D-and-false | wf requires | 1 | 1 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: the antecedent is `offset_of(p) <= s && s < offs |
| D-false-spelled | m assert | 7 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:151 | - |
| D-false-spelled | m ensures | 6 | 6 | - | `forall` outside decision 0061 item 11: the antecedent is not exactly the type range of the first binder's ind |
| D-false-spelled | m requires | 7 | 7 | - | `forall` outside decision 0061 item 11: the antecedent is not exactly the type range of the first binder's ind |
| D-false-spelled | wf assert | 8 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:176 | - |
| D-false-spelled | wf requires | 1 | 1 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: the antecedent is `offset_of(p) <= s && s < offs |
| E-false-literal | m ensures | 6 | 6 | - | `forall` outside decision 0061 item 11: a literal `false` as the whole consequent of a user quantifier: admitt |
| E-false-literal | m requires | 7 | 7 | - | `forall` outside decision 0061 item 11: a literal `false` as the whole consequent of a user quantifier: admitt |
| E-false-literal | wf requires | 1 | 1 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: `forall s :: { post(s) } { pre(s) } offset_of(p) |
| E-true-literal | m assert | 7 | 7 | - | `forall` outside decision 0061 item 11: the whole consequent of a user quantifier is a literal `true`: the lin |
| E-true-literal | m ensures | 6 | 6 | - | `forall` outside decision 0061 item 11: the whole consequent of a user quantifier is a literal `true`: the lin |
| E-true-literal | m requires | 7 | 7 | - | `forall` outside decision 0061 item 11: the whole consequent of a user quantifier is a literal `true`: the lin |
| E-true-literal | wf assert | 8 | 8 | - | `forall` outside decision 0061 item 11: the whole consequent of a user quantifier is a literal `true`: the lin |
| E-true-literal | wf requires | 1 | 1 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: `forall s :: { post(s) } { pre(s) } offset_of(p) |
| E-true-spelled | m assert | 7 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:151 | - |
| E-true-spelled | m ensures | 6 | 6 | - | `forall` outside decision 0061 item 11: the leaf trigger term `loc(member(loc(block_of(p_p__0),q0),0),0)` is r |
| E-true-spelled | m requires | 7 | 7 | - | `forall` outside decision 0061 item 11: the leaf trigger term `loc(member(loc(block_of(p_p__0),q0),0),0)` is r |
| E-true-spelled | wf assert | 8 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:176 | - |
| E-true-spelled | wf requires | 1 | 1 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: `forall s :: { post(s) } { pre(s) } offset_of(p) |
| fact-a-range-narrowed | wf requires | 8 | 8 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: the range of the element type `int` of the appli |
| fact-b-slot-shifted | wf requires | 5 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_leaf_apart.c.c23.vpr:117 | - |
| fact-b-state-crossed | wf requires | 1 | 1 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: a tie joins the ghost function and the scalar gh |
| fact-d-count-widened | wf requires | 1 | 1 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: a keep-its-value fact is tied to a `reads_range( |
| fact-d-low-dropped | wf requires | 1 | 1 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: the antecedent is `offset_of(p) <= s && s < offs |
| framing-site-member | m assert | 7 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:151 | - |
| framing-site-member | m ensures | 6 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:103 | - |
| framing-site-member | m requires | 7 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:68 | - |
| framing-site-member | wf assert | 8 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:176 | - |
| framing-site-other-root | m assert | 7 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:151 | - |
| framing-site-other-root | m ensures | 1 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:103 | - |
| framing-site-other-root | m requires | 2 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:68 | - |
| framing-site-other-root | wf assert | 2 | 1 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_facts.c.c23.vpr:635 | `forall` outside decision 0061 item 11: in an `f__wf` method: the framing row's disjunct for the leaf [0] of ` |
| free-root-swapped | m assert | 2 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_unindexed.c.c23.vpr:100 | - |
| free-root-swapped | wf assert | 1 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_facts.c.c23.vpr:636 | - |
| ghost-name-member-array | all | 8 | 8 | - | the ghost function `hvq_f_pick__0__p_p__0_m0_r0_pre` of `domain Hvq_f_pick__0` is not named `hvq_<method>__<fo |
| ghost-name-suffix | all | 8 | 8 | - | the ghost function `hvq_f_pick__0__p_p__0_m0_m1_pre` names a leaf path that no leaf table of `f_pick__0__wf` h |
| ghost-swapped-in-body | wf assert | 2 | 1 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_old.c.c23.vpr:249 | `forall` outside decision 0061 item 11: in an `f__wf` method: a quantifier of the prior: `hvq_f_pick__0__p_p__ |
| ghost-swapped-in-body | wf requires | 2 | 2 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: a fact that relates two applications has one tri |
| leaf-read-binder-member | m assert | 7 | 7 | - | `forall` outside decision 0061 item 11: `loc(member(p_p__0,q0),0)` names a bound variable and is no trigger te |
| leaf-read-binder-member | m ensures | 6 | 6 | - | `forall` outside decision 0061 item 11: `loc(member(p_p__0,q0),0)` names a bound variable and is no trigger te |
| leaf-read-binder-member | m requires | 7 | 7 | - | `forall` outside decision 0061 item 11: `loc(member(p_p__0,q0),0)` names a bound variable and is no trigger te |
| leaf-read-root-swapped | m assert | 7 | 7 | - | `f_pick__0` has no leaf table for `struct_1_R`, whose member a quantifier reads (`// cerastes:struct-leaves st |
| leaf-read-root-swapped | m ensures | 1 | 1 | - | `f_pick__0` has no leaf table for `struct_1_R`, whose member a quantifier reads (`// cerastes:struct-leaves st |
| leaf-read-root-swapped | m requires | 2 | 2 | - | `f_pick__0` has no leaf table for `struct_1_R`, whose member a quantifier reads (`// cerastes:struct-leaves st |
| leaf-read-slot | m assert | 7 | 7 | - | `forall` outside decision 0061 item 11: `loc(block_of(p_p__0),q0)` names a bound variable and is no trigger te |
| leaf-read-slot | m ensures | 6 | 6 | - | `forall` outside decision 0061 item 11: `loc(block_of(p_p__0),q0)` names a bound variable and is no trigger te |
| leaf-read-slot | m requires | 7 | 7 | - | `forall` outside decision 0061 item 11: `loc(block_of(p_p__0),q0)` names a bound variable and is no trigger te |
| leaf-read-swapped-absent | m assert | 7 | 7 | - | the leaf path [97] of a read under a quantifier is in no entry of `f_pick__0`'s table of `struct_0_P` (record  |
| leaf-read-swapped-absent | m ensures | 6 | 6 | - | the leaf path [97] of a read under a quantifier is in no entry of `f_pick__0`'s table of `struct_0_P` (record  |
| leaf-read-swapped-absent | m requires | 7 | 7 | - | the leaf path [97] of a read under a quantifier is in no entry of `f_pick__0`'s table of `struct_0_P` (record  |
| leaf-read-swapped-sibling | m assert | 2 | 2 | - | `forall` outside decision 0061 item 11: `loc(member(loc(block_of(p_p__0),q0),1),0)` names a bound variable and |
| leaf-read-swapped-sibling | m ensures | 2 | 2 | - | `forall` outside decision 0061 item 11: `loc(member(loc(block_of(p_p__0),q0),1),0)` names a bound variable and |
| leaf-read-swapped-sibling | m requires | 3 | 3 | - | `forall` outside decision 0061 item 11: the leaf trigger term `loc(member(loc(block_of(p_p__0),q0),0),0)` is r |
| leaf-trigger-swapped-absent | m assert | 7 | 7 | - | the leaf path [97] of a read under a quantifier is in no entry of `f_pick__0`'s table of `struct_0_P` (record  |
| leaf-trigger-swapped-absent | m ensures | 6 | 6 | - | the leaf path [97] of a read under a quantifier is in no entry of `f_pick__0`'s table of `struct_0_P` (record  |
| leaf-trigger-swapped-absent | m requires | 7 | 7 | - | the leaf path [97] of a read under a quantifier is in no entry of `f_pick__0`'s table of `struct_0_P` (record  |
| leaf-trigger-swapped-sibling | m assert | 2 | 2 | - | `forall` outside decision 0061 item 11: `loc(member(loc(block_of(p_p__0),q0),0),0)` names a bound variable and |
| leaf-trigger-swapped-sibling | m ensures | 2 | 2 | - | `forall` outside decision 0061 item 11: `loc(member(loc(block_of(p_p__0),q0),0),0)` names a bound variable and |
| leaf-trigger-swapped-sibling | m requires | 3 | 3 | - | `forall` outside decision 0061 item 11: two trigger sets are the same |
| set-dropped | m assert | 1 | 1 | - | `forall` outside decision 0061 item 11: `loc(member(loc(block_of(p_q__0),q0),1),0)` names a bound variable and |
| set-dropped | m ensures | 1 | 1 | - | `forall` outside decision 0061 item 11: `loc(member(loc(block_of(p_q__0),q0),1),0)` names a bound variable and |
| set-dropped | m requires | 2 | 2 | - | `forall` outside decision 0061 item 11: `loc(member(loc(block_of(p_p__0),q0),1),0)` names a bound variable and |
| set-dropped | wf assert | 3 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_leaf_apart.c.c23.vpr:121 | - |
| set-dropped | wf requires | 1 | 1 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: a fact that relates two applications has one tri |
| set-merged | m assert | 1 | 1 | - | `forall` outside decision 0061 item 11: a trigger set holds two terms for the binder `q0` |
| set-merged | m ensures | 1 | 1 | - | `forall` outside decision 0061 item 11: a trigger set holds two terms for the binder `q0` |
| set-merged | m requires | 2 | 2 | - | `forall` outside decision 0061 item 11: a trigger set holds two terms for the binder `q0` |
| set-merged | wf assert | 3 | 3 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: the conclusion: a trigger set holds two terms fo |
| set-merged | wf requires | 1 | 1 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: an assumed fact has one trigger set per applicat |
| trigger-root-swapped | m assert | 7 | 7 | - | `f_pick__0` has no leaf table for `struct_1_R`, whose member a quantifier reads (`// cerastes:struct-leaves st |
| trigger-root-swapped | m ensures | 1 | 1 | - | `f_pick__0` has no leaf table for `struct_1_R`, whose member a quantifier reads (`// cerastes:struct-leaves st |
| trigger-root-swapped | m requires | 2 | 2 | - | `f_pick__0` has no leaf table for `struct_1_R`, whose member a quantifier reads (`// cerastes:struct-leaves st |
| wf-ghost-leaf-row-moved | wf assert | 3 | 0 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_leaf_apart.c.c23.vpr:120 | - |
| wf-ghost-leaf-row-moved | wf requires | 3 | 3 | - | this quantified `requires` row of `f_apart__0__wf` is the same row as the one at line 115: a method states eac |
| wf-ghost-leaf-swapped-body | wf assert | 3 | 1 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_leaf_apart.c.c23.vpr:121 | `forall` outside decision 0061 item 11: in an `f__wf` method: a quantifier of the prior: `hvq_f_set_x__0__p_p_ |
| wf-ghost-leaf-swapped-body | wf requires | 3 | 3 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: a fact that relates two applications has one tri |
| wf-row-state-swapped | wf assert | 2 | 1 | /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/lint-owner/emit/tests/memory/forall_struct_types.c.c23.vpr:176 | `forall` outside decision 0061 item 11: in an `f__wf` method: the conclusion: two trigger sets are the same |
| wf-slot-root-swapped | wf assert | 2 | 2 | - | `forall` outside decision 0061 item 11: in an `f__wf` method: the conclusion: `loc(block_of(p_s__1),q0)` names |
