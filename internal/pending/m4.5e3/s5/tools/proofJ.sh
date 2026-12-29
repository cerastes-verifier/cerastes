#!/usr/bin/env bash
# proofJ.sh [name=asm] [regeneration jobs=10] [rejection jobs=2]: the ONE proof run of the assembled tree (J plus our parts, in W) against S15's baseline
# S/base (joinJ.sh STEP=base).  Builds W, freezes the three binaries into S/frozen/<name>, then: self-test (files into S/<name>/st), regeneration,
# both lints, the test headers, the raw refusals, and cmpJ.py (the V-0 verdict, S/<name>/verdict.txt).  6 regeneration jobs while S15's local check
# runs, 10 before it.  REGEN_OPTS: further options of regen_vpr.py, if S15's baseline was made with any.
set -euo pipefail
export TMPDIR=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s5/tmp
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3
S=$W/build/m4.5e3/s5
T=$S/tools
N=${1:-asm}
RJ=${2:-10}
VJ=${3:-2}
O=$S/$N
L=$S/$N-logs
F=$S/frozen/$N
[[ -d "$S/base/vpr" && -d "$S/base/rej-out" && -d "$S/base/st" ]] || { echo "proofJ: no baseline in S/base (joinJ.sh STEP=base first)"; exit 1; }
[[ ! -e "$O" && ! -e "$F" ]] || { echo "proofJ: S/$N or S/frozen/$N exists: give another name"; exit 1; }
mkdir -p "$O" "$L" "$F"
flock "$W/build/m4.5e3/build.lock" nice -n 5 cmake --build "$W/build/cmake" -j 12 --target cerastes cerastes-fe cerastes-vir-selftest > "$L/build.log" 2>&1 \
    || { echo "proofJ: BUILD FAILED (S/$N-logs/build.log)"; exit 1; }
for b in cerastes cerastes-fe cerastes-vir-selftest; do cp -L "$W/build/$b" "$F/$b"; done
(cd "$F" && sha256sum cerastes cerastes-fe cerastes-vir-selftest > SHA256SUMS)
# rejections.py wants the front end's wrapper beside the frozen binary; build/env.sh names the live build's front end, so it is named again after it
sed -e "s#^ROOT=.*#ROOT=$W#" -e "s#^\. \"\$ROOT/build/env.sh\"#&\nCERASTES_FE=$F/cerastes-fe#" "$W/scripts/cerastes-fe.sh" > "$F/cerastes-fe.sh"
chmod +x "$F/cerastes-fe.sh"
for l in "CERASTES_FE=$F/cerastes-fe" "ROOT=$W"; do
    grep -qxF "$l" "$F/cerastes-fe.sh" || { echo "proofJ: the wrapper was not written"; exit 1; }
done
echo "assembled tree on $(git -C "$W" rev-parse HEAD) built $(date -u +%FT%TZ) from $W" > "$F/README"
cd "$W" || exit 1
export CERASTES_JOBS=1
step() {
    local n=$1; shift; local t0; t0=$(date +%s); local rc=0
    "$@" > "$L/$n.log" 2>&1 || rc=$?
    echo "$n rc=$rc seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" | tee -a "$O/steps.txt"
}
: > "$O/steps.txt"
step st "$T/memrun" nice -n 5 "$F/cerastes-vir-selftest" "$O/st"
# shellcheck disable=SC2086
step regen nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j "$RJ" ${REGEN_OPTS:-}
step stlint nice -n 5 python3 scripts/lint_viper.py "$O"/st/*.vpr
step vlint nice -n 5 python3 scripts/lint_viper.py "$O/vpr"
step headers python3 scripts/run_tests.py --check-headers
step rejtexts env MEM_ONE=16G "$T/memrun" nice -n 5 python3 "$T/rejtexts.py" "$O/rej-out" "$F" -j "$VJ"
BASE_ROOT=${BASE_ROOT:-/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5/j2-wt:/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15} python3 "$T/cmpJ.py" "$N"
