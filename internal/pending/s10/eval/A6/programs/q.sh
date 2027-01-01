#!/bin/zsh
# q.sh <file>... : quick probe of the frozen verifier through memrun, both modes (a .cpp: c++20 only); compact output.
# env QMODES="c23" to restrict; QOPTS extra options; QKEEP=1 keeps the Viper in $S/vpr/<name>-<mode>.vpr
W=/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10
S=$W/build/s10/eval/A6
mkdir -p $S/vpr
for f in "$@"; do
  modes=(c23 c++20)
  [[ "$f" == *.cpp ]] && modes=(c++20)
  [[ -n "$QMODES" ]] && modes=(${=QMODES})
  for m in $modes; do
    keep=()
    [[ -n "$QKEEP" ]] && keep=(--keep-vpr=$S/vpr/${f:t}-$m.vpr)
    out=$(S10_SHARE=A6 S10_RUNS=2 $W/build/s10/s1/tools/memrun /usr/bin/timeout 300 $W/build/s10/frozen/eval/cerastes verify "$f" --std=$m ${=QOPTS} $keep 2>&1)
    st=$?
    echo "## ${f:t} [$m] status $st"
    echo "$out" | grep -E "error|warning|verified|refus|note:|remark|internal|cerastes:" | sed -e "s|$S/p/||g" | cut -c1-${QW:-330} | head -${QN:-8}
  done
done
