#!/usr/bin/env bash
cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2-wt || exit 1
. build/env.sh
CERASTES_TOKEN_CORPUS=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m1/vpr:/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/join/st python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table 2>&1 | tail -12 | cut -c1-300
python3 scripts/run_contracts.py 2>&1 | tail -3 | cut -c1-200
