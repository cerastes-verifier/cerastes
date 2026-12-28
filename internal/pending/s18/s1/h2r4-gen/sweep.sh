#!/usr/bin/env bash
# sweep.sh bin std dir out : A(ccepted)/R tag per file
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1
one() { f=$1; B=$2; S=$3; m=$4; case $f in *.cpp) m=c++20;; esac
 o=$("$S/frozen/$B/cerastes" verify "$f" --std=$m --cerastes_verify_selftest=silicon_timeout 2>&1 </dev/null); c=$?
 n=${f#$S/auditor-h2r4/}
 if [ $c = 3 ] && grep -q "Silicon did not finish within 0 seconds" <<<"$o"; then echo "A $n"; else echo "R$c $n $(grep -E 'error|internal' <<<"$o" | grep -v 'detected in' | head -1 | sed 's/.*error/error/' | cut -c1-260)"; fi; }
export -f one
find $3 -name '*.c' -o -name '*.cpp' | grep -v /prog | sort | sed "s#\$# $1 $S $2#" | "$S/tools/memrun" xargs -P 14 -L1 bash -c 'one "$@"' _ | sort > $4
cut -d' ' -f1 $4 | sort | uniq -c
