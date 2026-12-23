#!/usr/bin/env bash
# usage (inside the container): step.sh base|merge|tip [sub-step ...]
# cerastes's outputs with the pin's build (base), or with the fork tree /work/compiler at the merge or at the
# assembled tip (both build/override).  Sub-steps default to all of the phase's; J is the job count (default 12).
# Nothing is removed: every output directory of a phase must be new.
set -u
phase=${1:?usage: step.sh base|merge|tip [sub-step ...]}
shift
cd /work/cerastes || exit 1
O=build/m5b
mkdir -p "$O/logs"
J=${J:-12}
export CERASTES_JOBS=1 CERASTES_BUILD_JOBS=$J
case $phase in
    base) B=build; want=""; unset CERASTES_EDG_SRC ;;
    merge) B=build/override; want=81af5f444b538721051b04bc1e7f3ee4849d63d7; export CERASTES_EDG_SRC=/work/compiler ;;
    tip) B=build/override; want=e5e358c3a939bdb5b7db4ce4ed52e27b35c1862e; export CERASTES_EDG_SRC=/work/compiler ;;
    probe) B=build/override; want=e5e358c3a939bdb5b7db4ce4ed52e27b35c1862e; export CERASTES_EDG_SRC=/work/compiler ;;
    *) echo "unknown phase $phase" >&2; exit 2 ;;
esac
if [[ -n $want ]]; then
    have=$(git -c safe.directory='*' -C /work/compiler rev-parse HEAD)
    [[ $have == "$want" ]] || { echo "/work/compiler is at $have, not $want" >&2; exit 2; }
fi
steps=("$@")
if [[ ${#steps[@]} -eq 0 ]]; then
    if [[ $phase == base ]]; then
        steps=(boot regen rejections rejtexts extra probes listing)
    else
        steps=(boot regen vprdiff rejections rejtexts extra probes listing goldens oracle)
    fi
fi
step() {
    local name=$1 t0 rc
    shift
    t0=$(date +%s)
    "$@" > "$O/logs/$phase-$name.log" 2>&1
    rc=$?
    printf '%s rc=%s seconds=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" >> "$O/$phase-steps.txt"
    return $rc
}
for s in "${steps[@]}"; do
    case $s in
        boot)
            if [[ $phase == base && ! -x build/cerastes ]]; then
                step boot scripts/bootstrap.sh || exit 1
            else
                step boot scripts/bootstrap.sh --build-only || exit 1
            fi
            cp build/env.sh "$O/env.$phase.sh"
            sha256sum "$B/cerastes" "$B/cerastes-fe" "$B/edg/bin/cpfe" > "$O/$phase-bins.sha256"
            if [[ -n $want ]]; then
                cat "$B/edg/edg-tree.stamp" > "$O/$phase-edg-tree.stamp"
                printf '#!/usr/bin/env bash\nexport CERASTES_EDG_SRC=/work/compiler\nexec /work/cerastes/scripts/cerastes-fe.sh "$@"\n' > build/override/cerastes-fe.sh
                chmod +x build/override/cerastes-fe.sh
            fi ;;
        regen) step regen python3 scripts/regen_vpr.py --out "$O/$phase-vpr" --cerastes "$B/cerastes" -j "$J" ;;
        vprdiff) step vprdiff python3 scripts/vprdiff.py --strict-new "$O/base-vpr" "$O/$phase-vpr" ;;
        rejections)
            if [[ $phase == base ]]; then
                step rejections python3 scripts/rejections.py "$O/base-rejections.txt" -j "$J"
            else
                step rejections python3 scripts/rejections.py "$O/$phase-rejections.txt" --bin-dir build/override --base "$O/base-rejections.txt" -j "$J"
            fi ;;
        rejtexts) step rejtexts python3 internal/pending/m4.5f5/s4/tools/rejtexts.py "$O/$phase-rej-out" "$B" -j "$J" ;;
        extra) step extra python3 "$O/scripts/extra_rej.py" "$O/$phase-extra" "$B" "$J" ;;
        probes) step probes python3 "$O/scripts/probes.py" "$O/probes" "$O/$phase-probes" "$B" 4 ;;
        listing) step listing python3 "$O/scripts/listing.py" "$O/$phase-list" "$J" ;;
        goldens)
            grep -rlE --include='*.c' --include='*.cpp' '^// expect: (golden|frontend-)' tests doc/modules/ROOT/examples \
                | LC_ALL=C sort > "$O/$phase-golden-files.txt"
            mapfile -t files < "$O/$phase-golden-files.txt"
            step goldens python3 scripts/run_tests.py -v -j "$J" "${files[@]}" ;;
        oracle) step oracle python3 scripts/walker_oracle.py ;;
        *) echo "unknown step $s" >&2; exit 2 ;;
    esac
done
echo ALL >> "$O/$phase-steps.txt"
