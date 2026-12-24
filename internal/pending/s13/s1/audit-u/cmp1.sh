#!/usr/bin/env bash
# cmp1.sh <std> <file>: the emitted Viper of f1 and v1 (no Silicon); prints one line per file
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; A=$S/audit-u; std=$1; f=$2; n=$(echo "${f#$S/v1-wt/}" | tr / _); d=$A/cmp/$n.$std; mkdir -p $d
for b in f1 v1; do ( . $S/$b-wt/build/env.sh; TMPDIR=$A/tmp timeout 60 $S/frozen/$b/cerastes verify "$f" --std=$std --cerastes_verify_selftest=silicon_timeout --keep-vpr=$d/$b.vpr > $d/$b.log 2>&1; echo "rc $?" >> $d/$b.log ); done
if [ -e $d/f1.vpr ] && [ -e $d/v1.vpr ]; then cmp -s $d/f1.vpr $d/v1.vpr && r=SAME || r=DIFF; elif [ ! -e $d/f1.vpr ] && [ ! -e $d/v1.vpr ]; then diff <(sed "s#$S/[a-z0-9]*-wt##g" $d/f1.log) <(sed "s#$S/[a-z0-9]*-wt##g" $d/v1.log) >/dev/null && r=SAMEREJ || r=DIFFREJ; else r=ONLYONE; fi
echo "$r $std ${f#$S/v1-wt/}"; rm -rf $d
