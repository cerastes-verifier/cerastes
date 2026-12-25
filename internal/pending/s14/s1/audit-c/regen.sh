#!/usr/bin/env bash
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1; . $S/c1-wt/build/env.sh
for f in "$@"; do n=$(basename $f .c); $S/frozen/c1/cerastes verify $f --cerastes_verify_selftest=silicon_timeout --keep-vpr=$S/audit-c/mut/$n.vpr > $S/audit-c/mut/$n.gen 2>&1; done
