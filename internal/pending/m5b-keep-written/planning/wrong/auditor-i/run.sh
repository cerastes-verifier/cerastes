#!/usr/bin/env bash
# run.sh <file> [label]: cerastes's outcome (t2 or pin), then what g++ 16 and clang 21 return at -O0 and -O2
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1
A=$S/auditor-i; f=$1; l=${2:-t2}
case $l in t2) B=$S/frozen/t2/cerastes;; pin) B=$S/edg-backend-e/bin/pin-cerastes;; esac
b=$(basename $f); mkdir -p $A/bin
out=$($S/tools/memrun timeout 240 $B verify $A/$f 2>&1); rc=$?
echo "[$l $f] rc=$rc :: $(echo "$out" | grep -E 'error|verified|rejected|not supported|Silicon' | head -4 | sed 's|/home[^ ]*/||g' | cut -c1-260 | tr '\n' '|')"
inc=$S/../../../include
if [[ $f == *.c ]]; then G="gcc-16 -std=gnu23"; C="clang-21 -std=gnu23"; else G="g++-16 -std=c++20"; C="clang++-21 -std=c++20"; fi
res=""
for O in O0 O2; do for cc in "$G" "$C"; do
  n=${cc%% *}
  if $cc -$O -w -I$inc $A/$f -o $A/bin/$b.$n.$O 2>$A/bin/$b.$n.$O.err; then timeout 10 $A/bin/$b.$n.$O >/dev/null 2>&1; res+=" $n/$O=$?"; else res+=" $n/$O=CE($(grep -m1 error $A/bin/$b.$n.$O.err | cut -d: -f5- | cut -c1-60))"; fi
done; done
echo "    native:$res"
