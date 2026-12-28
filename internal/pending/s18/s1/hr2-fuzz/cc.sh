#!/usr/bin/env bash
# what r == N reads as in gcc and clang for the accepted probes
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/audit-hr2-wt
f=$1; o=
case $f in *.cpp) stds="c++20 gnu++20";; *) stds="c17 gnu17 c23 gnu23";; esac
for cc in gcc clang; do command -v $cc >/dev/null || continue; for s in $stds; do
 n=$($cc -E -std=$s -DCERASTES_X -I$W/include "$f" 2>/dev/null </dev/null | tr '\0' '@' | grep -a -oE 'int cap\(void\).*' | head -1 | cut -c1-60)
 p=$(sed 's/CERASTES_ENSURES(r, r == N)/== N/' /dev/null)
 o="$o $cc/$s:"; o="$o$($cc -E -std=$s -include $f.shim -I$W/include "$f" 2>/dev/null </dev/null | grep -a -oE 'QQ [0-9N]+' | head -1)"
done; done
echo "$(basename $f) $o"
