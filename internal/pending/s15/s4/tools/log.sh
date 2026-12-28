#!/usr/bin/env bash
# log.sh <text>: one line in the orchestrator's state log, with the real time.
echo "- $(date -u +%H:%MZ) $*" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4/orchestrator-state.md
