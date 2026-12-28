#!/usr/bin/env bash
# builds cerastes-fe from the fork snapshot the final tip 59dcfb6e98
set -euo pipefail
D=$(dirname "$(readlink -f "$0")")
S=$(dirname "$D")
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written
F=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork
git -C "$F" archive 59dcfb6e98 | tar -x -C "$D/s4/edg"
cmake -S "$D/s4/edg" --preset linux-clang-debug -B "$D/s4/edg-build" -DCMAKE_C_COMPILER=clang-21 -DCMAKE_CXX_COMPILER=clang++-21 \
    -DEDG_CPFE_USE_ASAN=OFF -DEDG_BUILD_LIB=OFF -DEDG_BASE="$D/s4/edg/bases/docker/dev-env/clang" >"$D/s4/edg-cfg.log" 2>&1
ninja -C "$D/s4/edg-build" -j10 error-info >"$D/s4/edg-gen.log" 2>&1
cmake -S "$S/il-analyst-3/cerastes" -B "$D/s4/cerastes-build" -G Ninja -DCMAKE_C_COMPILER=clang-21 -DCMAKE_CXX_COMPILER=clang++-21 \
    -DCERASTES_EDG_SRC="$D/s4/edg" -DCERASTES_EDG_GEN="$D/s4/edg-build/src/includes" -DCERASTES_OUTPUT_DIR="$D/s4/out" \
    -DCERASTES_VLIBC_DIR=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/third_party/vlibc >"$D/s4/cerastes-cfg.log" 2>&1
ninja -C "$D/s4/cerastes-build" -j10 cerastes-fe >"$D/s4/cerastes-build.log" 2>&1
echo BUILT
