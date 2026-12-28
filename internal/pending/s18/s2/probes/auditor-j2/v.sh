#!/bin/bash
# v.sh <file> [std] : Silicon through memrun
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2; J=$S/auditor-j2; B=${B:-join2}
f=$1; std=${2:-c23}; b=$(basename $f .c).$std.$B; t=$(date +%s)
o=$($S/tools/memrun timeout 300 $S/frozen/$B/cerastes verify $f --std=$std --timeout=290 2>&1); c=$?
echo "[$B] $(basename $f) $std exit $c $(( $(date +%s)-t ))s"; echo "$o" | grep -E 'error|verified|not ' | sed 's/.*auditor-j2.probes.//' | cut -c1-260
