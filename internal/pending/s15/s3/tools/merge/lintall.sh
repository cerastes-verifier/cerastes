#!/usr/bin/env bash
cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2-wt || exit 1
. build/env.sh
export CERASTES_JOBS=8
nice -n 5 python3 scripts/lint_viper.py /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m1/vpr > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2/lint-vpr.txt 2>&1; echo "vpr rc=$? $(tail -1 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2/lint-vpr.txt | cut -c1-200)"
nice -n 5 python3 scripts/lint_viper.py /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/join/st > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2/lint-st.txt 2>&1; echo "st rc=$? $(tail -1 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/m2/lint-st.txt | cut -c1-200)"
