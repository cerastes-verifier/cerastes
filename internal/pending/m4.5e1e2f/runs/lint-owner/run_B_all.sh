#!/bin/bash
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f || exit 1
bash build/m4.5e1e2f/lint-owner/run_phaseB.sh
bash build/m4.5e1e2f/lint-owner/run_controls.sh
