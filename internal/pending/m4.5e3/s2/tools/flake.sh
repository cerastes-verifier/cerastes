#!/usr/bin/env bash
# three runs of the one lost test, one after another, whatever they give
T=tests/long/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c
for i in 1 2 3; do
  echo "== run $i $(date -u +%H:%M:%SZ) load $(cut -d' ' -f1-3 /proc/loadavg)"
  s=$SECONDS; python3 scripts/run_tests.py -j 1 --vpr-dir build/flake/vpr $T; echo "exit $? after $((SECONDS-s)) s"
done
