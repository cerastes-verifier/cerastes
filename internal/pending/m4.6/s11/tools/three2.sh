#!/bin/bash
# three.sh with the file's own directory on the include path; markers only
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
m() { grep -v '^#' | grep -aoE 'M_[a-z]+' | tr '\n' ' '; }
for f in "$@"; do case $f in *.cpp) s=--c++20; g=g++-16; c=clang++-21; st=-std=c++20;; *) s=--c23; g=gcc-16; c=clang-21; st=-std=c23;; esac
d=$(dirname "$f"); r1=$("$W/scripts/cerastes-fe.sh" $s --sys_include="$d" -E "$f" 2>/dev/null; echo "rc=$?"); r2=$($g $st -isystem "$d" -E -P "$f" 2>/dev/null; echo "rc=$?"); r3=$($c $st -isystem "$d" -E -P "$f" 2>/dev/null; echo "rc=$?")
printf '%-10s edg %s %s| gcc %s %s| clang %s %s\n' "$(basename "$f")" "$(m <<<"$r1")" "$(tail -1 <<<"$r1")" "$(m <<<"$r2")" "$(tail -1 <<<"$r2")" "$(m <<<"$r3")" "$(tail -1 <<<"$r3")"
done
