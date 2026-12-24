A=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-f
while pgrep -f "audit-f/run.sh 3 c23" >/dev/null; do sleep 2; done
$A/run.sh 3 c23 $A/w/b0*.c $A/w/l01*.c $A/w/e05*.c > $A/run6.log 2>&1
BINS=base $A/run.sh 3 c23 $A/p/i0*.c $A/p/c04*.c $A/p/p05*.c $A/p/p01*.c $A/p/j01*.c > $A/run7.log 2>&1
BINS=f1 $A/run.sh 3 c++20 $A/p/b0[134]*.c $A/p/a02*.c $A/p/a11*.c $A/p/m01*.c > $A/run8.log 2>&1
BINS=f1 $A/run.sh 2 c23 $A/w/t0*.c > $A/run9.log 2>&1
ls $A/vpr/*.fixed.vpr | nice -n 10 xargs -P 3 -L 1 bash $A/sil.sh
$A/run.sh 2 c23 $A/w/b08*.c > $A/run10.log 2>&1
