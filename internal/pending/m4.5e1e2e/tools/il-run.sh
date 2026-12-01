#!/usr/bin/env bash
# usage (on the Mac, in the worktree): il-run.sh <name> [<silicon-prefix> <expected>]   snap src/vir src/viper as refs/tmp/e1e2e-<name>, ship to lane il, build, selftest + byte-compare with base, then Silicon over the cases <prefix>*
set -u
# the Mac compile first: a snapshot that does not compile is never shipped
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e
if lockf build/m4.5e1e2e/build.lock cmake --build build/cmake 2>&1 | grep -E "error|FAILED" | head -10 | grep . ; then echo "MAC COMPILE FAILED: stop"; exit 1; fi
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2e
. build/m4.5e1e2e/box.env
n="$1"; pfx="${2:-}"; want="${3:-0}"
scripts/box_lane.sh snap "e1e2e-$n" -- src/vir src/viper 2>&1 | tail -1
scripts/box_lane.sh ship il "refs/tmp/e1e2e-$n" 2>&1 | tail -1
if scripts/box_lane.sh build il --fast 2>&1 | grep -E "error|FAILED" | head -20 | grep . ; then echo "LANE BUILD FAILED: stop"; exit 1; fi
cmd="bash build/il-cmp.sh $n > build/e1e2e-cmp-$n.log 2>&1; cat build/e1e2e-cmp-$n.log | cut -c1-300; grep '^FAIL' build/e1e2e-il-$n.out | cut -c1-400"
if [ -n "$pfx" ]; then cmd="$cmd; bash build/il-silicon.sh $n $pfx $want 2>&1 | grep -v '^PASS'"; fi
scripts/box_lane.sh run il bash -c "$cmd; git status --short | wc -l"
