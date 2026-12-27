#!/usr/bin/env bash
# T-I in parts; the job count of each part follows the load (14 below 24, else 6; we use 12 or 6)
D=$(dirname "$(readlink -f "$0")")
for f in "$D"/parts/p??; do
    out=$f.tsv
    [ -f "$f.done" ] && continue
    load=$(awk '{printf "%d", $1}' /proc/loadavg)
    if [ "$load" -lt 14 ]; then j=12; else j=6; fi
    echo "$(basename "$f") load=$load jobs=$j $(date +%T)"
    nice -n 10 python3 "$D/tools/ti4.py" --list "$f" --out "$out" --jobs $j && touch "$f.done"
done
echo ALLDONE $(date +%T)
