#!/usr/bin/env bash
# For the owner: removes four scratch directories of M4.5e3 (4.6 GB) that nothing needs any more; a safety check refused their removal to agents.
#   s1/auditor-k2              session 1: programs and Viper files of a re-read
#   s3/o2-wt, o2-v0, frozen/o2 session 3: kept for session 4's proof of the join, which is done (internal/status.md, M4.5e3 session 4)
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3
if [ -d "$W/build/m4.5e3/s3/o2-wt" ]; then
    git -C "$W" worktree remove --force "$W/build/m4.5e3/s3/o2-wt"
fi
rm -rf -- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1/auditor-k2
rm -rf -- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s3/o2-v0
rm -rf -- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s3/frozen/o2
git -C "$W" worktree prune
echo "removed: s1/auditor-k2, s3/o2-wt, s3/o2-v0, s3/frozen/o2"
