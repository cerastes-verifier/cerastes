#!/bin/bash
# run_stale.sh <tag>: the lane lint against the frozen base lint over all twelve stale (pre-witness) corpora
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f || exit 1
. build/m4.5e1e2f/box.env
scripts/box_lane.sh run lint python3 -B scripts/lintcmp.py --base build/e1e2f-lint-base --new . --jobs 6 --out build/e1e2f-lint-ref/$1 \
  build/e1e2f-base/regen build/e1e2f-base/vir build/e1e2e-lintcorpus/E1 build/e1e2e-lintcorpus/E2a build/e1e2e-lintcorpus/E3a build/e1e2e-lintcorpus/E3b build/e1e2e-lintcorpus/S4 build/e1e2e-lintcorpus/S5 \
  build/audit-L3 build/audit-C4 build/audit-A1 build/audit-A2
