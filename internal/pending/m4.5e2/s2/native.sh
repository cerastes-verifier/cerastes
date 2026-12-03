#!/bin/sh
# usage: native.sh file...   (this workstation's compilers: a rough signal; the box's clang-21/gcc-16 decide)
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2
for f in "$@"; do
  for comp in clang gcc; do
    if [ $comp = clang ]; then CC=clang; CXX=clang++; else CC=gcc; CXX=g++; fi
    case $f in *.c)
    out=$($CC -x c -std=c23 -Wall -Wextra -Werror -U__CERASTES__ -I include -I third_party/vlibc/include -c -o /dev/null $f 2>&1); rc=$?
    printf '%s\t%s\tc23\trc=%s\t%s\n' "$f" $comp $rc "$(printf '%s' "$out" | head -3 | tr '\n' ' ')";; esac
    out=$($CXX -x c++ -std=c++20 -Wall -Wextra -Werror -U__CERASTES__ -I include -I third_party/vlibc/include -c -o /dev/null $f 2>&1); rc=$?
    printf '%s\t%s\tc++20\trc=%s\t%s\n' "$f" $comp $rc "$(printf '%s' "$out" | head -3 | tr '\n' ' ')"
  done
done
