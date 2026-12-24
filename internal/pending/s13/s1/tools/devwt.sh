#!/usr/bin/env bash
# devwt.sh <dir under s1> <revision>: a worktree with a build of its own for an agent who edits src/ away from W (no freezing); build: cmake --build <dir>/build/cmake -j <n>
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13; S=$W/build/s13/s1; D=$S/$1; REV=$2
git -C "$W" worktree add -q --detach "$D" "$REV"
for d in edg silicon vlibc; do rmdir "$D/third_party/$d" 2>/dev/null || true; ln -s "$W/third_party/$d" "$D/third_party/$d"; done
mkdir -p "$D/build"; for d in edg tools; do ln -s "$W/build/$d" "$D/build/$d"; done
args=(); while IFS= read -r l; do args+=("-D$l"); done < <(grep -E '^(CERASTES_[A-Z0-9_]+:(STRING|PATH|FILEPATH)=|CMAKE_BUILD_TYPE:|CMAKE_CXX_COMPILER:|CMAKE_C_COMPILER:)' "$W/build/cmake/CMakeCache.txt" | grep -v '^CERASTES_OUTPUT_DIR' | sed 's/:UNINITIALIZED=/:FILEPATH=/')
src=$(grep '^CMAKE_HOME_DIRECTORY' "$W/build/cmake/CMakeCache.txt" | cut -d= -f2)
cmake -G Ninja -S "${src/#$W/$D}" -B "$D/build/cmake" "${args[@]}" -DCERASTES_OUTPUT_DIR:PATH="$D/build" >/dev/null
flock "$W/build/s13/build.lock" nice -n 5 cmake --build "$D/build/cmake" -j "${JOBS:-14}" --target cerastes cerastes-fe cerastes-vir-selftest | tail -1
sed -e "s#$W/build/cerastes#$D/build/cerastes#g" -e "s#^export CERASTES_ROOT=.*#export CERASTES_ROOT=\"$D\"#" -e "s#^export CERASTES_INCLUDE_DIR=.*#export CERASTES_INCLUDE_DIR=\"$D/include\"#" "$W/build/env.sh" > "$D/build/env.sh"
echo "$REV $(date -u +%FT%TZ)" > "$D/build/READY"
