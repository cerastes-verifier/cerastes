#!/usr/bin/env bash
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18
cd "$W" || exit 1
git submodule update --init -- third_party/edg third_party/silicon third_party/vlibc
git submodule status
t0=$(date +%s)
CERASTES_BUILD_JOBS=14 flock "$W/build/s18/build.lock" nice -n 5 scripts/bootstrap.sh
echo "bootstrap rc=$? seconds=$(($(date +%s) - t0)) $(date -u +%H:%M:%SZ)"
