#!/usr/bin/env bash
# usage (inside the container m4.7-s3-edg): step-b2.sh : the proof of the Part B snapshot, the lane at that object, compared with the
# kept baseline build/m47s3/base-*
set -u
cd /work/cerastes || exit 1
O=build/m47s3
E=$O/part-e4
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
step treecheck python3 scripts/edg_tree.py check
step verifybuild python3 scripts/edg_tree.py describe --verify-build
sha256sum build/cerastes build/cerastes-fe build/cerastes-vir-selftest > "$E/bins.sha256"
ls -l --time-style=full-iso build/cerastes build/cerastes-fe build/cerastes-vir-selftest > "$E/bins.ls"
step regen python3 scripts/regen_vpr.py --out "$O/b2-vpr" --cerastes build/cerastes -j 24
step vprdiff python3 scripts/vprdiff.py "$O/base-vpr" "$O/b2-vpr"
step rejections python3 scripts/rejections.py "$O/b2-rejections.txt" --base "$O/base-rejections.txt" -j 24
step rejtexts python3 internal/pending/m4.5f5/s4/tools/rejtexts.py "$O/b2-rej-out" build -j 24
# shellcheck disable=SC2046
step tests python3 "$E/timed.py" -v -j 12 $(cat "$E/new-tests.txt")
rm -rf build/vir-selftest-b2
mkdir -p build/vir-selftest-b2
step selftest build/cerastes-vir-selftest build/vir-selftest-b2
# shellcheck disable=SC2086
step lint-selftest python3 scripts/lint_viper.py build/vir-selftest-b2/*.vpr
new_vpr=()
while IFS= read -r t; do
    for f in "$O/b2-vpr/$t".*.vpr; do
        [ -e "$f" ] && new_vpr+=("$f")
    done
done < "$E/new-tests.txt"
printf '%s\n' "${new_vpr[@]}" > "$E/new-vpr.txt"
step lint-new python3 scripts/lint_viper.py "${new_vpr[@]}"
echo ALL >> "$E/steps.txt"
