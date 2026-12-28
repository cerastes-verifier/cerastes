#!/usr/bin/env bash
# b.sh <file> [extra sources...]  build with the four builds and run; prints exit codes
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1
A=/tmp/claude-1000/s/036681104262/scratchpad/audit-p
f=$1; shift
extra=(); for e in "$@"; do extra+=($A/src/$e); done
I="-I $S/frozen/p-v1/tree/include -I $S/frozen/p-v1/vlibc/include"
d=$A/run/$(basename $f).build; mkdir -p $d
case $f in
*.c) set -- "gcc-16 -std=c23" "gcc-15 -std=c23" "clang-21 -std=c23";;
*) set -- "g++-16 -std=c++20" "g++-15 -std=c++20" "clang++-21 -std=c++20" "clang++-21 -std=c++20 -stdlib=libc++";;
esac
i=0
for cc in "$@"; do
  i=$((i+1))
  if $cc ${BOPT:-} $I -w -o $d/bin$i $A/src/$f "${extra[@]}" > $d/err$i 2>&1; then $d/bin$i; echo "   build [$cc] exit=$?"; else echo "   build [$cc] COMPILE ERROR: $(grep -m1 'error' $d/err$i | sed "s,$A/src/,,g" | cut -c1-200)"; fi
done
