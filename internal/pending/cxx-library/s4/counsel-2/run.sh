#!/bin/bash
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library
. $W/build/env.sh
lib=$1; f=$2; shift 2
out=$(env -C $W/build/cxx-library/s4/counsel-2/p timeout 100 $W/build/cerastes verify --cerastes_verify_selftest=silicon_timeout --stdlib=$lib "$@" $f 2>&1); rc=$?
echo "== $f $lib $* rc=$rc"; echo "$out" | cut -c1-700 | head -5
