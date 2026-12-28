#!/usr/bin/env bash
# Runs ON THE OLD COMPUTER, copied to the lane: rrun-remote.sh <label> <tool: fe|cpfe|cpfe-cp> <mode> <file name in cwd> [options]
# cwd holds the file (sent by rfe.sh / rcpfe.sh).  fe = our cerastes-fe (out/<label>), cpfe(-cp) = stock (build/<label>/bin).
set -euo pipefail
L=$HOME/cerastes-lanes/keep-written
label=$1; tool=$2; mode=$3; file=$4; shift 4
case "$label" in pin) tree=pin ;; up) tree=up ;; *) tree=$(cat "$L/out/$label.tree" 2>/dev/null || echo "$label") ;; esac
cxx="/usr/lib/llvm-21/include/c++/v1:/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include"
cc="/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include"
inc=$cxx; [[ "$mode" =~ ^--c([0-9]+)?$ ]] && inc=$cc
args=(); IFS=: read -r -a dirs <<<"$inc"; for d in "${dirs[@]}"; do args+=("--sys_include=$d"); done
args+=("--sys_include=$L/cerastes/include" "--sys_include=$L/vlibc/include")
export EDG_BASE=$L/$tree/bases/docker/dev-env/clang
case "$tool" in
  fe) exec timeout 300 "$L/out/$label/cerastes-fe" --clang_version=210108 "${args[@]}" "$mode" "$@" "$file" ;;
  cpfe|cpfe-cp)
    rc=0; timeout 300 "$L/build/$label/bin/$tool" --clang_version=210108 "${args[@]}" "$mode" "$@" "$file" || rc=$?
    # GEN=1: print what the back end generated (NAME.int.c: cpfe-cp writes C++ there, cpfe the lowered C)
    if [ "${GEN:-0}" = 1 ] && [ -f "${file%.*}.int.c" ]; then echo "----- generated ${file%.*}.int.c"; cat "${file%.*}.int.c"; fi
    exit $rc ;;
  *) echo "unknown tool $tool" >&2; exit 2 ;;
esac
