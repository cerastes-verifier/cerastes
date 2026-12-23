#!/usr/bin/env bash
# usage (inside the container m4.7-s3-edg): step-b3.sh : step 3 of Part B's proof at the object b3 (the self-test and the
# lints with b3's lint; the Viper is b2's regeneration, src being the same)
set -u
cd /work/cerastes || exit 1
E=build/m47s3/part-e5
mkdir -p "$E/logs"
unset CERASTES_EDG_SRC
export CERASTES_JOBS=1 CERASTES_BUILD_JOBS=24
: > "$E/steps.txt"
step() {
    local name=$1 t0 rc
    shift
    t0=$(date +%s)
    "$@" > "$E/logs/$name.log" 2>&1
    rc=$?
    printf '%s rc=%s seconds=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" >> "$E/steps.txt"
    return $rc
}
step boot scripts/bootstrap.sh --build-only || exit 1
step verifybuild python3 scripts/edg_tree.py describe --verify-build
rm -rf build/vir-selftest-b3
mkdir -p build/vir-selftest-b3
step selftest build/cerastes-vir-selftest build/vir-selftest-b3
step lint-selftest python3 scripts/lint_viper.py build/vir-selftest-b3/*.vpr
mapfile -t new_vpr < build/m47s3/part-e4/new-vpr.txt
step lint-new python3 scripts/lint_viper.py "${new_vpr[@]}"
step test-lint-viper timeout 900 python3 scripts/test_lint_viper.py
step test-lint-mutate timeout 900 python3 scripts/test_lint_mutate.py
echo ALL >> "$E/steps.txt"
