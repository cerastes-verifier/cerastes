#!/bin/sh
# usage: slog.sh "text"  -- append a line with the real time to the state log
echo "- $(date -u +%H:%M) $*" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s3/orchestrator-state.md
