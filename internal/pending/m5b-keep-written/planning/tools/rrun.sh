#!/usr/bin/env bash
# usage: rrun.sh <mode-option> <file> [more front-end options]  (the patched cerastes-fe, IL display to stdout)
set -euo pipefail
L=$HOME/cerastes-lanes/keep-written-proto
includes="/usr/lib/llvm-21/include/c++/v1:/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include"
[[ "$1" =~ ^--c([0-9]+)?$ ]] && includes="/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include"
args=()
IFS=: read -r -a dirs <<<"$includes"
for d in "${dirs[@]}"; do [[ -n "$d" ]] && args+=("--sys_include=$d"); done
args+=("--sys_include=$L/cerastes/include")
export EDG_BASE=$L/edg/bases/docker/dev-env/clang
exec "$L/out/cerastes-fe" --clang_version=210108 "${args[@]}" "$1" --il_display "$2"
