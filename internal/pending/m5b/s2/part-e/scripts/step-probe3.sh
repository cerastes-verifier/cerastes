#!/usr/bin/env bash
# usage (from a systemd --user unit whose working directory is the lane, built with box/probe-rows.diff):
#   step-probe3.sh <name> (pass 2, baselines tip3-*) <rows: none|P|Pc|A|I|P,A,I|...> [log]
# regen, rejections, the extra runs, probes and the walker listing with CERASTES_PROBE=<rows>; with `log`, CERASTES_EVLOG too.
set -u
name=${1:?name}
rows=${2:?rows}
log=${3:-}
BOX=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
O=$BOX/out
export CERASTES_JOBS=1 CERASTES_EDG_SRC=$BOX/compiler
[[ $rows == none ]] || export CERASTES_PROBE=$rows
B=build/override
J=$(cat "$O/jobs" 2>/dev/null || echo 8)
step() {
    local s=$1 t0 rc
    shift
    if [[ -n $log ]]; then
        mkdir -p "$O/evlog-$name/$s"
        export CERASTES_EVLOG=$O/evlog-$name/$s
    fi
    t0=$(date +%s)
    "$@" > "$O/logs/$name-$s.log" 2>&1
    rc=$?
    printf '%s rc=%s seconds=%s jobs=%s done=%s\n' "$s" "$rc" "$(($(date +%s) - t0))" "$J" "$(date -u +%H:%M:%SZ)" >> "$O/$name-steps.txt"
}
step regen python3 scripts/regen_vpr.py --out "$O/$name-vpr" --cerastes "$B/cerastes" -j "$J"
step vprdiff python3 scripts/vprdiff.py --strict-new "$O/tip3-vpr" "$O/$name-vpr"
export CERASTES_PROBE_NOSILICON=1
step rejections python3 "$BOX/scripts/rejections_nosil.py" "$O/$name-rejections.txt" --bin-dir "$B" --base "$O/tip3-rejections.txt" -j "$J"
step extra python3 "$BOX/scripts/extra_rej.py" "$O/$name-extra" "$B" "$J"
step probes python3 "$BOX/scripts/probes.py" "$BOX/probes" "$O/$name-probes" "$B" "$J"
[[ -n ${NOLIST:-} ]] || step listing python3 "$BOX/scripts/listing.py" "$O/$name-list" "$J"
echo ALL >> "$O/$name-steps.txt"
