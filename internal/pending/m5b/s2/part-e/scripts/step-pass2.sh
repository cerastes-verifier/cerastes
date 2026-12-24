#!/usr/bin/env bash
# usage (from a systemd --user unit whose working directory is the lane): [WANT=<fork sha>] step-pass2.sh pin3|tip3 [sub-step ...]  (pass 2: cerastes 876c57f670, pin c8a18a5c47)
# The lane is the worktree m5b-box: build/ at the pin, build/override/ with the fork tree $BOX/compiler at $WANT.
# Outputs under $BOX/out.  The job count is read from $O/jobs before each sub-step (default 8).  Silicon is not run.
set -u
phase=${1:?usage: step-pass2.sh pin3|tip3 [sub-step ...]}
shift
BOX=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
L=$PWD
[[ $L == */worktrees/m5b-box ]] || { echo "run with the working directory set to the lane, not $L" >&2; exit 2; }
O=$BOX/out
mkdir -p "$O/logs" "$O/config"
export CERASTES_JOBS=1 CERASTES_CLANG_MAJOR=21 CERASTES_GCC_MAJOR=16
case $phase in
    pin3) B=build; want=""; unset CERASTES_EDG_SRC ;;
    tip3) B=build/override; want=${WANT:?WANT=<sha> for tip3}; export CERASTES_EDG_SRC=$BOX/compiler ;;
    *) echo "unknown phase $phase" >&2; exit 2 ;;
esac
if [[ -n $want ]]; then
    have=$(git -C "$BOX/compiler" rev-parse HEAD)
    [[ $have == "$want" ]] || { echo "$BOX/compiler is at $have, not $want" >&2; exit 2; }
fi
steps=("$@")
if [[ ${#steps[@]} -eq 0 ]]; then
    if [[ $phase == pin3 ]]; then
        steps=(boot config regen rejections rejtexts extra probes listing oracle readings)
    else
        steps=(boot config regen vprdiff rejections rejtexts extra probes listing oracle readings)
    fi
fi
step() {
    local name=$1 t0 rc
    shift
    t0=$(date +%s)
    "$@" > "$O/logs/$phase-$name.log" 2>&1
    rc=$?
    printf '%s rc=%s seconds=%s jobs=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$J" "$(date -u +%H:%M:%SZ)" >> "$O/$phase-steps.txt"
    return $rc
}
for s in "${steps[@]}"; do
    J=$(cat "$O/jobs" 2>/dev/null || echo 8)
    export CERASTES_BUILD_JOBS=$J
    case $s in
        boot)
            step boot scripts/bootstrap.sh --build-only || { echo FAILED-boot >> "$O/$phase-steps.txt"; exit 1; }
            cp build/env.sh "$O/env.$phase.sh"
            sha256sum "$B/cerastes" "$B/cerastes-fe" "$B/edg/bin/cpfe" > "$O/$phase-bins.sha256"
            cat "$B/edg/edg-tree.stamp" > "$O/$phase-edg-tree.stamp"
            # rejections.py --bin-dir and extra_rej.py need the wrapper of the front end under test
            if [[ -n $want ]]; then
                printf '#!/usr/bin/env bash\nexport CERASTES_EDG_SRC=%s\nexec %s/scripts/cerastes-fe.sh "$@"\n' "$BOX/compiler" "$L" > build/override/cerastes-fe.sh
                chmod +x build/override/cerastes-fe.sh
            fi ;;
        config) step config scripts/cerastes-fe.sh --c++20 --dump_configuration tests/edg-smoke/hello.cpp
                cp "$O/logs/$phase-config.log" "$O/config/$phase.txt" ;;
        regen) step regen python3 scripts/regen_vpr.py --out "$O/$phase-vpr" --cerastes "$B/cerastes" -j "$J" ;;
        vprdiff) step vprdiff python3 scripts/vprdiff.py --strict-new "$O/pin3-vpr" "$O/$phase-vpr" ;;
        rejections)
            export CERASTES_PROBE_NOSILICON=1
            if [[ $phase == pin3 ]]; then
                step rejections python3 scripts/rejections.py "$O/pin3-rejections.txt" -j "$J"
            else
                step rejections python3 "$BOX/scripts/rejections_nosil.py" "$O/$phase-rejections.txt" --bin-dir build/override --base "$O/pin3-rejections.txt" -j "$J"
            fi ;;
        rejtexts) export CERASTES_PROBE_NOSILICON=1
                  step rejtexts python3 internal/pending/m4.5f5/s4/tools/rejtexts.py "$O/$phase-rej-out" "$B" -j "$J" ;;
        extra) export CERASTES_PROBE_NOSILICON=1
               step extra python3 "$BOX/scripts/extra_rej.py" "$O/$phase-extra" "$B" "$J" ;;
        probes) step probes python3 "$BOX/scripts/probes.py" "$BOX/probes" "$O/$phase-probes" "$B" "$J" ;;
        listing) step listing python3 "$BOX/scripts/listing.py" "$O/$phase-list" "$J" ;;
        oracle) step oracle python3 scripts/walker_oracle.py ;;
        readings) step readings python3 "$BOX/scripts/readings.py" "$O/$phase-readings.txt" "$B" "$J" ;;
        *) echo "unknown step $s" >&2; exit 2 ;;
    esac
done
echo ALL >> "$O/$phase-steps.txt"
