#!/usr/bin/env bash
# ctr.sh <worktree> <cerastes binary>: a root Ubuntu 26.04 container (docker run --init --rm; session 5's recipe,
# internal/pending/m4.6/s5/fix-evidence/ctr.sh), the worktree read-only at the same path, the host's /usr/lib/llvm-21 read-only,
# the build tools and the JDK read-only, the container's own /usr/include written by run.sh.
W=$1; B=$2
E=$W/internal/pending/side-has-include
exec docker run --init --rm --name cerastes-side-has-include-probe -u 0 \
  -v "$W":"$W":ro -v /usr/lib/llvm-21:/usr/lib/llvm-21:ro -v /usr/lib/jvm:/usr/lib/jvm:ro \
  -v "$(readlink -f "$W/build/tools")":"$(readlink -f "$W/build/tools")":ro -w "$E/ctr" cerastes-s5:runner bash "$E/ctr/run.sh" "$W" "$E" "$B"
