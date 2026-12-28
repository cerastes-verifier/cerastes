#!/bin/bash
# h.sh <file> [std] : hook verdict + vpr kept in out/, lint
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2; J=$S/auditor-j2; B=${B:-join2}
f=$1; std=${2:-c23}; b=$(basename $f .c).$std.$B
o=$(timeout 120 $S/frozen/$B/cerastes verify $f --std=$std --keep-vpr=$J/out/$b.vpr --cerastes_verify_selftest=silicon_timeout 2>&1); c=$?
echo "[$B] $(basename $f) $std exit $c when=$(grep -c 'if (.*v_[a-z]*__[0-9]* != null && perm' $J/out/$b.vpr 2>/dev/null)"; [ $c = 2 ] && echo "$o" | grep error | cut -c1-330
[ $c = 3 ] && ! grep -q 'did not finish within 0' <<<"$o" && echo "EXIT3: $o" | head -5
python3 -B $S/join2-wt/scripts/lint_viper.py $J/out/$b.vpr 2>&1 | tail -4
