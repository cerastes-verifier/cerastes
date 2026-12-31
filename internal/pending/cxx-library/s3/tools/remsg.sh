#!/usr/bin/env bash
# remsg.sh <name> <message file> [parent]: the tree of refs/tmp/cxxlib-s3-<name> under a new message (and parent)
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; r=refs/tmp/cxxlib-s3-$1
p=$(git -C "$W" rev-parse "${3:-$r^}^{commit}"); c=$(git -C "$W" commit-tree "$r^{tree}" -p "$p" -F "$2"); git -C "$W" update-ref "$r" "$c"; echo "$c"
