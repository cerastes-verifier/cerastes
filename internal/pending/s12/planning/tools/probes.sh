#!/bin/bash
S=/tmp/claude-1000/s/688812676255/scratchpad; P=$S/spike3; : > $P/results.txt
for f in $P/*.base.vpr; do b=$(basename $f .base.vpr)
  for v in base new vac; do
    [ -f $P/$b.$v.vpr ] || continue
    [ "$v" != base ] && ! grep -q '^  label l_ret__' $P/$b.new.vpr && continue
    $S/tools/sil.sh $P/$b.$v.vpr 300 3 >> $P/results.txt
  done
done
echo DONE >> $P/results.txt
