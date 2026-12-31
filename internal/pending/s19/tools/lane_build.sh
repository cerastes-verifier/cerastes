#!/usr/bin/env bash
# lane_build.sh <name> <checkout>: build the sources of <checkout> (a local worktree: its src, include, cmake, CMakeLists.txt
# and scripts against the commit of the lane) in s19-lane and freeze the binaries as build/s19-bin/<name> there, for
# `lane_run.sh run ... -b <name>`.  The lane's tree is put back afterwards.  A binary built here cannot be copied: the
# paths of the tools and of include/ are compiled in.
set -euo pipefail
S=$(cd "$(dirname "$0")/.." && pwd)
box=matt@clang4.cpp.al
[[ $# -eq 2 && "$1" =~ ^[A-Za-z0-9._-]+$ && "$1" != base && -d "$2" ]] || { sed -n 2,5p "$0" >&2; exit 2; }
name=$1; co=$2
ex() { ssh -o ServerAliveInterval=30 "$box" "docker exec -i s19-lane bash -c $(printf '%q' "$1")"; }
base=$(ex "git -C /work/cerastes rev-parse HEAD")
idx=$S/idx-lane-$name; patch=$S/lane-$name.patch
rm -f "$idx"
paths=(src include cmake CMakeLists.txt scripts)
GIT_INDEX_FILE=$idx git -C "$co" read-tree HEAD
GIT_INDEX_FILE=$idx git -C "$co" add -A -- "${paths[@]}"
GIT_INDEX_FILE=$idx git -C "$co" diff --cached --binary "$base" -- "${paths[@]}" > "$patch"
rm -f "$idx"
echo "patch: $patch ($(wc -l < "$patch") lines) on the lane's $base"
ex "cat > /tmp/lane-$name.patch" < "$patch"
ex "cd /work/cerastes && mkdir -p build/s19-bin && flock build/s19-lane-build.lock bash -c '
  set -e
  # the build takes the four job slots of lane_runner.py, so that builds and runs together stay at four jobs
  mkdir -p build/s19-slots
  for k in 0 1 2 3; do exec {fd}> build/s19-slots/slot\$k; flock \$fd; done
  trap \"git checkout -q -f HEAD -- . ; git clean -fdq -- src include cmake scripts\" EXIT
  if [ -s /tmp/lane-$name.patch ]; then git apply --whitespace=nowarn /tmp/lane-$name.patch; fi
  . build/env.sh
  ninja -j4 -C build/cmake cerastes cerastes-fe cerastes-vir-selftest > build/s19-bin/$name.build.log 2>&1 || { tail -30 build/s19-bin/$name.build.log; exit 1; }
  mkdir -p build/s19-bin/$name && cp -L build/cerastes build/cerastes-fe build/cerastes-vir-selftest build/s19-bin/$name/
  ls -l build/s19-bin/$name'"
