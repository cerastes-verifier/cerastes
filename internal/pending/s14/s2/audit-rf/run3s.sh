#!/usr/bin/env bash
# run.sh file.c...: the frozen f1 cerastes on each file (2 at a time, through memrun); result in out/<name>.out, Viper in out/<name>.vpr
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s2
. $W/build/env.sh
export S
run() {
  f=$1; n=$(basename $f); n=${n%.*}
  s=$(date +%s)
  nice -n 10 $S/tools/memrun timeout -k 5 100 $S/frozen/f3/cerastes verify "$f" --keep-vpr=$S/audit-rf/out3/$n.vpr > $S/audit-rf/out3/$n.out 2>&1
  rc=$?
  e=$(date +%s)
  { echo "== $n exit=$rc $((e-s))s"; grep -E '^[^ ].*: (error|warning|note)|verified|internal|failure' $S/audit-rf/out3/$n.out | cut -c1-330 | head -12; } 
}
export -f run
printf '%s\n' "$@" | xargs -P 2 -I{} bash -c 'run {}'
