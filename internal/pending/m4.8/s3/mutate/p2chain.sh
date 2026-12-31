#!/usr/bin/env bash
# part B in order: S19's tests, the join's new must-fail tests (7a2b4151c1), S21's three long; binary S/frozen/side-join1 (code 442d031b66)
set -u
echo "== s19 $(date -u +%FT%TZ)"
python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/tmM/part2.py /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/side-join1-wt /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/frozen/side-join1 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/side-join1-wt/build/env.sh p2-s19
echo "== join $(date -u +%FT%TZ)"
P2_OUT=p2j python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/tmM/part2.py /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/frozen/side-join1 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/side-join1-wt/build/env.sh p2-join
echo "== s21 $(date -u +%FT%TZ)"
python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/tmM/part2.py /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/side-join1-wt /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/frozen/side-join1 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/side-join1-wt/build/env.sh p2-s21
echo "== end $(date -u +%FT%TZ)"
