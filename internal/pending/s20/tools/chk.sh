#!/usr/bin/env bash
# chk.sh <ref> <dir> <frozen name> <tests list file>: a detached checkout of a candidate; format, headers, contracts, lint over the tests' Viper
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20; S=$W/build/s20/s1
D=$S/$2; F=$S/frozen/$3; L=$S/orch/$2.log; : > "$L"
[ -d "$D" ] || git -C "$W" worktree add --detach "$D" "$1" >/dev/null 2>&1
git -C "$D" checkout -q --detach "$(git -C "$W" rev-parse "$1")" || exit 1
[ "$(git -C "$D" rev-parse HEAD)" = "$(git -C "$W" rev-parse "$1")" ] || { echo "checkout is not $1"; exit 1; }
git -C "$D" diff --quiet HEAD -- src tests scripts doc internal include || { echo "checkout is not clean"; exit 1; }
echo "checked tree: $(git -C "$D" rev-parse --short HEAD)"
for d in edg silicon vlibc; do [ -L "$D/third_party/$d" ] || { rmdir "$D/third_party/$d" 2>/dev/null; ln -s "$W/third_party/$d" "$D/third_party/$d"; }; done
mkdir -p "$D/build"; for d in edg tools; do [ -e "$D/build/$d" ] || ln -s "$W/build/$d" "$D/build/$d"; done
for b in cerastes cerastes-fe cerastes-vir-selftest; do ln -sfn "$F/$b" "$D/build/$b"; done
sed -e "s#^export CERASTES_ROOT=.*#export CERASTES_ROOT=\"$D\"#" -e "s#^export CERASTES_INCLUDE_DIR=.*#export CERASTES_INCLUDE_DIR=\"$D/include\"#" -e "s#^export CERASTES_FE=.*#export CERASTES_FE=\"$F/cerastes-fe\"#" -e "s#^export CERASTES_VERIFY=.*#export CERASTES_VERIFY=\"$F/cerastes\"#" "$W/build/env.sh" > "$D/build/env.sh"
cd "$D" || exit 1
. build/env.sh
export CERASTES_JOBS=1
step() { local n=$1; shift; "$@" >> "$L" 2>&1; echo "$n rc=$?" | tee -a "$L"; }
step format scripts/format.sh --check
step headers python3 scripts/run_tests.py --check-headers
mapfile -t T < "$4"
step contracts1 python3 scripts/run_contracts.py --sweep --level 1 "${T[@]}"
step contracts2 python3 scripts/run_contracts.py --sweep --level 2 "${T[@]}"
