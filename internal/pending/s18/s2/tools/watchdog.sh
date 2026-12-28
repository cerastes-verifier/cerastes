#!/usr/bin/env bash
# S18 session 2 watchdog (after the session before's), every 20 s:
#  1. kills orphaned provers: a z3 of this worktree whose parent is not a java;
#  2. kills orphaned Silicon JVMs: a java of this worktree running silicon.jar whose parent is systemd or init (its starter died), with the java/z3 of its process group that are this worktree's;
#  3. emergency brake: MemAvailable < 2 GiB and SwapFree < 2 GiB -> the same for the largest Silicon java of this worktree (logged).
# A process is this worktree's ONLY when its command line holds "$W/" or its cwd is $W or below it (under_w); nothing else is ever signalled.
# Log: watchdog.log and memory.log next to this script.  Usage: watchdog.sh [seconds] | watchdog.sh --list (signals nothing)
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18
D=$(cd "$(dirname "$0")" && pwd); L=$D/watchdog.log
under_w() {
  local args cwd
  args=$(tr '\0' ' ' < "/proc/$1/cmdline" 2>/dev/null)
  case "$args" in *"$W/"*) return 0;; esac
  cwd=$(readlink "/proc/$1/cwd" 2>/dev/null)
  case "$cwd" in "$W"|"$W"/*) return 0;; esac
  return 1
}
provers() { ps -u "$(id -u)" -o pid=,ppid=,pgid=,etimes=,rss=,comm= | awk '$6 == "z3" || $6 == "java"'; }
# kill_ours <java pid> <pgid>: the java, and every z3/java of its group that is this worktree's
kill_ours() {
  local p g comm
  while read -r p g comm; do
    [ "$g" = "$2" ] || continue
    case "$comm" in z3|java) if under_w "$p"; then kill -KILL "$p" 2>/dev/null; fi ;; esac
  done < <(ps -u "$(id -u)" -o pid=,pgid=,comm=)
  kill -KILL "$1" 2>/dev/null
}
if [ "${1:-}" = --list ]; then
  while read -r pid ppid pgid etimes rss comm; do
    if under_w "$pid"; then o=OURS; else o=other; fi
    echo "$o $comm pid $pid ppid $ppid pgid $pgid cwd $(readlink "/proc/$pid/cwd" 2>/dev/null)"
  done < <(provers)
  exit 0
fi
end=$(( $(date +%s) + ${1:-50400} ))
echo "$(date -u +%FT%TZ) start pid $$" >> "$L"
while [ "$(date +%s)" -lt "$end" ]; do
  while read -r pid ppid pgid etimes rss comm; do
    under_w "$pid" || continue
    pc=$(ps -o comm= -p "$ppid" 2>/dev/null)
    case "$comm" in
      z3) if [ "$pc" != "java" ]; then kill -KILL "$pid" 2>/dev/null && echo "$(date -u +%FT%TZ) killed orphan z3 $pid (parent $ppid:$pc) age ${etimes}s rss $((rss/1024))MB" >> "$L"; fi ;;
      java) case "$(tr '\0' ' ' < "/proc/$pid/cmdline" 2>/dev/null)" in *silicon.jar*) ;; *) continue;; esac
            if [ "$pc" = "systemd" ] || [ "$ppid" = "1" ]; then kill_ours "$pid" "$pgid"; echo "$(date -u +%FT%TZ) killed orphan silicon java $pid pgid $pgid (parent $ppid:$pc) age ${etimes}s rss $((rss/1024))MB" >> "$L"; fi ;;
    esac
  done < <(provers)
  ma=$(awk '/MemAvailable/ {print int($2/1024)}' /proc/meminfo); sf=$(awk '/SwapFree/ {print int($2/1024)}' /proc/meminfo)
  best=""; bpg=""; brss=0; nj=0
  while read -r pid ppid pgid etimes rss comm; do
    [ "$comm" = java ] || continue
    under_w "$pid" || continue
    case "$(tr '\0' ' ' < "/proc/$pid/cmdline" 2>/dev/null)" in *silicon.jar*) ;; *) continue;; esac
    nj=$((nj + 1))
    if [ "$rss" -gt "$brss" ]; then best=$pid; bpg=$pgid; brss=$rss; fi
  done < <(provers)
  echo "$(date -u +%FT%TZ) avail ${ma}MB swapfree ${sf}MB silicon-of-ours ${nj}" >> "$D/memory.log"
  if [ "$ma" -lt 2048 ] && [ "$sf" -lt 2048 ] && [ -n "$best" ]; then
    kill_ours "$best" "$bpg"
    echo "$(date -u +%FT%TZ) EMERGENCY: avail ${ma}MB swapfree ${sf}MB: killed largest silicon java of ours $best pgid $bpg rss $((brss/1024))MB" >> "$L"
  fi
  sleep 20
done
echo "$(date -u +%FT%TZ) end" >> "$L"
