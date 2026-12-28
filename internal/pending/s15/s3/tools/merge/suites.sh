#!/usr/bin/env bash
cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2-wt || exit 1
. build/env.sh
sha256sum scripts/lint_viper.py scripts/lint_mutate.py scripts/test_lint_viper.py scripts/test_lint_mutate.py > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2/suite-files.sha256
date -u; nice -n 5 python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/lint-owner/shards.py /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2-wt/scripts test_lint_viper 48 10 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2/tlv 2>&1 | tail -1
date -u; nice -n 5 python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/lint-owner/shards.py /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2-wt/scripts test_lint_mutate 24 10 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2/tlm 2>&1 | tail -1
date -u; sha256sum -c --quiet /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2/suite-files.sha256 && echo "files unchanged"
