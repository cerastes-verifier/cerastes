#!/bin/bash
# usage: run.sh file... : each front end's preprocessed text (markers M_x live)
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
for f in "$@"; do case $f in *.cpp) s=--c++20; g=g++-16; c=clang++-21; st=-std=c++20;; *) s=--c23; g=gcc-16; c=clang-21; st=-std=c23;; esac
echo "== $(basename $f)"
o=$($W/scripts/cerastes-fe.sh $s -E "$f" 2>/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/tools/three.err); echo " edg   rc=$? $(echo "$o" | grep -v '^#' | tr -s '\n ' ' ') | $(grep -aoE '(error|warning) #[0-9]+' /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s11/tools/three.err | sort | uniq -c | tr -s '\n ' ' ')"
o=$($g $st -E -P "$f" 2>/dev/null); echo " gcc   rc=$? $(echo "$o" | tr -s '\n ' ' ')"
o=$($c $st -E -P "$f" 2>/dev/null); echo " clang rc=$? $(echo "$o" | tr -s '\n ' ' ')"
done
