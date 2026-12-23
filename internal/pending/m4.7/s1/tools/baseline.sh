#!/usr/bin/env bash
# The M4.7 session 1 baseline at b22e7529, from the side worktree s1/base-wt; at most 3 verifier runs at a time.
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7
S=$W/build/m4.7/s1
B=$S/base-wt
O=$S/base
L=$S/edg-backend
cd "$B" || exit 1
export CERASTES_JOBS=1
step() {
    local name=$1
    shift
    local t0
    t0=$(date +%s)
    "$@" > "$L/$name.log" 2>&1
    local rc=$?
    printf '%s rc=%s seconds=%s done=%s\n' "$name" "$rc" "$(($(date +%s) - t0))" "$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"
}
: > "$O/steps.txt"
rm -rf "$O/st" "$O/vpr" "$O/rej-out"
step st build/cerastes-vir-selftest "$O/st"
step regen python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$S/frozen/base/cerastes" -j 3
# 1 lint JVM beside 2 rejection runs
step st-lint python3 scripts/lint_viper.py "$O/st" &
step rejections python3 scripts/rejections.py "$O/rejections.txt" -j 2
wait
step vpr-lint python3 scripts/lint_viper.py "$O/vpr" &
step rejtexts python3 internal/pending/m4.5f5/s4/tools/rejtexts.py "$O/rej-out" build -j 2
wait
echo ALL >> "$O/steps.txt"
