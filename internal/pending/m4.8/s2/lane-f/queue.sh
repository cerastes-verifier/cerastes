#!/usr/bin/env bash
# queue.sh <out dir> <jobs> <long jobs> <deadline epoch>: inside cerastes-m4.8-f2.  main, long, libcxx, then the confirmation
# round (every difference, time-out and unmeasured run again, both settings), then the report.  Each step skips what is
# recorded already, so a second start resumes.  `touch <out>/stop` or the deadline ends it between tests.
set -uo pipefail
cd /work/cerastes || exit 1
O=$1 J=$2 LJ=$3 DL=$4
mkdir -p "$O"
echo "queue: started $(date -u +%FT%TZ), -j $J (long $LJ), deadline $(date -u -d "@$DL" +%FT%TZ)"
step() { python3 -u tools/stage2.py --out "$O" "$@"; rc=$?; echo "queue: step $* ended with $rc"; (( rc == 0 )) || exit "$rc"; }
step --part main -j "$J" --deadline "$DL"
# a long test may run for many minutes: none starts in the last half hour
step --part long -j "$LJ" --deadline $((DL - 1800))
step --part libcxx -j "$LJ" --deadline "$DL"
python3 tools/compare.py "$O/results.jsonl" --confirm-list "$O/confirm.list" > "$O/report-round1.txt"
if [[ -s $O/confirm.list ]]; then
    for p in main long libcxx; do
        step --part "$p" --round 2 --list "$O/confirm.list" -j "$LJ" --deadline "$DL"
    done
fi
python3 tools/compare.py "$O/results.jsonl" --confirm-list "$O/confirm-after.list" > "$O/report.txt"
echo "queue: ENDED $(date -u +%FT%TZ)$([[ -e $O/stop ]] && echo ' (stop file)')$([[ $(date +%s) -ge $DL ]] && echo ' (deadline passed)')"
