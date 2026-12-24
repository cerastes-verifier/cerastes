#!/usr/bin/env bash
# M4.6 s3 orchestrator watchdog (after the 14:10 New York OOM crash): every 20 s
#  1. kills orphaned provers: a cerastes-pinned z3 whose parent is not a java;
#  2. kills orphaned Silicon JVMs: a java running silicon.jar whose parent is systemd/init (its starter died), with its process group;
#  3. emergency brake: MemAvailable < 2 GiB and SwapFree < 2 GiB -> SIGKILL the process group of the largest Silicon java (logged).
# S12's copy: only processes of this user whose command line names S12's worktree (other sessions are live). Log: watchdog.log next to this script.
D=$(cd "$(dirname "$0")" && pwd); L=$D/watchdog.log
end=$(( $(date +%s) + ${1:-50400} ))
echo "$(date -u +%FT%TZ) start pid $$" >> $L
while [ "$(date +%s)" -lt "$end" ]; do
  while read -r pid ppid pgid etimes rss comm; do
    pc=$(ps -o comm= -p "$ppid" 2>/dev/null)
    args=$(ps -o args= -p "$pid" 2>/dev/null)
    case "$comm" in
      z3*) case "$args" in *"/worktrees/s12/"*) ;; *) continue;; esac
           if [ "$pc" != "java" ]; then kill -KILL "$pid" 2>/dev/null && echo "$(date -u +%FT%TZ) killed orphan z3 $pid (parent $ppid:$pc) age ${etimes}s rss $((rss/1024))MB" >> $L; fi ;;
      java) case "$args" in *"/worktrees/s12/"*silicon*) ;; *) continue;; esac
           if [ "$pc" = "systemd" ] || [ "$ppid" = "1" ]; then kill -KILL -- "-$pgid" 2>/dev/null; kill -KILL "$pid" 2>/dev/null; echo "$(date -u +%FT%TZ) killed orphan silicon java $pid pgid $pgid (parent $ppid:$pc) age ${etimes}s rss $((rss/1024))MB" >> $L; fi ;;
    esac
  done < <(ps -u "$(id -u)" -o pid=,ppid=,pgid=,etimes=,rss=,comm= | awk '$6 ~ /^(z3|java)/')
  ma=$(awk '/MemAvailable/ {print int($2/1024)}' /proc/meminfo); sf=$(awk '/SwapFree/ {print int($2/1024)}' /proc/meminfo)
  nj=$(pgrep -u "$(id -u)" -c -f 'silicon.jar' 2>/dev/null)
  echo "$(date -u +%FT%TZ) avail ${ma}MB swapfree ${sf}MB silicon ${nj}" >> $D/memory.log
  if [ "$ma" -lt 2048 ] && [ "$sf" -lt 2048 ]; then
    read -r bpid bpgid brss < <(ps -u "$(id -u)" -o pid=,pgid=,rss=,args= | awk '/\/worktrees\/s12\/.*silicon\.jar/ && !/awk/ {print $1, $2, $3}' | sort -k3 -rn | head -1)
    if [ -n "$bpid" ]; then kill -KILL -- "-$bpgid" 2>/dev/null; kill -KILL "$bpid" 2>/dev/null; echo "$(date -u +%FT%TZ) EMERGENCY: avail ${ma}MB swapfree ${sf}MB: killed largest silicon java $bpid pgid $bpgid rss $((brss/1024))MB ($(ps -o args= -p $bpid 2>/dev/null | cut -c1-200))" >> $L; fi
  fi
  sleep 20
done
echo "$(date -u +%FT%TZ) end" >> $L
