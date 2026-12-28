#!/usr/bin/env bash
# proof.sh <tree under b2, or W> <frozen name> <jobs>: VIR self-test, regeneration, rejection record and texts of a frozen build over that tree's tests, into S/proof/<name>.
# Compare two with compare.py <base name> <new name>.  Only on the orchestrator's word: one at a time, up to 40 minutes at 10 jobs, no prover.
set -uo pipefail
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b2
if [[ $1 == W ]]; then D=${S%/build/m5b-keep-written/b2}; else D=$S/$1; fi
F=$S/frozen/$2
export JOBS=$3 CERASTES_JOBS=1
O=$S/proof/$2
mkdir -p "$O/bin" "$O/logs"
ln -sf "$F/cerastes" "$O/bin/cerastes"
ENVSH=$D/build/env.sh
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
cd "$D" || exit 2
step() {
    local name=$1 t0 rc
    shift
    t0=$(date +%s)
    env MEM_ONE=16G "$S/tools/memrun" nice -n 5 "$@" > "$O/logs/$name.log" 2>&1
    rc=$?
    echo "$name rc=$rc seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"
}
if [[ -z ${REGEN_DONE:-} ]]; then
step selftest "$F/cerastes-vir-selftest" "$O/st"
step regen python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j "$JOBS"
fi
step record python3 "$S/tools/proof_c1.py" record "$O/bin" "$O/rejections.txt"
step texts python3 "$S/tools/proof_c1.py" texts "$O/bin" "$O/rej-out"
echo ALL >> "$O/steps.txt"
