#!/usr/bin/env bash
# run.sh <file.vpr> <method> <tag> [extra Silicon args]: one timed Silicon run of that method (the driver's arguments), in memrun.
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7
S=$W/build/m4.7/s8
D=$S/il-analyst-2/slow
. $W/build/env.sh
vpr=$(readlink -f "$1"); m=$2; tag=$3; shift 3
work=$D/work/$tag; rm -rf $work; mkdir -p $work
cp $vpr $work/program.vpr
export TAG_LIMIT=${LIMIT:-300} EXH=${EXH:-2}
load=$(cut -d' ' -f1 /proc/loadavg); j=$(pgrep -c java)
$S/tools/memrun bash -c '
  work=$1; m=$2; java=$3; jar=$4; z3=$5; shift 5
  cd "$work"
  s=$(date +%s.%N)
  env -i PATH=/usr/bin:/bin HOME="$work" TMPDIR="$work" LC_ALL=en_US.UTF-8 timeout $TAG_LIMIT "$java" -Xss128m -jar "$jar" --z3Exe "$z3" --numberOfErrorsToReport 0 --numberOfParallelVerifiers 16 --includeMethods "$m" --exhaleMode=$EXH "$@" program.vpr > out.txt 2>&1
  rc=$?
  e=$(date +%s.%N)
  peak=$(cat /sys/fs/cgroup$(cut -d: -f3 /proc/self/cgroup)/memory.peak)
  echo "rc=$rc wall=$(echo "$e - $s" | bc) peakMB=$((peak/1048576))" > res.txt
' _ $work "$m" $CERASTES_JAVA $SILICON_JAR $Z3_EXE "$@"
echo "$tag $(cat $work/res.txt 2>/dev/null) load=$load java=$j | $(grep -E '^Silicon (finished|found)' $work/out.txt)" | tee -a $D/times.txt
