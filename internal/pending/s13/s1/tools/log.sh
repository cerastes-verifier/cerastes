#!/usr/bin/env bash
# log.sh <text>: one line in the orchestrator's state log, stamped
echo "- $(date -u +%H:%MZ) $*" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/orchestrator-state.md
