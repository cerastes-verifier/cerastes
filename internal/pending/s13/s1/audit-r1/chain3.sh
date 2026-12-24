S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; R=$S/audit-r1
while pgrep -f "audit-r1/run.sh 2 c" > /dev/null || pgrep -f "audit-r1/chain2.sh" > /dev/null; do sleep 2; done
$R/run.sh 2 c23 f2 $R/p/c22*.c
$R/run.sh 2 c23 f1 $R/p/c01*.c
