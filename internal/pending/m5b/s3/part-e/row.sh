#!/usr/bin/env bash
# The probe row "Pc + A" at the tip.  usage (working directory: the lane, its build/override built with probe-rows.diff
# applied on top of the lane switches): row.sh <name> <rows, e.g. Pc,A> [log]
# regen, rejections, the extra runs, probes and the walker listing with CERASTES_PROBE=<rows>; with `log`, CERASTES_EVLOG too.
set -u
name=${1:?name}
rows=${2:?rows}
log=${3:-}
BOX=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
O=$BOX/out
export CERASTES_JOBS=1 CERASTES_EDG_SRC=$BOX/compiler CERASTES_PROBE_NOSILICON=1 CERASTES_CLANG_MAJOR=21 CERASTES_GCC_MAJOR=16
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
    printf '%s rc=%s seconds=%s jobs=%s load-after=%s done=%s\n' "$s" "$rc" "$(($(date +%s) - t0))" "$J" \
        "$(cut -d' ' -f1 /proc/loadavg)" "$(date -u +%H:%M:%SZ)" >> "$O/$name-steps.txt"
}
step regen python3 scripts/regen_vpr.py --out "$O/$name-vpr" --cerastes "$B/cerastes" -j "$J"
step vprdiff python3 scripts/vprdiff.py --strict-new "$O/${BASE:-tip4}-vpr" "$O/$name-vpr"
step rejections python3 "$BOX/scripts/rejections_nosil.py" "$O/$name-rejections.txt" --bin-dir "$B" --base "$O/${BASE:-tip4}-rejections.txt" -j "$J"
step extra python3 "$BOX/scripts/extra_rej.py" "$O/$name-extra" "$B" "$J"
step probes python3 "$BOX/scripts/probes.py" "$BOX/probes" "$O/$name-probes" "$B" "$J"
[[ -n ${NOLIST:-} ]] || step listing python3 "$BOX/scripts/listing.py" "$O/$name-list" "$J"
echo ALL >> "$O/$name-steps.txt"
