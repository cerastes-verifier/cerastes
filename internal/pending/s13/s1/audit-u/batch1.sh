#!/usr/bin/env bash
A=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-u; P=$A/p; T0=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/v1-wt/tests/memory
mkdir -p $A/slots
# slot 1 stays taken while the last run of the old batch lives
( exec 9>$A/slots/1; flock 9; while pgrep -f "audit-u/p/b3_rec.c --std=c23" >/dev/null; do sleep 1; done ) &
sleep 0.5
bash $A/q.sh c23 v1 $P/g2_flag_natural.c $P/a4l_lists.c $P/d1_switch.c $P/e1_calls.c $P/a4t_trees.c $P/d5_switch_in_case.c
bash $A/q.sh c23 base $P/g2_flag_natural.c $P/g1_written.c $P/c1_guard.c
bash $A/q.sh c23 v1 $T0/negative/own_via_limit_cast_chain.c $T0/negative/own_via_unset_link_beside_lists.c $P/j1_unset3.c $P/k1_payload.c $P/k2_mutual.c $P/b2_loops2.c $P/d2_two_held.c $P/d2_nested.c $P/d3_for.c $P/d4_nested_for_holder.c $P/i1_loopframe.c $P/f1_depth.c $P/f2_calldeep.c $P/h2_forms.c $P/h8_other.c $P/k3_ghost.c $P/l1_goto.c $P/a4u_trees.c
bash $A/q.sh c23 base $P/d2_nested.c $P/d2_two_held.c $P/d3_for.c $P/d4_nested_for_holder.c $P/d1_switch.c $P/i1_loopframe.c $P/h2_forms.c $P/e1_calls.c $P/f1_depth.c $P/b1_loops.c $P/b3_rec.c $P/j1_unset3.c $P/l1_goto.c $P/k3_ghost.c
