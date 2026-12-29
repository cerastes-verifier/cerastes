#!/usr/bin/env bash
# suites.sh <checkout> <out dir>: the lint's three suites over an unedited checkout, in shards (16 at once), CERASTES_JOBS=1
D=$1; O=$2; S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s2
mkdir -p "$D/build"; for x in tools edg; do ln -sfn /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/$x "$D/build/$x"; done; mkdir -p "$O"; rm -f "$O"/*; export CERASTES_JOBS=1 PYTHONDONTWRITEBYTECODE=1
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/env.sh; export CERASTES_JAVA SILICON_JAR; cd "$D" || exit 1
{ for i in $(seq 0 19); do echo "test_lint_viper 20 $i"; done; for i in $(seq 0 5); do echo "test_lint_mutate 6 $i"; done; echo "test_viper_tokens 1 0"; } \
 | xargs -P 16 -L 1 bash -c 'nice -n 5 python3 -B '"$S"'/orch/shard.py '"$D"'/scripts $0 $1 $2 > '"$O"'/$0.$2.log 2>&1; echo "$0 $2 rc=$?" >> '"$O"'/done.txt'
grep -h "^SHARD" "$O"/*.log | awk '{for(i=1;i<=NF;i++){if($i=="ran")r+=$(i+1); if($i=="failures")f+=$(i+1); if($i=="errors")e+=$(i+1)}} END {print NR" shards, ran "r", failures "f", errors "e}'
grep -h "^\(FAIL\|ERROR\):" "$O"/*.log | head -20
date -u
