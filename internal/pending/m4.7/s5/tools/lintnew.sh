#!/usr/bin/env bash
# lintnew.sh <checkout> <base dir> <new dir>: the checkout's lint over every Viper file of the regeneration and the self-test that is new or changed against the base
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5; D=$1; A=$S/$2; B=$S/$3
. "$D/build/env.sh"; export CERASTES_JOBS=1
for k in vpr st; do (cd "$B/$k" && find . -name '*.vpr' | sort) | while read -r f; do cmp -s "$A/$k/$f" "$B/$k/$f" || echo "$B/$k/${f#./}"; done; done > "$S/lintnew-$3.txt"
wc -l < "$S/lintnew-$3.txt"; xargs -n 60 -P 4 python3 "$D/scripts/lint_viper.py" < "$S/lintnew-$3.txt" 2>&1 | grep -v 'files clean' | head -40; echo "lint done"
