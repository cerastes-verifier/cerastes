#!/usr/bin/env bash
# one.sh <file.cpp>: one line: what the compilers give for f(1); hook result of xs1 and base (libstdc++ and libc++): V = not refused
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3
A=$S/audit-X; f=$1; std=${STD:-c++20}; b=$(basename $f .cpp); T=$A/tmp/$b; mkdir -p $T
printf '#include "%s"\n#include <cstdio>\nint main(){std::printf("%%d\\n", (int)f(1));}\n' $f > $T/main.cpp
I=$S/xs-wt/include; out="$b:"
run(){ local n=$1; shift; "$@" -w -std=$std -I $I $T/main.cpp -o $T/$n.bin 2>$T/$n.err && r=$(timeout 10 $T/$n.bin) || r=ERR; out="$out $n=$r"; }
if [ -z "$NOCC" ]; then run g16 g++-16; [ -n "$FAST" ] || run g16O2 g++-16 -O2; [ -n "$FAST" ] || run g15 g++-15; run cl clang++-21; [ -n "$FAST" ] || run cllc clang++-21 -stdlib=libc++; fi
one(){ $S/frozen/$1/cerastes verify --std=$std --stdlib=$2 --cerastes_verify_selftest=silicon_timeout $f > $T/$1.$2.txt 2>&1
 if grep -q 'did not finish within 0' $T/$1.$2.txt; then echo V; elif grep -m1 'error[ :]' $T/$1.$2.txt | grep -q 'record 0084 C9'; then echo C9; else grep -m1 -o 'error[ :].*' $T/$1.$2.txt | sed 's/cerastes-//;s/error #*//' | cut -c1-${CUT:-90}; fi; }
x1=$(one xs1 libstdc++)
if [ -n "$BOTH" ] || [ "$x1" = V ]; then x2=$(one xs1 libc++); y1=$(one base libstdc++); y2=$(one base libc++); echo "$out | xs1: $x1 / $x2 | base: $y1 / $y2"; else echo "$out | xs1: $x1"; fi
