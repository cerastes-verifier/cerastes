#!/usr/bin/env bash
# log.sh <text>: one line in the orchestrator's state log, with the real time.
echo "- $(date -u +%H:%MZ) $*" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s2/orchestrator-state.md
