#!/usr/bin/env bash
cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/v2-wt || exit 1
for b in base v1; do for f in getter_holder; do
  echo "== $b $f"
  timeout 120 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/frozen/$b/cerastes verify /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/edg-backend-c/probe/$f.c --std=c23 --keep-vpr=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/edg-backend-c/probe/$f.$b.vpr --cerastes_verify_selftest=silicon_timeout 2>&1 | head -12
  echo "exit ${PIPESTATUS[0]}"
done; done
