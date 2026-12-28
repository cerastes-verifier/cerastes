#!/usr/bin/env bash
# log.sh <text>: one line in the orchestrator's state log, with the real time.
echo "- $(date -u +%H:%MZ) $*" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/orchestrator-state.md
