#!/usr/bin/env bash
# link.sh dirs...: a and b linked, plain and with the sanitizers
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1; I=$S/h2-wt/include
for n in "$@"; do d=$S/auditor-h2r4/p6/$n; e=c; std=c23; cc=gcc; [ -f $d/a.cpp ] && { e=cpp; std=c++20; cc=g++; }
for x in "" "-fsanitize=address,undefined"; do $cc -std=$std -g $x -I$I $d/a.$e $d/b.$e -o $d/prog 2>&1 | grep -E "error"; timeout 20 $d/prog 2>&1 </dev/null | grep -E "ERROR|SUMMARY|runtime error" | cut -c1-200 | head -3; echo "$n linked [$x]: exit ${PIPESTATUS[0]}"; done; done
