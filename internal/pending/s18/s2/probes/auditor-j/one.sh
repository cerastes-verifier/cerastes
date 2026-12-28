#!/bin/bash
f=$1; m=c23; case $f in *.cpp) m=c++20;; esac
o=$(timeout 60 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/frozen/join1/cerastes verify $f --std=$m --cerastes_verify_selftest=silicon_timeout 2>&1); c=$?
r=REF; [ $c = 3 ] && { grep -q "did not finish within 0" <<<"$o" && r=ACCEPT || r=EXIT3; }
echo "$r $c $(basename $f) $(echo "$o" | grep -m1 'error' | sed 's/.*error[^:]*: //' | cut -c1-230)"
