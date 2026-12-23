#!/usr/bin/env bash
# sidewt.sh <dir under s4> <snapshot ref name> <path>...: a snapshot commit of the named paths of the working tree on HEAD, and a side worktree of it with its own build directory (not built)
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s4; D=$S/$1; R=$2; shift 2
export GIT_INDEX_FILE="$S/idx-side-$R"; rm -f "$GIT_INDEX_FILE"
git -C "$W" read-tree HEAD; git -C "$W" add -A -- "$@"
c=$(echo "M4.7 session 4: side snapshot $R (not to be landed)" | git -C "$W" commit-tree "$(git -C "$W" write-tree)" -p HEAD); unset GIT_INDEX_FILE
git -C "$W" update-ref "refs/tmp/m4.7-s4-$R" "$c"
git -C "$W" worktree add --detach "$D" "$c" >/dev/null
for d in edg silicon vlibc; do rmdir "$D/third_party/$d" 2>/dev/null || true; ln -s "$W/third_party/$d" "$D/third_party/$d"; done
mkdir -p "$D/build"; for d in edg tools; do ln -s "$W/build/$d" "$D/build/$d"; done
args=(); while IFS= read -r l; do args+=("-D$l"); done < <(grep -E '^(CERASTES_[A-Z0-9_]+:(STRING|PATH|FILEPATH)=|CMAKE_BUILD_TYPE:|CMAKE_CXX_COMPILER:|CMAKE_C_COMPILER:)' "$W/build/cmake/CMakeCache.txt" | grep -v '^CERASTES_OUTPUT_DIR' | sed 's/:UNINITIALIZED=/:FILEPATH=/')
src=$(grep '^CMAKE_HOME_DIRECTORY' "$W/build/cmake/CMakeCache.txt" | cut -d= -f2)
cmake -G Ninja -S "${src/#$W/$D}" -B "$D/build/cmake" "${args[@]}" -DCERASTES_OUTPUT_DIR:PATH="$D/build" >/dev/null
sed -e "s#^export CERASTES_ROOT=.*#export CERASTES_ROOT=\"$D\"#" -e "s#^export CERASTES_INCLUDE_DIR=.*#export CERASTES_INCLUDE_DIR=\"$D/include\"#" -e "s#^export CERASTES_FE=.*#export CERASTES_FE=\"$D/build/cerastes-fe\"#" -e "s#^export CERASTES_VERIFY=.*#export CERASTES_VERIFY=\"$D/build/cerastes\"#" "$W/build/env.sh" > "$D/build/env.sh"
echo "$c $D"
