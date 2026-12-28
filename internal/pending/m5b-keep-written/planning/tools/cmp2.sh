#!/usr/bin/env bash
# usage: cmp2.sh <test file>  -- the IL display of one test by the unpatched and the patched front end, addresses
# normalised; prints SAME, SAMEFAIL or "DIFF <file> orig:<exprs>/<refs> new:<exprs>/<refs>" (counts of `expr:` lines and
# of local-expr-node-ref referrers).
L=$HOME/cerastes-lanes/keep-written-proto
f=$1
mode=$(sed -n 's#^// *mode: *\([a-z0-9+]*\).*#\1#p' "$f" | head -1)
if [ -z "$mode" ]; then case "$f" in *.c) mode=c23 ;; *) mode=c++20 ;; esac; fi
cxx="/usr/lib/llvm-21/include/c++/v1:/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include"
cc="/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include"
inc=$cxx; [ "$mode" = c23 ] && inc=$cc
args=(); IFS=: read -r -a dirs <<<"$inc"; for d in "${dirs[@]}"; do args+=("--sys_include=$d"); done
args+=("--sys_include=$L/cerastes/include" "--sys_include=$HOME/cerastes-lanes/base/third_party/vlibc/include")
dir=$(dirname "$f"); b=$(basename "$f")
one() {  # $1 = edg tree, $2 = out dir: prints "<md5> <exprs> <refs> <exit>"
  ( cd "$dir" && EDG_BASE=$L/$1/bases/docker/dev-env/clang timeout 300 "$L/$2/cerastes-fe" --clang_version=210108 "${args[@]}" "--$mode" --il_display "$b" 2>&1; echo "exit $?" ) \
    | sed 's/@[0-9a-f]\{6,\}//g' | awk '{ print } /^expr:/ { e++ } /referrer:/ { r++ } END { print "COUNTS " e+0 " " r+0 > "/dev/stderr" }' 2> "/tmp/kw.$$.$2" | md5sum | cut -d" " -f1
  cat "/tmp/kw.$$.$2"; rm -f "/tmp/kw.$$.$2"
}
a=$(one edg-orig out-orig | tr '\n' ' ')
n=$(one edg out | tr '\n' ' ')
if [ "${a%% *}" = "${n%% *}" ]; then echo "SAME $f"; else echo "DIFF $f orig:${a#* } new:${n#* }"; fi
