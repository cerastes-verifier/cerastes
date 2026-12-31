# test-mutator report 2 (S20 session 2): the cap (2267) and the gap
Outcome: 4 new files, each matching its expect line on frozen/e2 in both modes; headers 16673 of 16673 ok; no earlier file changed; no counsel calls. All [R]. W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20.
tests/memory/loop_below_three_members.c: verified, 12 and 11 s; 6 li_ lines in its text.
tests/memory/negative/loop_below_three_members_wrong.c: check L25 (v[1].c), 12 and 11 s; 6 li_ lines.
tests/memory/negative/loop_below_four_members_false_alarm.c (2 elements): check L30 (v[0].a), 16 and 15 s; li_ lines for .v_long only, and the check of v[0].l (L29) holds. On frozen/e1 (no cap) it verifies (c23, 17 s), so the cap is what reports it.
tests/memory/negative/loop_below_index_kept_wrong.c (beside index_wrong.c, which is unchanged): check L23 (v[1].x), 5 and 4 s; 4 li_ lines.
The positive also builds with gcc-16 (c23) and g++-16 -fcontracts levels 1 and 2 (exit 0).
Logs: build/s20/s2/test-mutator/runs2.log. Not run by me: the lane pass (yours).
