S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1
while pgrep -f "audit-r1/run.sh 2 c" > /dev/null || pgrep -f "audit-r1/chain.sh" > /dev/null; do sleep 2; done
$S/audit-r1/run.sh 2 c23 f2 $S/audit-r1/p/y0*.c $S/audit-r1/p/z0*.c
$S/audit-r1/run.sh 2 c23 base $S/audit-r1/p/x01*.c $S/audit-r1/p/y0*.c $S/audit-r1/p/z0*.c
$S/audit-r1/run.sh 2 c23 f1 $S/audit-r1/p/x01*.c $S/audit-r1/p/y0*.c $S/audit-r1/p/z0*.c
