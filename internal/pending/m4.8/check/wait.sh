#!/usr/bin/env bash
# wait.sh [seconds]: the one waiter of the check in parts.  Ends
#   status 0  when all ten parts have ended on one of the two lanes, every one with status 0 at the started commit
#   status 1  at the first FAIL or check.sh error line, part with a status other than 0, or dead runner not yet told
#             (start it again to go on waiting: what it told is kept in check/seen)
#   status 2  after <seconds> (default 21600, six hours) with neither
# Run it in the background.  Read only, on both machines.
set -u
D=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/check
L=$D/logs/local
PARTS=(static long libcxx tests-1-of-7 tests-2-of-7 tests-3-of-7 tests-4-of-7 tests-5-of-7 tests-6-of-7 tests-7-of-7)
limit=${1:-21600}
mkdir -p "$D/logs" "$L"
touch "$D/seen"
[[ -e $D/commit ]] || { echo "wait.sh: no lane was started (no $D/commit)" >&2; exit 1; }
want=$(cat "$D/commit")
events=
declare -A done_at=()
note() {
    grep -qxF -- "$1" "$D/seen" && return
    echo "$1" >> "$D/seen"
    events+="$1"$'\n'
}
# a part that ended: $1 lane, $2 part, $3 status, $4 commit
ended() {
    done_at[$2]="$1 status $3 commit ${4:0:10}"
    [[ $3 == 0 ]] || note "BAD $1 $2 ${4:0:8} ended with status $3"
    [[ $4 == "$want" ]] || note "BAD $1 $2 ran at ${4:0:10}, not at ${want:0:10}"
}
bad='^FAIL|check\.sh: (NOT|error|.*failed)|^error:|^Traceback|FAILED'
local_look() {
    local s p line c
    for s in "$L"/static.start "$L"/long.start "$L"/libcxx.start "$L"/tests-*.start; do
        [[ -e $s ]] || continue
        p=${s##*/}
        p=${p%.start}
        c=$(cat "$L/$p.commit")
        while IFS= read -r line; do
            [[ -z $line ]] || note "BAD local $p ${c:0:8} $line"
        done < <(grep -E "$bad" "$L/$p.log" 2>/dev/null | head -20)
        if [[ -e $L/$p.exit ]] && (($(wc -l < "$L/$p.exit") >= 2)); then
            ended local "$p" "$(head -1 "$L/$p.exit")" "$c"
        elif ! systemctl --user -q is-active cerastes-m48check-run.service; then
            sleep 3
            [[ -e $L/$p.exit ]] || note "BAD local $p: no exit file and no runner unit"
        fi
    done
    # a runner that died between two parts leaves no part without an exit file: parts wait and nothing runs
    if [[ -s $L/queue ]] && ! systemctl --user -q is-active cerastes-m48check-run.service; then
        sleep 3
        [[ -e $L/runner.end ]] || note "BAD local: no runner unit, parts waiting: $(tr '\n' ' ' < "$L/queue")"
    fi
    [[ ! -e $L/runner.end || ! -s $L/queue ]] || note "BAD local: the runner ended ($(cat "$L/runner.end")) with parts waiting: $(tr '\n' ' ' < "$L/queue")"
    (($(df --output=used -BG /tmp | tail -1 | tr -dc '0-9') < 18)) || note "BAD local: /tmp holds more than 18 GB (the runs fail when it is full)"
}
fails=0
box_look() {
    local out line a b c e
    out=$(ssh -o BatchMode=yes -o ConnectTimeout=30 -i /home/matt/.ssh/id_rsa matt@clang4.cpp.al bash -s <<'REMOTE'
bad=$(printf '%s' '^FAIL|check\.sh: (NOT|error|.*failed)|^error:|^Traceback|FAILED')
P=$HOME/cerastes-lanes/m4.8-check/base/build/m48-parts
running=0
for s in "$P"/static.start "$P"/long.start "$P"/libcxx.start "$P"/tests-*.start; do
    [[ -e $s ]] || continue
    p=${s##*/}
    p=${p%.start}
    c=$(cat "$P/$p.commit")
    grep -E "$bad" "$P/$p.log" 2>/dev/null | head -20 | sed "s|^|BAD clang4 $p ${c:0:8} |"
    if [[ -e $P/$p.exit ]] && (($(wc -l < "$P/$p.exit") >= 2)); then
        echo "END clang4 $p $(head -1 "$P/$p.exit") $c"
    else
        running=1
    fi
    echo "COUNT $p pass $(grep -c '^PASS' "$P/$p.log") fail $(grep -c '^FAIL' "$P/$p.log") $(grep '^==== ' "$P/$p.log" | tail -1)"
done
if ((running == 1)) && ! docker top cerastes-m4.8-check -eo pid,args | grep -q 'runner.sh'; then echo "BAD clang4: a part has no exit file and no runner runs"; fi
if [[ ! -e $P/runner.end && -s $P/queue ]] && ! docker top cerastes-m4.8-check -eo pid,args | grep -q 'runner.sh'; then echo "BAD clang4: no runner runs, parts waiting: $(tr '\n' ' ' < "$P/queue")"; fi
if [[ -e $P/runner.end && -s $P/queue ]]; then echo "BAD clang4: the runner ended ($(cat "$P/runner.end")) with parts waiting: $(tr '\n' ' ' < "$P/queue")"; fi
echo "LOAD $(cut -d' ' -f1-3 /proc/loadavg) $(docker exec cerastes-m4.8-check sh -c 'grep "^oom_kill " /sys/fs/cgroup/memory.events; printf "mem-gib %s peak-gib %s" $(($(cat /sys/fs/cgroup/memory.current) >> 30)) $(($(cat /sys/fs/cgroup/memory.peak) >> 30))' | tr '\n' ' ')"
REMOTE
    ) || {
        echo "$(date -u +%T) clang4 look failed" >> "$D/logs/wait-samples.log"
        fails=$((fails + 1))
        ((fails < 10)) || { note "BAD clang4: 10 looks in a row failed (at $(date -u +%T))"; fails=0; }
        return
    }
    fails=0
    { date -u +%FT%TZ; grep -E '^(COUNT|LOAD)' <<<"$out"; } >> "$D/logs/wait-samples.log"
    while IFS= read -r line; do
        case $line in
            'END '*)
                read -r _ a b c e <<<"$line"
                ended "$a" "$b" "$c" "$e"
                ;;
            'BAD '*) note "$line" ;;
        esac
    done <<<"$out"
}
report() {
    local p
    for p in "${PARTS[@]}"; do
        printf '%-13s %s\n' "$p" "${done_at[$p]:-not ended}"
    done
}
start=$SECONDS
i=0
while ((SECONDS - start < limit)); do
    local_look
    ((i % 3 != 0)) || box_look
    [[ -z $events ]] || break
    if ((${#done_at[@]} == ${#PARTS[@]})); then
        date -u +%FT%TZ
        report
        for p in "${PARTS[@]}"; do
            [[ ${done_at[$p]} == *" status 0 "* ]] || { echo "NOT green"; exit 1; }
        done
        echo "all ten parts ended with status 0 at ${want:0:10}"
        exit 0
    fi
    i=$((i + 1))
    sleep 20
done
date -u +%FT%TZ
report
tail -n 6 "$D/logs/wait-samples.log" 2>/dev/null
for s in "$L"/tests-*.start; do
    [[ -e $s ]] || continue
    p=${s##*/}
    p=${p%.start}
    echo "local $p PASS $(grep -c '^PASS' "$L/$p.log") FAIL $(grep -c '^FAIL' "$L/$p.log")"
done
echo "local java $(pgrep -c java) avail $(free -g | awk '/^Mem:/ {print $7}')G"
if [[ -n $events ]]; then printf '%s' "$events"; exit 1; fi
echo "no event in $limit s"
exit 2
