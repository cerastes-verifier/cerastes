#!/usr/bin/env bash
# rej8.sh <base|c7> <jobs>: the rejection runs of $S/<name>-wt (raw outputs, resumable), then the record derived from them (rejrecord.py).
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5; N=$1
cd "$S/$N-wt" || exit 1
export CERASTES_JOBS=1
mkdir -p "$S/$N-logs"
t0=$(date +%s)
MEM_ONE=16G "$S/tools/memrun" nice -n 10 python3 "$S/tools/rejtexts2.py" "$S/$N/rej-out" build -j "$2" > "$S/$N-logs/rejtexts2.log" 2>&1
echo "rejtexts2 rc=$? seconds=$(($(date +%s) - t0)) done=$(date -u +%H:%M:%SZ)" >> "$S/$N/steps.txt"
python3 "$S/tools/rejrecord.py" "$S/$N-wt" "$S/$N/rej-out" "$S/$N/rejections.txt" > "$S/$N-logs/rejections.log" 2>&1
echo "record rc=$? done=$(date -u +%H:%M:%SZ)" >> "$S/$N/steps.txt"
echo REJ-ALL >> "$S/$N/steps.txt"
