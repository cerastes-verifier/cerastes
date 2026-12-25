f=$1; b=$(basename $f); 
case $b in *.c) std=c23;; *) std=c++20;; esac
out=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/audit-el/v4/$b.vpr
/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/frozen/e2/cerastes verify $f --std=$std --cerastes_verify_selftest=silicon_timeout --keep-vpr=$out > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/audit-el/v4/$b.out 2>&1; echo "$b $? $(grep -v 'did not finish' /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/audit-el/v4/$b.out | grep -m2 -E 'error|reject|internal' | cut -c1-220)"
