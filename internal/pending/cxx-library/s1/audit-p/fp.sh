#!/usr/bin/env bash
# fp.sh <file>: the array size N of `char (*fp)[N] = 1;` as each front end computes it (no prover: every tool stops at the error)
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1
A=/tmp/claude-1000/s/036681104262/scratchpad/audit-p
f=$1
I="-I $S/frozen/p-v1/tree/include -I $S/frozen/p-v1/vlibc/include"
num() { if [ "$(grep -c -i "error" <<<"$o")" -gt 2 ]; then echo; else grep -o "char (\*)\[[0-9]*\]" | head -1 | grep -o "[0-9]*"; fi; }
other() { grep -m2 -i 'error' | sed "s,$A/src/,,g;s,$S/frozen/p-v1/,,g" | cut -c1-230 | tr '\n' '|'; }
line="$f:"
case $f in
*.c) builds=("gcc-16 -std=c23" "gcc-15 -std=c23" "clang-21 -std=c23"); rows=(-);;
*) builds=("g++-16 -std=c++20" "g++-15 -std=c++20" "clang++-21 -std=c++20" "clang++-21 -std=c++20 -stdlib=libc++"); rows=(libstdc++ libstdc++-15 libc++);;
esac
for cc in "${builds[@]}"; do
  o=$($cc $I -fsyntax-only $A/src/$f 2>&1); n=$(echo "$o" | num); [[ -z $n ]] && n="ERR{$(echo "$o" | other)}"
  line+=" [${cc%% *}${cc##*-std=c++20}]=$n"
done
for lib in "${rows[@]}"; do
  opt=(); [[ $lib == - ]] || opt=(--stdlib=$lib)
  d=$A/run/fp.$(basename $f).$lib; mkdir -p $d
  o=$(env -C $d $S/frozen/p-v1/cerastes verify "${opt[@]}" $A/src/$f 2>&1); n=$(echo "$o" | num); [[ -z $n ]] && n="ERR{$(echo "$o" | other)}"
  line+=" [cerastes $lib]=$n"
done
echo "$line"
