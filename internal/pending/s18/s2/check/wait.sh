#!/usr/bin/env bash
# wait.sh [seconds]: the check's waiter, read only on both machines.  It ends when a part ends, a FAIL line not yet in
# seen-fails appears, a unit is gone with no exit file, S15's e3-check is idle or gone while clang4 has no part of ours, or
# after <seconds> (default 3300).  Local parts are read every 60 s, clang4 every 5 minutes; samples go to wait-samples.log.
set -u
D=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/edg-backend-check
L=$D/local-logs
limit=${1:-3300}
touch "$D/seen-fails" "$D/seen-ends"
events=

note() { events+="$1"$'\n'; }
# one line per event key: told once
ended() { grep -qxF "$1" "$D/seen-ends" || { echo "$1" >> "$D/seen-ends"; note "ENDED $1"; }; }
failed() { grep -qxF "$1" "$D/seen-fails" || { echo "$1" >> "$D/seen-fails"; note "$1"; }; }

local_look() {
    local s p log line
    for s in "$L"/static.start "$L"/tests-*.start; do
        [[ -e $s ]] || continue
        p=${s##*/}; p=${p%.start}; log=$L/$p.log
        while IFS= read -r line; do
            [[ -z $line ]] || failed "local $p $line"
        done < <(grep -E '^FAIL|check\.sh: (NOT|error|.*failed)|^error:|Traceback' "$log" 2>/dev/null)
        if [[ -e $L/$p.exit ]] && (( $(wc -l < "$L/$p.exit") >= 2 )); then
            ended "local $p"
        elif [[ -z $(systemctl --user list-units --no-legend --state=active,activating "cerastes-s18-check-*-$p.service" | awk '{print $1}') ]]; then
            sleep 2
            [[ -e $L/$p.exit ]] || failed "local $p unit gone with no exit file"
        fi
    done
}

box_look() {
    local out line
    out=$(ssh -o BatchMode=yes -o ConnectTimeout=30 -i /home/matt/.ssh/id_rsa matt@clang4.cpp.al bash -s <<'EOF'
for lane in base:s18-check b2:s18-check2; do
  L=$HOME/cerastes-s18/${lane%:*} C=${lane#*:}
  [[ -d $L && -n $(docker ps -q --filter name="^$C\$") ]] || continue
  running=0
  for s in "$L"/build/s18-long.start "$L"/build/s18-static.start "$L"/build/s18-tests-*.start; do
    [[ -e $s ]] || continue
    p=${s##*/s18-}; p=${p%.start}; log=$L/build/s18-$p.log
    if [[ -e $L/build/s18-$p.exit ]] && (( $(wc -l < "$L/build/s18-$p.exit") >= 2 )); then echo "END $p"; else running=1; fi
    echo "COUNT $p pass $(grep -c '^PASS' "$log") fail $(grep -c '^FAIL' "$log") stage $(grep '^==== ' "$log" | tail -1)"
    grep -E '^FAIL|check\.sh: (NOT|error|.*failed)|^error:|Traceback' "$log" | sed "s/^/BAD $p /"
  done
  docker exec "$C" sh -c 'echo MEM '"$C"' $(cat /sys/fs/cgroup/memory.current) $(grep "^oom_kill " /sys/fs/cgroup/memory.events)'
  if (( running == 1 )) && ! docker top "$C" -eo pid,args | grep -q 'scripts/check.sh'; then echo "NOCHECK $C"; fi
done
echo "LOAD $(cut -d' ' -f1-3 /proc/loadavg) AVAIL $(free -g | awk '/^Mem:/ {print $7}')G"
EOF
    ) || { echo "$(date -u +%T) clang4 look failed" >> "$D/wait-samples.log"; return; }
    { date -u +%FT%TZ; grep -E '^(COUNT|LOAD|MEM)' <<<"$out"; } >> "$D/wait-samples.log"
    while IFS= read -r line; do
        case $line in
            'END '*) ended "clang4 ${line#END }" ;;
            'BAD '*) failed "clang4 ${line#BAD }" ;;
            'NOCHECK '*) failed "clang4 ${line#NOCHECK }: a part has no exit file and no check.sh runs" ;;
        esac
    done <<<"$out"
}

start=$SECONDS
i=0
while (( SECONDS - start < limit )); do
    local_look
    (( i % 5 != 0 )) || box_look
    echo "$(date -u +%FT%TZ) java $(pgrep -c java) avail $(free -g | awk '/^Mem:/ {print $7}')G $(for s in "$L"/static.start "$L"/tests-*.start; do [[ -e $s ]] || continue; p=${s##*/}; p=${p%.start}; printf '%s:%s ' "$p" "$(grep -c '^PASS' "$L/$p.log" 2>/dev/null)"; done)" >> "$D/wait-samples.log"
    [[ -z $events ]] || break
    i=$((i + 1))
    sleep 60
done
date -u +%FT%TZ
if [[ -n $events ]]; then printf '%s' "$events"; else echo "no event in $limit s"; fi
tail -8 "$D/wait-samples.log"
