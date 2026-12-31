#!/usr/bin/env bash
# watchdog.sh <seconds>: the orphan watchdog of S10 s1 (macOS); ends by itself after <seconds>.
# Every 20 s it ends orphans only, and only through stopours.sh (so with all its guards):
#   1. a z3 of this worktree or of the frozen build (the executable lies under <W>/build/) whose parent is not a java;
#   2. a java running a silicon.jar of this worktree whose parent is launchd (pid 1): its starter died.
# It has no emergency brake and touches nothing else.  One line every 20 s goes to S/memory.log (free memory as
# memory_pressure gives it, swap in use, and the count and resident memory of the Silicon JVMs and Z3s of W); what it
# stopped or could not stop goes to S/watchdog.log.
# Start it once, as a background Bash call:  .../build/s10/s1/tools/watchdog.sh 43200
# End it early by ending that call (TaskStop); a second copy refuses to start while one runs.
T=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd -P)
S=$(dirname "$T")
W=${S%/build/*}
[[ "${1:-}" =~ ^[1-9][0-9]*$ ]] || { echo "usage: watchdog.sh <seconds>" >&2; exit 2; }
pidfile="$S/watchdog.pid"
if [ -f "$pidfile" ] && ps -ww -o command= -p "$(cat "$pidfile")" 2>/dev/null | grep -q 'watchdog\.sh'; then
    echo "watchdog: already running (pid $(cat "$pidfile"))" >&2
    exit 1
fi
echo $$ > "$pidfile"
trap 'rm -f "$pidfile"' EXIT
stamp() { date -u +%FT%TZ; }
end=$(($(date +%s) + $1))
echo "$(stamp) start pid $$ for $1 s" >> "$S/watchdog.log"
while [ "$(date +%s)" -lt "$end" ]; do
    snapshot=$(ps -ww -u "$(id -u)" -o pid=,ppid=,rss=,stat=,command=)
    nj=0
    nz=0
    kb=0
    while read -r pid ppid rss stat command; do
        [ -n "$command" ] || continue
        case "$stat" in Z*) continue ;; esac
        exe=${command%% *}
        case "$exe" in
            "$W"/build/*/z3)
                nz=$((nz + 1))
                kb=$((kb + rss))
                parent=$(ps -o comm= -p "$ppid" 2>/dev/null)
                if [ "${parent##*/}" != java ]; then
                    echo "$(stamp) orphan z3 $pid (parent $ppid: ${parent##*/}), rss $((rss / 1024)) MB" >> "$S/watchdog.log"
                    "$T/stopours.sh" "$pid" >> "$S/watchdog.log" 2>&1
                fi
                ;;
            */java)
                case "$command" in *"$W"/*silicon.jar*) ;; *) continue ;; esac
                nj=$((nj + 1))
                kb=$((kb + rss))
                if [ "$ppid" = 1 ]; then
                    echo "$(stamp) orphan silicon java $pid, rss $((rss / 1024)) MB" >> "$S/watchdog.log"
                    "$T/stopours.sh" "$pid" >> "$S/watchdog.log" 2>&1
                fi
                ;;
        esac
    done <<< "$snapshot"
    free=$(memory_pressure -Q 2>/dev/null | sed -n 's/.*free percentage: *//p')
    swap=$(sysctl -n vm.swapusage 2>/dev/null | sed -n 's/.*used = \([^ ]*\).*/\1/p')
    echo "$(stamp) free=$free swap_used=$swap silicon=$nj z3=$nz rss=$((kb / 1024))MB" >> "$S/memory.log"
    sleep 20
done
echo "$(stamp) end" >> "$S/watchdog.log"
