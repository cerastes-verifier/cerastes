#!/usr/bin/env bash
# M5b session 3, Part E.  usage (from a systemd --user unit whose working directory is the lane):
#   [WANT=<full fork sha>] step.sh pin4|tip4 [sub-step ...]
# The lane is the worktree m5b-box: build/ at the pin, build/override/ with the fork tree $BOX/compiler at $WANT.
# The lane's driver carries the two inert switches of apply-switches.py.  Outputs under $BOX/out.  The job count is read
# from $O/jobs before each sub-step (default 8; at most 4 when the load is above 30).  Silicon gives no verdict.
set -u
phase=${1:?usage: step.sh pin4|tip4|tip5|tip6 [sub-step ...]}
shift
BOX=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
S3=$(cd "$BOX/.." && pwd)
L=$PWD
[[ $L == */worktrees/m5b-box ]] || { echo "run with the working directory set to the lane, not $L" >&2; exit 2; }
O=$BOX/out
mkdir -p "$O/logs" "$O/config"
export CERASTES_JOBS=1 CERASTES_CLANG_MAJOR=21 CERASTES_GCC_MAJOR=16
case $phase in
    pin4) B=build; want=""; unset CERASTES_EDG_SRC ;;
    tip4|tip5|tip6) B=build/override; want=${WANT:?WANT=<sha>}; export CERASTES_EDG_SRC=$BOX/compiler ;;
    *) echo "unknown phase $phase" >&2; exit 2 ;;
esac
if [[ -n $want ]]; then
    have=$(git -C "$BOX/compiler" rev-parse HEAD)
    [[ $have == "$want" ]] || { echo "$BOX/compiler is at $have, not $want" >&2; exit 2; }
fi
steps=("$@")
if [[ ${#steps[@]} -eq 0 ]]; then
    if [[ $phase == pin4 ]]; then
        steps=(boot config regen rejections rejtexts extra probes listing oracle readings)
    else
        steps=(boot config regen vprdiff rejections rejtexts extra probes listing oracle readings)
    fi
fi
step() {
    local name=$1 t0 rc load
    shift
    load=$(cut -d' ' -f1 /proc/loadavg)
    t0=$(date +%s)
    "$@" > "$O/logs/$phase-$name.log" 2>&1
    rc=$?
    printf '%s rc=%s seconds=%s jobs=%s load-before=%s load-after=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" \
        "$J" "$load" "$(cut -d' ' -f1 /proc/loadavg)" "$(date -u +%H:%M:%SZ)" >> "$O/$phase-steps.txt"
    return $rc
}
for s in "${steps[@]}"; do
    J=$(cat "$O/jobs" 2>/dev/null || echo 8)
    if (($(cut -d. -f1 /proc/loadavg) > 30 && J > 4)); then
        J=4
    fi
    export CERASTES_BUILD_JOBS=$J
    case $s in
        boot)
            # one of the session's two EDG-build locks is held while EDG is built
            exec 9> "$S3/tools/build.lock.1"
            if ! flock -n 9; then exec 9> "$S3/tools/build.lock.2"; flock 9; fi
            step boot scripts/bootstrap.sh --build-only || { echo FAILED-boot >> "$O/$phase-steps.txt"; exit 1; }
            exec 9>&-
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
        vprdiff) step vprdiff python3 scripts/vprdiff.py --strict-new "$O/pin4-vpr" "$O/$phase-vpr" ;;
        rejections)
            export CERASTES_PROBE_NOSILICON=1
            if [[ $phase == pin4 ]]; then
                step rejections python3 "$BOX/scripts/rejections_nosil.py" "$O/pin4-rejections.txt" -j "$J"
            else
                step rejections python3 "$BOX/scripts/rejections_nosil.py" "$O/$phase-rejections.txt" --bin-dir build/override --base "$O/pin4-rejections.txt" -j "$J"
            fi ;;
        rejtexts) export CERASTES_PROBE_NOSILICON=1
                  step rejtexts python3 internal/pending/m4.5f5/s4/tools/rejtexts.py "$O/$phase-rej-out" "$B" -j "$J" ;;
        extra) export CERASTES_PROBE_NOSILICON=1
               step extra python3 "$BOX/scripts/extra_rej.py" "$O/$phase-extra" "$B" "$J" ;;
        probes) export CERASTES_PROBE_NOSILICON=1
                step probes python3 "$BOX/scripts/probes.py" "$BOX/probes" "$O/$phase-probes" "$B" "$J" ;;
        listing) step listing python3 "$BOX/scripts/listing.py" "$O/$phase-list" "$J" ;;
        oracle) CERASTES_JOBS=$J step oracle python3 scripts/walker_oracle.py ;;
        readings) step readings python3 "$BOX/scripts/readings.py" "$O/$phase-readings.txt" "$B" "$J" ;;
        *) echo "unknown step $s" >&2; exit 2 ;;
    esac
done
echo ALL >> "$O/$phase-steps.txt"
