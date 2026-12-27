#!/usr/bin/env bash
# proof-c1.sh <frozen build> <checkout> [<probe build>|none]: Commit 1's proof, the final cut against Step 0's lists of the tip.
#   <frozen build>  a directory with cerastes, cerastes-fe and cerastes-vir-selftest (mkwt.sh's frozen/<name>); its env.sh, or else
#                   the checkout's build/env.sh (mkwt.sh writes that one), says where it was built from
#   <checkout>      the tree the build was made from: its tests, doc and scripts are the ones run.  It must be the build's
#                   CERASTES_ROOT: the fixture directories (vlibc_source_fixture, system_fixture) are compiled in.
#   <probe build>   a directory whose `cerastes` carries the readings switch (proof-c1-probe.sh), for the readings sweep;
#                   `none` or absent: the sweep is NOT RUN and the verdict says so.
# Steps: VIR self-test; regeneration; rejection record, raw texts and the other rejected runs; walker listing; readings; then
# the comparison with proof-c1.expected (EXPECTED=<file> to use another).  No Silicon.  JOBS (12), OUT (build/m5b/p1/proof-c1/<name>).
# Every step goes through memrun.  Exit 0 only if every step ran, no header mismatched and no unexpected difference exists.
set -uo pipefail
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1
T=$S/tools
usage="usage: proof-c1.sh <frozen build> <checkout> [<probe build>|none]"
F=$(cd "${1:?$usage}" && pwd -P) || exit 2
D=$(cd "${2:?$usage}" && pwd -P) || exit 2
P=${3:-none}
[[ $P == none ]] || P=$(cd "$P" && pwd -P) || exit 2
export JOBS=${JOBS:-12} CERASTES_JOBS=1
for f in cerastes cerastes-fe cerastes-vir-selftest; do
    [[ -f $F/$f ]] || { echo "proof-c1.sh: $F/$f is missing" >&2; exit 2; }
done
[[ $P == none || -x $P/cerastes ]] || { echo "proof-c1.sh: $P/cerastes is missing" >&2; exit 2; }
ENVSH=$F/env.sh
[[ -f $ENVSH ]] || ENVSH=$D/build/env.sh
[[ -f $ENVSH ]] || { echo "proof-c1.sh: neither $F/env.sh nor $D/build/env.sh exists" >&2; exit 2; }
root=$(sed -n 's/^export CERASTES_ROOT="\(.*\)"$/\1/p' "$ENVSH")
[[ $(cd "$root" && pwd -P) == "$D" ]] || { echo "proof-c1.sh: $F was built from $root, not from $D" >&2; exit 2; }
O=${OUT:-$S/proof-c1/$(basename "$F")-$(date -u +%Y%m%dT%H%M%SZ)}
[[ ! -e $O ]] || { echo "proof-c1.sh: $O exists" >&2; exit 2; }
mkdir -p "$O/bin" "$O/logs"
EXPECTED=${EXPECTED:-$T/proof-c1.expected}

# the frozen binaries under the names rejections.py wants, and the front end with the flags scripts/cerastes-fe.sh gives it
ln -s "$F/cerastes" "$O/bin/cerastes"
cat > "$O/bin/cerastes-fe.sh" <<EOF
#!/usr/bin/env bash
set -euo pipefail
. "$ENVSH"
includes="\$EDG_CLANG_INCL_SCRAPE"
for arg in "\$@"; do
    [[ "\$arg" =~ ^--c([0-9]+)?\$ ]] && includes="\$EDG_CLANG_CINCL_SCRAPE"
done
sys_includes=()
IFS=: read -r -a dirs <<<"\$includes"
for dir in "\${dirs[@]}"; do
    [[ -n "\$dir" ]] && sys_includes+=("--sys_include=\$dir")
done
sys_includes+=("--sys_include=\$CERASTES_INCLUDE_DIR")
exec "$F/cerastes-fe" --clang_version="\$EDG_CLANG_VER_SCRAPE" "\${sys_includes[@]}" "\$@"
EOF
chmod +x "$O/bin/cerastes-fe.sh"
[[ -f $D/build/env.sh ]] || { echo "proof-c1.sh: $D/build/env.sh is missing" >&2; exit 2; }

cd "$D" || exit 2
failed=()
step() {
    local name=$1 t0 rc
    shift
    t0=$(date +%s)
    env MEM_ONE=16G "$T/memrun" nice -n 5 "$@" > "$O/logs/$name.log" 2>&1
    rc=$?
    echo "== $name rc=$rc seconds=$(($(date +%s) - t0))"
    tail -n 3 "$O/logs/$name.log" | sed 's/^/   /'
    if ((rc != 0)); then
        failed+=("$name(rc=$rc)")
    fi
}
step selftest "$F/cerastes-vir-selftest" "$O/st"
step regen python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j "$JOBS"
# rejections.py's exit 1 is a header mismatch (the record is complete) or a failed run (no record): both fail the proof
step record python3 "$T/proof_c1.py" record "$O/bin" "$O/rejections.txt"
grep -q 'MISMATCH with the header' "$O/logs/record.log" && sed -n '/MISMATCH with the header/,$p' "$O/logs/record.log" | head -40
step texts python3 "$T/proof_c1.py" texts "$O/bin" "$O/rej-out"
step extra python3 "$T/proof_c1.py" extra "$O/bin" "$O/extra"
step listing python3 "$T/proof_c1.py" listing "$O/bin/cerastes-fe.sh" "$O/list"
if [[ $P != none ]]; then
    # the probe build's own checkout (its fixture directories are compiled in), the same revision as $D
    PD=$S/$(basename "$P")-wt
    [[ $(git -C "$PD" rev-parse HEAD) == "$(git -C "$D" rev-parse HEAD)" ]] || { echo "proof-c1.sh: $PD and $D differ" >&2; exit 2; }
    step readings env -C "$PD" CERASTES_PROBE_READINGS=1 CERASTES_PROBE_NOSILICON=1 python3 "$S/edg-backend-e/scripts/readings.py" "$O/readings.txt" "$P" "$JOBS"
fi

echo "== compare (details: $O/compare-<step>.txt)"
readings=1
[[ $P != none ]] || readings=0
READINGS=$readings python3 "$T/proof_c1.py" compare "$O" "$EXPECTED" "$root" "$F"
rc=$?
((rc == 0)) || failed+=("compare")
note=""
[[ $P != none ]] || note=" (the readings sweep was NOT RUN: no probe build)"
if ((${#failed[@]})); then
    echo "PROOF FAILED: ${failed[*]}$note; outputs $O"
    exit 1
fi
echo "PROOF PASSED$note; outputs $O"
