#!/usr/bin/env bash
# wait.sh [seconds]: ends when a part ends on either lane, a FAIL or check.sh error line not yet told appears, a lane has a
# part with no exit file and nothing running it, or after <seconds> (default 3000).  Read only.
set -u
D=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-check
L=$D/logs/local
limit=${1:-3000}
touch "$D/seen"
events=
note() {
    grep -qxF -- "$1" "$D/seen" && return
    echo "$1" >> "$D/seen"
    events+="$1"$'\n'
}
bad='^FAIL|check\.sh: (NOT|error|.*failed)|^error:|^Traceback|FAILED'
local_look() {
    local s p line
    for s in "$L"/static.start "$L"/tests-*.start; do
        [[ -e $s ]] || continue
        p=${s##*/}
        p=${p%.start}
        while IFS= read -r line; do
            [[ -z $line ]] || note "BAD local $p $(cat "$L/$p.commit" | cut -c1-8) $line"
        done < <(grep -E "$bad" "$L/$p.log" 2>/dev/null | head -20)
        if [[ -e $L/$p.exit ]] && (($(wc -l < "$L/$p.exit") >= 2)); then
            note "END local $p $(cut -c1-8 "$L/$p.commit") status $(head -1 "$L/$p.exit")"
        elif ! systemctl --user -q is-active cerastes-cxxlib-check-run.service; then
            sleep 3
            [[ -e $L/$p.exit ]] || note "BAD local $p: no exit file and no runner unit"
        fi
    done
}
box_look() {
    local out line
    out=$(ssh -o BatchMode=yes -o ConnectTimeout=30 -i /home/matt/.ssh/id_rsa matt@clang4.cpp.al bash -s <<'REMOTE'
bad=$(printf '%s' '^FAIL|check\.sh: (NOT|error|.*failed)|^error:|^Traceback|FAILED')
P=$HOME/cerastes-cxxlib/base/build/cxxlib-parts
running=0
for s in "$P"/static.start "$P"/long.start "$P"/tests-*.start; do
    [[ -e $s ]] || continue
    p=${s##*/}
    p=${p%.start}
    c=$(cut -c1-8 "$P/$p.commit")
    grep -E "$bad" "$P/$p.log" 2>/dev/null | head -20 | sed "s|^|BAD clang4 $p $c |"
    if [[ -e $P/$p.exit ]] && (($(wc -l < "$P/$p.exit") >= 2)); then
        echo "END clang4 $p $c status $(head -1 "$P/$p.exit")"
    else
        running=1
    fi
    echo "COUNT $p pass $(grep -c '^PASS' "$P/$p.log") fail $(grep -c '^FAIL' "$P/$p.log") $(grep '^==== ' "$P/$p.log" | tail -1)"
done
if ((running == 1)) && ! docker top cxxlib-check -eo pid,args | grep -q 'runner.sh'; then echo "BAD clang4: a part has no exit file and no runner runs"; fi
echo "LOAD $(cut -d' ' -f1-3 /proc/loadavg) $(docker exec cxxlib-check sh -c 'grep "^oom_kill " /sys/fs/cgroup/memory.events')"
REMOTE
    ) || {
        echo "$(date -u +%T) clang4 look failed" >> "$D/logs/wait-samples.log"
        return
    }
    { date -u +%FT%TZ; grep -E '^(COUNT|LOAD)' <<<"$out"; } >> "$D/logs/wait-samples.log"
    while IFS= read -r line; do
        case $line in
            'END '* | 'BAD '*) note "$line" ;;
        esac
    done <<<"$out"
}
start=$SECONDS
i=0
while ((SECONDS - start < limit)); do
    local_look
    ((i % 3 != 0)) || box_look
    [[ -z $events ]] || break
    i=$((i + 1))
    sleep 20
done
date -u +%FT%TZ
if [[ -n $events ]]; then printf '%s' "$events"; else echo "no event in $limit s"; fi
tail -n 4 "$D/logs/wait-samples.log"
for s in "$L"/tests-*.start; do
    [[ -e $s ]] || continue
    p=${s##*/}
    p=${p%.start}
    echo "local $p PASS $(grep -c '^PASS' "$L/$p.log") FAIL $(grep -c '^FAIL' "$L/$p.log")"
done
echo "local java $(pgrep -c java) avail $(free -g | awk '/^Mem:/ {print $7}')G"
