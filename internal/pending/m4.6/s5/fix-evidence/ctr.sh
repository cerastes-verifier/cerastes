#!/usr/bin/env bash
# ctr.sh <name> <script-in-container>: a root Ubuntu 26.04 container (docker run --init), the worktree read-only at the same path,
# the probe directory writable, a writable /usr/local/include of its own; runs the script (bash) in it.
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
E=${E:-$(cd "$(dirname "$0")" && pwd)}  # the probes (session 5: $W/build/m4.6/s5/edg-backend-fix)
name="cerastes-s5-fix-$1"; shift
exec docker run --init --rm --name "$name" -u 0 \
  -v "$W":"$W":ro -v "$E":"$E" \
  -v /usr/lib/llvm-21:/usr/lib/llvm-21:ro -w "$W" cerastes-s5:runner bash "$@"
