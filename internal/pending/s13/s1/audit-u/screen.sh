#!/usr/bin/env bash
# screen.sh <std> <bin> <file...>: no Silicon (the regeneration hook); prints only what the front end says; the .vpr goes to audit-u/vpr/<bin>/
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; A=$S/audit-u; std=$1; b=$2; shift 2
case $b in base) . $S/base-wt/build/env.sh;; f1) . $S/f1-wt/build/env.sh;; v1) . $S/v1-wt/build/env.sh;; esac
mkdir -p $A/vpr/$b
for f in "$@"; do n=$(basename "$f"); mkdir -p $A/vpr/$b/$n.$std; TMPDIR=$A/tmp timeout 60 $S/frozen/$b/cerastes verify "$f" --std=$std --cerastes_verify_selftest=silicon_timeout --keep-vpr=$A/vpr/$b/$n.$std/x.vpr > $A/vpr/$b/$n.$std/log 2>&1; rc=$?
echo "== $n $std $b rc=$rc"; grep -E "error|internal" $A/vpr/$b/$n.$std/log | sed "s#$A/p/##g" | cut -c1-260 | head -${N:-6}; done
