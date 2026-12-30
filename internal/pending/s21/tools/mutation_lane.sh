#!/usr/bin/env bash
# mutation_lane.sh <lane dir>: the mutation lane over the tests of <lane dir>/order.lst, one tool run a test, 3 Silicon jobs; a test with a
# finished out/<name>.jsonl is skipped, so running it again resumes it.  <lane dir> is absolute and holds order.lst and vpr/.
# Run as: MEM_ONE=12G S/tools/memrun bash S/tools/mutation_lane.sh <lane dir>   (this takes both of the row's verifier runs: nothing beside it)
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21
D=${1:?lane directory}
# shellcheck source=/dev/null
. "$W/build/env.sh"
mkdir -p "$D/out" "$D/tmp"
export TMPDIR=$D/tmp
while read -r t; do
  n=$(basename "$t")
  [ -f "$D/out/$n.jsonl" ] && continue
  start=$(date +%s)
  python3 "$W/scripts/viper_mutate.py" --vpr-dir "$D/vpr" --jobs 2 --out "$D/out/$n.jsonl.tmp" "$t" > "$D/out/$n.log" 2>&1 && mv "$D/out/$n.jsonl.tmp" "$D/out/$n.jsonl"
  echo "$n rc=$? secs=$(($(date +%s)-start))" >> "$D/progress.log"
done < "$D/order.lst"
echo DONE >> "$D/progress.log"
