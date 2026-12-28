#!/bin/bash
# cmp.sh <listed file> <other binary dir> : vpr text of join2 against the side's own binary, c23
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2; J=$S/auditor-j2; f=$S/join2-wt/$1; b=$(basename $1 .c); r=""
for std in c23 c++20; do
timeout 60 $S/frozen/join2/cerastes verify $f --std=$std --keep-vpr=$J/cmp/$b.$std.j.vpr --cerastes_verify_selftest=silicon_timeout >$J/cmp/$b.$std.j.txt 2>&1; a=$?
timeout 60 $2/cerastes verify $f --std=$std --keep-vpr=$J/cmp/$b.$std.o.vpr --cerastes_verify_selftest=silicon_timeout >$J/cmp/$b.$std.o.txt 2>&1; c=$?
if [ $a = $c ] && { { [ ! -e $J/cmp/$b.$std.j.vpr ] && [ ! -e $J/cmp/$b.$std.o.vpr ] && cmp -s $J/cmp/$b.$std.j.txt $J/cmp/$b.$std.o.txt; } || cmp -s $J/cmp/$b.$std.j.vpr $J/cmp/$b.$std.o.vpr; }; then echo same; else echo "DIFF $b $std $a $c"; fi; done
