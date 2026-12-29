#!/usr/bin/env bash
# waitall.sh: wait.sh again and again, until a BAD line or all ten parts have ended (or 8 hours)
D=$(cd "$(dirname "$0")" && pwd); end=$((SECONDS + 28800))
while ((SECONDS < end)); do
    out=$(bash "$D/wait.sh" 3000); echo "$out" >> "$D/logs/waitall.log"
    if grep -q '^BAD' <<<"$out"; then echo "$out"; exit 1; fi
    n=$(grep -c '^END' "$D/seen")
    if ((n >= 10)); then echo "ALL TEN PARTS ENDED"; grep '^END' "$D/seen"; exit 0; fi
done
echo "time over"; exit 2
