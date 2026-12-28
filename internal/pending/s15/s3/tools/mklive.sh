#!/usr/bin/env bash
# mklive.sh <dir under s3> <revision>: a detached worktree of <revision> with its own build of the three
# binaries, live (nothing frozen; build/READY written last).
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15
S=$W/build/s15/s3
D=$S/$1; REV=$2
git -C "$W" worktree add --detach "$D" "$REV" >/dev/null
for d in edg silicon vlibc; do rmdir "$D/third_party/$d" 2>/dev/null || true; ln -s "$W/third_party/$d" "$D/third_party/$d"; done
mkdir -p "$D/build"
for d in edg tools; do ln -s "$W/build/$d" "$D/build/$d"; done
args=()
while IFS= read -r l; do args+=("-D$l"); done < <(grep -E '^(CERASTES_[A-Z0-9_]+:(STRING|PATH|FILEPATH)=|CMAKE_BUILD_TYPE:|CMAKE_CXX_COMPILER:|CMAKE_C_COMPILER:)' "$W/build/cmake/CMakeCache.txt" | grep -v '^CERASTES_OUTPUT_DIR' | sed 's/:UNINITIALIZED=/:FILEPATH=/')
src=$(grep '^CMAKE_HOME_DIRECTORY' "$W/build/cmake/CMakeCache.txt" | cut -d= -f2)
cmake -G Ninja -S "${src/#$W/$D}" -B "$D/build/cmake" "${args[@]}" -DCERASTES_OUTPUT_DIR:PATH="$D/build"
flock "$W/build/s15/build.lock" nice -n 5 cmake --build "$D/build/cmake" -j "${JOBS:-10}" --target cerastes cerastes-fe cerastes-vir-selftest
sed -e "s#^export CERASTES_ROOT=.*#export CERASTES_ROOT=\"$D\"#" -e "s#^export CERASTES_INCLUDE_DIR=.*#export CERASTES_INCLUDE_DIR=\"$D/include\"#" -e "s#^export CERASTES_FE=.*#export CERASTES_FE=\"$D/build/cerastes-fe\"#" -e "s#^export CERASTES_VERIFY=.*#export CERASTES_VERIFY=\"$D/build/cerastes\"#" "$W/build/env.sh" > "$D/build/env.sh"; echo ready > "$D/build/READY"
