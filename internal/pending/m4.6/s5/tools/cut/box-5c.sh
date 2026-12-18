#!/usr/bin/env bash
# Runs inside the container m4.6-s5-check (/work/cerastes = the lane, detached at dc7d606b): the third full check
# (question 646 (a)), no code change since the second.
set -uo pipefail
cd /work/cerastes
echo "== full check start $(date -u +%H:%M:%SZ) at $(git rev-parse --short HEAD) load $(cut -d' ' -f1-3 /proc/loadavg)" > build/m46s5c-check.log
CERASTES_LONG=1 scripts/check.sh >> build/m46s5c-check.log 2>&1
rc=$?
echo "== full check end $(date -u +%H:%M:%SZ) exit $rc" >> build/m46s5c-check.log
echo $rc > build/m46s5c-check.exit
