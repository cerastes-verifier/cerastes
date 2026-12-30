#!/usr/bin/env bash
# lintsuites.sh <checkout> <out dir> <shards a suite> <jobs>: both lint suites in shards side by side (no Silicon); one line a shard in <out dir>/ALL
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s7; D=$1; O=$2; N=$3; J=$4; mkdir -p "$O/tmp"; : > "$O/ALL"
cd "$D" || exit 1
# shellcheck source=/dev/null
. "$D/build/env.sh"
export S D O N TMPDIR="$O/tmp" CERASTES_JOBS=1
for i in $(seq 0 $((N - 1))); do echo "test_lint_mutate $i"; echo "test_lint_viper $i"; done | xargs -P "$J" -L1 bash -c '
 t0=$(date +%s); nice -n 10 python3 $S/tools/shard.py $D/scripts $0 $N $1 > $O/$0.$1.log 2>&1; rc=$?
 echo "$0 $1 rc=$rc $(($(date +%s)-t0))s $(tail -1 $O/$0.$1.log)" >> $O/ALL'
echo DONE >> "$O/ALL"; grep -v 'rc=0' "$O/ALL"
