#!/usr/bin/env bash
# report.sh <log directory>: where the parts of one lane stand (read only)
L=$1
printf 'queue: %s\n' "$(tr '\n' ' ' 2>/dev/null < "$L/queue")"
[[ -e $L/runner.end ]] && printf 'runner ended %s\n' "$(cat "$L/runner.end")"
for log in "$L"/static.log "$L"/long.log "$L"/libcxx.log "$L"/tests-*.log; do
    [[ -e $log ]] || continue
    p=${log##*/}
    p=${p%.log}
    echo "=== part $p at $(cut -c1-10 "$L/$p.commit"): started $(cat "$L/$p.start"), exit and end $(tr '\n' ' ' 2>/dev/null < "$L/$p.exit")"
    grep '^==== ' "$log"
    printf 'PASS lines %s, FAIL lines %s\n' "$(grep -c '^PASS' "$log")" "$(grep -c '^FAIL' "$log")"
    awk '/^FAIL/ { on = 1; print; next } on && /^      / { print; next } { on = 0 }' "$log"
    grep -E 'passed, [0-9]+ failed|check\.sh:' "$log" | tail -20
    echo '--- tail'
    tail -n 4 "$log"
done
