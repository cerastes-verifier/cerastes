#!/usr/bin/env bash
# usage: cmp1.sh <test file>   -- the walker's listing of one test by the unpatched and the patched front end; prints
# "SAME <file>", "DIFF <file>" (and keeps both outputs under cmp/) or "BOTHFAIL <file>".
L=$HOME/cerastes-lanes/keep-written-proto
f=$1
mode=$(sed -n 's#^// *mode: *\([a-z0-9+]*\).*#\1#p' "$f" | head -1)
if [ -z "$mode" ]; then case "$f" in *.c) mode=c23 ;; *) mode=c++20 ;; esac; fi
cxx="/usr/lib/llvm-21/include/c++/v1:/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include"
cc="/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include"
inc=$cxx; [ "$mode" = c23 ] && inc=$cc
args=(); IFS=: read -r -a dirs <<<"$inc"; for d in "${dirs[@]}"; do args+=("--sys_include=$d"); done
args+=("--sys_include=$L/cerastes/include" "--sys_include=$HOME/cerastes-lanes/base/third_party/vlibc/include")
key=$(echo "$f" | tr '/' '_')
dir=$(dirname "$f")
a=$(cd "$dir" && EDG_BASE=$L/edg-orig/bases/docker/dev-env/clang timeout 120 "$L/out-orig/cerastes-fe" --clang_version=210108 "${args[@]}" "--$mode" --cerastes_walk "$(basename "$f")" 2>&1; echo "exit $?")
b=$(cd "$dir" && EDG_BASE=$L/edg/bases/docker/dev-env/clang timeout 120 "$L/out/cerastes-fe" --clang_version=210108 "${args[@]}" "--$mode" --cerastes_walk "$(basename "$f")" 2>&1; echo "exit $?")
if [ "$a" = "$b" ]; then
  case "$a" in *"exit 0") echo "SAME $f" ;; *) echo "SAMEFAIL $f" ;; esac
else
  mkdir -p "$L/cmp"; printf '%s\n' "$a" > "$L/cmp/$key.orig"; printf '%s\n' "$b" > "$L/cmp/$key.new"; echo "DIFF $f"
fi
