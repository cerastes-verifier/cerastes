#!/bin/sh
# runs inside lane work: sh build/s0/run_cells.sh > build/s0/cells.tsv
cd /work/cerastes/build/s0/cells
for f in c*.c; do
  for comp in clang gcc; do
    if [ $comp = clang ]; then CC=/usr/bin/clang-21; CXX=/usr/bin/clang++-21; else CC=/usr/bin/gcc-16; CXX=/usr/bin/g++-16; fi
    for lang in c c++; do
      for tier in none Wall WallWextra; do
        case $tier in none) fl="";; Wall) fl="-Wall";; WallWextra) fl="-Wall -Wextra";; esac
        if [ $lang = c ]; then cmd="$CC -x c -std=c23"; else cmd="$CXX -x c++ -std=c++20"; fi
        out=$($cmd $fl -fsyntax-only $f 2>&1); rc=$?
        flags=$(printf '%s\n' "$out" | grep -o '\[-W[a-z0-9=+-]*\]' | sort -u | tr -d '\n')
        nerr=$(printf '%s\n' "$out" | grep -c 'error:')
        nw=$(printf '%s\n' "$out" | grep -c 'warning:')
        printf '%s\t%s\t%s\t%s\trc=%s\terrors=%s\twarnings=%s\t%s\n' "${f%.c}" $comp $lang $tier $rc $nerr $nw "$flags"
      done
    done
  done
done
