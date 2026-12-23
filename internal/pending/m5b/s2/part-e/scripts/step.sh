#!/usr/bin/env bash
# usage (on the old computer): [WANT=<fork sha>] step.sh pin|tip1|tip2 [sub-step ...]
# cerastes's outputs with the pin's build (pin), or with the fork tree $L/compiler at $WANT (build/override).
# Sub-steps default to all of the phase's.  The job count is read from $O/jobs before each sub-step (default 8),
# so it can be lowered while the phase runs.  Every output directory of a phase must be new.  Silicon is not run.
set -u
phase=${1:?usage: step.sh pin|tip1|tip2 [sub-step ...]}
shift
L=$HOME/cerastes-lanes/m5b
cd "$L/base" || exit 1
O=build/m5b/s2
mkdir -p "$O/logs" "$O/config"
export CERASTES_JOBS=1 CERASTES_CLANG_MAJOR=21 CERASTES_GCC_MAJOR=16
case $phase in
    pin) B=build; want=""; unset CERASTES_EDG_SRC ;;
    tip1) B=build/override; want=088182e8b140dc96f2a7355ea4414704054f4628; export CERASTES_EDG_SRC=$L/compiler ;;
    tip2) B=build/override; want=${WANT:?WANT=<sha> for tip2}; export CERASTES_EDG_SRC=$L/compiler ;;
    *) echo "unknown phase $phase" >&2; exit 2 ;;
esac
if [[ -n $want ]]; then
    have=$(git -C "$L/compiler" rev-parse HEAD)
    [[ $have == "$want" ]] || { echo "$L/compiler is at $have, not $want" >&2; exit 2; }
fi
steps=("$@")
if [[ ${#steps[@]} -eq 0 ]]; then
    if [[ $phase == pin ]]; then
        steps=(boot config regen rejections rejtexts extra probes listing oracle)
    else
        steps=(boot config regen vprdiff rejections rejtexts extra probes listing oracle)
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
            if [[ $phase == pin && ! -x build/cerastes ]]; then
                step boot scripts/bootstrap.sh || { echo FAILED-boot >> "$O/$phase-steps.txt"; exit 1; }
            else
                step boot scripts/bootstrap.sh --build-only || { echo FAILED-boot >> "$O/$phase-steps.txt"; exit 1; }
            fi
            cp build/env.sh "$O/env.$phase.sh"
            sha256sum "$B/cerastes" "$B/cerastes-fe" "$B/edg/bin/cpfe" > "$O/$phase-bins.sha256"
            cat "$B/edg/edg-tree.stamp" > "$O/$phase-edg-tree.stamp"
            # rejections.py --bin-dir and extra_rej.py need the wrapper of the front end under test
            if [[ -n $want ]]; then
                printf '#!/usr/bin/env bash\nexport CERASTES_EDG_SRC=%s\nexec %s/scripts/cerastes-fe.sh "$@"\n' "$L/compiler" "$L/base" > build/override/cerastes-fe.sh
                chmod +x build/override/cerastes-fe.sh
            fi ;;
        config) step config scripts/cerastes-fe.sh --c++20 --dump_configuration tests/edg-smoke/hello.cpp
                cp "$O/logs/$phase-config.log" "$O/config/$phase.txt" ;;
        regen) step regen python3 scripts/regen_vpr.py --out "$O/$phase-vpr" --cerastes "$B/cerastes" -j "$J" ;;
        vprdiff) step vprdiff python3 scripts/vprdiff.py --strict-new "$O/pin-vpr" "$O/$phase-vpr" ;;
        rejections)
            if [[ $phase == pin ]]; then
                step rejections python3 scripts/rejections.py "$O/pin-rejections.txt" -j "$J"
            else
                step rejections python3 scripts/rejections.py "$O/$phase-rejections.txt" --bin-dir build/override --base "$O/pin-rejections.txt" -j "$J"
            fi ;;
        rejtexts) step rejtexts python3 internal/pending/m4.5f5/s4/tools/rejtexts.py "$O/$phase-rej-out" "$B" -j "$J" ;;
        extra) step extra python3 "$O/scripts/extra_rej.py" "$O/$phase-extra" "$B" "$J" ;;
        probes) step probes python3 "$O/scripts/probes.py" "$O/probes" "$O/$phase-probes" "$B" "$J" ;;
        listing) step listing python3 "$O/scripts/listing.py" "$O/$phase-list" "$J" ;;
        oracle) step oracle python3 scripts/walker_oracle.py ;;
        *) echo "unknown step $s" >&2; exit 2 ;;
    esac
done
echo ALL >> "$O/$phase-steps.txt"
