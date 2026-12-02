#!/usr/bin/env bash
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f
. build/m4.5e1e2f/box.env
t() { n=$1; shift; echo "=== $n: $*"; s=$(date +%s); scripts/box_lane.sh run work "$@" > build/m4.5e1e2f/pre/$n.out 2>&1; echo "exit=$? wall=$(( $(date +%s)-s ))s"; tail -8 build/m4.5e1e2f/pre/$n.out | cut -c1-300; }
date -u
t item1 python3 scripts/run_tests.py --check-headers
t item2 python3 scripts/mutate.py --validate
t item3 python3 scripts/test_run_tests.py
t item4prep bash -c 'rm -rf build/e1e2f-pre/vir && mkdir -p build/e1e2f-pre/vir && cp build/e1e2f-j3q/vir/e1e2w_* build/e1e2f-pre/vir/ && ls build/e1e2f-pre/vir | wc -l && git status --short | wc -l'
t item4 python3 scripts/run_tests.py --pr-base= --expect-passed 13 build/e1e2f-pre/vir
date -u
