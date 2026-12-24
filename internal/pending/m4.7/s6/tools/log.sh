#!/usr/bin/env bash
# log.sh <text>: one line in the state log with the time from the clock
printf -- '- %s %s\n' "$(date -u +%H:%MZ)" "$*" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6/orchestrator-state.md
