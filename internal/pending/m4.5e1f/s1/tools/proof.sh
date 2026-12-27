#!/usr/bin/env bash
# proof.sh <name> <checkout with the tests> <frozen name> <jobs>: self-test (and its lint), regeneration (and the corpus lint),
# rejections and raw texts of a frozen binary over a checkout's tests, into s1/<name>.  LINT=0 skips the lints, REJ=0 the rejections.
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f
S=$W/build/m4.5e1f/s1
N=$1
D=$2
F=$S/frozen/$3
J=$4
O=$S/$N
L=$S/$N-logs
mkdir -p "$O" "$L"
# run it from the frozen binary's own checkout: the vlibc_source_fixture tests read no other
cd "$D" || exit 1
export CERASTES_JOBS=1
: > "$O/steps.txt"
step() { local n=$1; shift; local t0; t0=$(date +%s); "$@" > "$L/$n.log" 2>&1; echo "$n rc=$? seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$O/steps.txt"; }
step st "$F/cerastes-vir-selftest" "$O/st"
if [ "${LINT:-1}" = 1 ]; then step st-lint nice -n 5 python3 scripts/lint_viper.py "$O"/st/*.vpr; fi
step regen env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 scripts/regen_vpr.py --out "$O/vpr" --cerastes "$F/cerastes" -j "$J"
if [ "${LINT:-1}" = 1 ]; then step corpus-lint nice -n 5 python3 scripts/lint_viper.py "$O/vpr"; fi
if [ "${REJ:-1}" = 1 ]; then
    step rejections env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 scripts/rejections.py "$O/rejections.txt" --bin-dir "$F" -j "$J"
    step rejtexts env MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$O/rej-out" "$F" -j "$J"
fi
echo ALL >> "$O/steps.txt"
