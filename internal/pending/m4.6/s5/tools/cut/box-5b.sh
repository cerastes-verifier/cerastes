#!/usr/bin/env bash
# Runs inside the container m4.6-s5-check (/work/cerastes = the lane, detached at the fix commit):
# the targeted pass (the VIR self-test step and the token table), then, only if it is green, the full check once.
set -uo pipefail
cd /work/cerastes
{
  echo "== targeted $(date -u +%H:%M:%SZ) at $(git rev-parse --short HEAD)"
  scripts/bootstrap.sh --build-only || { echo "targeted: build failed"; echo 90 > build/m46s5b-targeted.exit; exit 90; }
  rm -rf build/vir-selftest && mkdir -p build/vir-selftest
  out="$(build/cerastes-vir-selftest build/vir-selftest)"; printf '%s\n' "$out"
  n="$(printf '%s\n' "$out" | sed -n 's/^cerastes-vir-selftest: \([0-9][0-9]*\) lowering cases written to .*, 0 problems$/\1/p')"
  [[ "$n" =~ ^[0-9]+$ ]] || { echo "targeted: self-test problems"; echo 91 > build/m46s5b-targeted.exit; exit 91; }
  python3 scripts/run_tests.py --expect-passed "$n" build/vir-selftest | tail -3 || { echo 92 > build/m46s5b-targeted.exit; exit 92; }
  python3 scripts/lint_viper.py build/vir-selftest/*.vpr | tail -3; [[ ${PIPESTATUS[0]} -eq 0 ]] || { echo 93 > build/m46s5b-targeted.exit; exit 93; }
  CERASTES_TOKEN_CORPUS=build/vpr:build/vir-selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table 2>&1 | tail -3
  [[ ${PIPESTATUS[0]} -eq 0 ]] || { echo 94 > build/m46s5b-targeted.exit; exit 94; }
  echo "== targeted green $(date -u +%H:%M:%SZ)"; echo 0 > build/m46s5b-targeted.exit
} > build/m46s5b-targeted.log 2>&1
echo "== full check start $(date -u +%H:%M:%SZ) at $(git rev-parse --short HEAD)" > build/m46s5b-check.log
CERASTES_LONG=1 scripts/check.sh >> build/m46s5b-check.log 2>&1
rc=$?
echo "== full check end $(date -u +%H:%M:%SZ) exit $rc" >> build/m46s5b-check.log
echo $rc > build/m46s5b-check.exit
