#!/usr/bin/env bash
# usage (inside the container): step2.sh base|series   : cerastes's outputs with the pin build (base) or the series build
set -u
phase=$1
cd /work/cerastes || exit 1
O=build/m47s3
mkdir -p "$O/logs"
export CERASTES_JOBS=1 CERASTES_BUILD_JOBS=24
: > "$O/$phase-steps.txt"
step() {
    local name=$1 t0 rc
    shift
    t0=$(date +%s)
    "$@" > "$O/logs/$phase-$name.log" 2>&1
    rc=$?
    printf '%s rc=%s seconds=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" >> "$O/$phase-steps.txt"
    return $rc
}
if [ "$phase" = base ]; then
    unset CERASTES_EDG_SRC
    B=build
    step boot scripts/bootstrap.sh --build-only || exit 1
    cp build/env.sh "$O/env.base.sh"
    sha256sum build/cerastes build/cerastes-fe > "$O/base-bins.sha256"
    step regen python3 scripts/regen_vpr.py --out "$O/base-vpr" --cerastes build/cerastes -j 24
    step rejections python3 scripts/rejections.py "$O/base-rejections.txt" -j 24
else
    export CERASTES_EDG_SRC=/work/compiler
    B=build/override
    step boot scripts/bootstrap.sh --build-only || exit 1
    cp build/env.sh "$O/env.series.sh"
    sha256sum build/override/cerastes build/override/cerastes-fe > "$O/series-bins.sha256"
    printf '#!/usr/bin/env bash\nexport CERASTES_EDG_SRC=/work/compiler\nexec /work/cerastes/scripts/cerastes-fe.sh "$@"\n' > build/override/cerastes-fe.sh
    chmod +x build/override/cerastes-fe.sh
    step regen python3 scripts/regen_vpr.py --out "$O/series-vpr" --cerastes build/override/cerastes -j 24
    step vprdiff python3 scripts/vprdiff.py --strict-new "$O/base-vpr" "$O/series-vpr"
    step rejections python3 scripts/rejections.py "$O/series-rejections.txt" --bin-dir build/override --base "$O/base-rejections.txt" -j 24
fi
step rejtexts python3 internal/pending/m4.5f5/s4/tools/rejtexts.py "$O/$phase-rej-out" "$B" -j 24
step listing python3 "$O/listing.py" "$O/$phase-list" 24
echo ALL >> "$O/$phase-steps.txt"
