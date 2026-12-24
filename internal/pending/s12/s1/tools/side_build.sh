#!/usr/bin/env bash
# side_build.sh <side worktree> <target>... : configure <side>/build/cmake with the CERASTES_* settings of the session
# worktree's build/cmake (its own output and source paths), build the targets under the session's build lock, and
# write <side>/build/env.sh.  <side>/third_party/*, build/edg and build/tools are symlinks to the session worktree's.
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s12
side=$(cd "${1:?side worktree}" && pwd)
shift
cache=$W/build/cmake/CMakeCache.txt
[[ -f $cache ]] || { echo "side_build.sh: no $cache" >&2; exit 1; }
[[ -L $side/build/edg && -L $side/build/tools ]] || { echo "side_build.sh: $side/build/{edg,tools} are not links" >&2; exit 1; }

defines=()
while IFS= read -r line; do
    name=${line%%:*}
    value=${line#*=}
    case $name in
    CERASTES_OUTPUT_DIR) value=$side/build ;;
    esac
    defines+=("-D$name=$value")
done < <(grep -E '^(CERASTES_[A-Z0-9_]+|CMAKE_BUILD_TYPE|CMAKE_C_COMPILER|CMAKE_CXX_COMPILER):[A-Z]+=' "$cache")
[[ ${#defines[@]} -ge 8 ]] || { echo "side_build.sh: too few settings read from the cache" >&2; exit 1; }

printf '%s\n' "${defines[@]}"
cmake -S "$side" -B "$side/build/cmake" -G Ninja "${defines[@]}" > "$side/build/cerastes-configure.log" 2>&1 \
    || { tail -20 "$side/build/cerastes-configure.log"; exit 1; }
flock "$W/build/s12/build.lock" cmake --build "$side/build/cmake" -j 12 --target "$@" > "$side/build/cerastes-build.log" 2>&1 \
    || { tail -30 "$side/build/cerastes-build.log"; exit 1; }
tail -3 "$side/build/cerastes-build.log"
