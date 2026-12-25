#!/usr/bin/env bash
# lintsuites.sh <checkout> <out dir> <vpr corpus>: the lint's suites whole (test_lint_viper in 6 shards, test_lint_mutate, test_viper_tokens with the corpus)
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8
D=$1; O=$2; mkdir -p "$O"; cd "$D" || exit 1; . build/env.sh; export CERASTES_JOBS=1
seq 0 5 | xargs -P 6 -I{} sh -c "python3 $S/tools/shard.py scripts test_lint_viper 6 {} > $O/shard{}.log 2>&1"
python3 scripts/test_lint_mutate.py > "$O/mutate.log" 2>&1; CERASTES_TOKEN_CORPUS=$3 python3 scripts/test_viper_tokens.py > "$O/tokens.log" 2>&1
grep -h '^SHARD\|^Traceback\|^Ran\|^OK\|^FAILED\|^FAIL:\|^ERROR:' "$O"/shard*.log "$O/mutate.log" "$O/tokens.log"; echo SUITES DONE
