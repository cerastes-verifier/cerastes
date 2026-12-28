#!/usr/bin/env bash
# usage: fe.sh <--c23|--c++20> <file> [options]  -- IL display by the cerastes-fe built from the final tip 59dcfb6e98.
set -euo pipefail
D=$(dirname "$(readlink -f "$0")")
S=$(dirname "$D")
cxx="/usr/lib/llvm-21/include/c++/v1:/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include"
cc="/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include"
inc=$cxx; [[ "$1" =~ ^--c([0-9]+)?$ ]] && inc=$cc
args=(); IFS=: read -r -a dirs <<<"$inc"; for d in "${dirs[@]}"; do args+=("--sys_include=$d"); done
args+=("--sys_include=$S/il-analyst-3/cerastes/include" "--sys_include=$S/pin/vlibc-include")
export EDG_BASE=$S/pin/edg-base
FE=${FE:-$D/s4/out/cerastes-fe}
mode=$1; file=$2; shift 2
exec timeout 300 "$FE" --clang_version=210108 "${args[@]}" "$mode" "${DISPLAY_OPT:---il_display}" "$@" "$file"
