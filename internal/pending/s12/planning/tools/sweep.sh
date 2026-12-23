#!/bin/bash
# sweep.sh : transform every base Viper program with a return inside a loop and run Silicon on the new text (one run at a time)
S=/tmp/claude-1000/s/688812676255/scratchpad
B=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1b/diff/base-vpr
O=$S/spike2; : > $O/sweep.txt
while read rel; do
  n=$(echo "$rel" | tr '/' '_')
  cp "$B/$rel" "$O/$n"; cp "$B/$rel.map" "$O/$n.map"
  python3 $S/tools/move_ret.py "$O/$n" "$O/new.$n" > "$O/$n.move" 2>&1
  r=$($S/tools/sil.sh "$O/new.$n" ${SWEEP_TIMEOUT:-600} 40)
  echo "$rel :: $r" >> $O/sweep.txt
done < $O/list.txt
echo DONE >> $O/sweep.txt
