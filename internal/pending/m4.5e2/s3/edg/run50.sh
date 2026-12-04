#!/usr/bin/env bash
# local: single-file verify of every file in <dir>, the modes its `// mode:` row names, 8 parallel runs; kept Viper in <kdir>/<file>.<mode>.vpr(.map); output in <out>/<file>.<mode>.txt
# usage: run50.sh <lane> <dir> <kdir> <out>
L=$1; D=$2; K=$3; OUT=$4
export TMPDIR=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/tmp
. "$L/build/env.sh" 2>/dev/null
mkdir -p "$K" "$OUT"
one() {
  f=$1; m=$2; b=$(basename "$f")
  case "$m" in c23) std=c23;; *) std=$m;; esac
  o="$OUT/$b.$m.txt"; t0=$(date +%s)
  ( cd "$D" && timeout 900 "$L/build/cerastes" verify "$f" --std=$std --keep-vpr="$K/$b.$m.vpr" > "$o" 2>&1; echo "rc=$?" >> "$o" )
  echo "time=$(( $(date +%s) - t0 )) s local" >> "$o"
}
export -f one; export L D K OUT
for f in "$D"/*.c "$D"/*.cpp; do
  [ -e "$f" ] || continue
  modes=$(grep -m1 '^// mode:' "$f" | sed 's#// mode: *##; s#,# #g')
  [ -n "$modes" ] || modes="c23 c++20"
  case "$f" in *.cpp) modes="c++20";; esac
  for m in $modes; do echo "$f $m"; done
done | xargs -P 8 -L 1 bash -c 'one "$0" "$1"'
echo ALLDONE > "$OUT/DONE"
