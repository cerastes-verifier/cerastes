#!/usr/bin/env bash
# m47s2-wait.sh (runs on the box): wait until no other session's check.sh runs in a container here, then start ours once, in
# m4.7-s2-check. Looks only at the others; starts only ours. One instance (flock).
set -uo pipefail
B="$HOME/cerastes-m4.7/base/build"
exec 9> "$B/m47s2-wait.lock"
flock -n 9 || { echo "another instance runs"; exit 2; }
echo $$ > "$B/m47s2-wait.pid"
quiet=0
for _ in $(seq 1 240); do
  n=0; bad=0
  for c in $(docker ps --format '{{.Names}}' | grep -E '^(s11|m4\.6|m4\.7)' | grep -v '^m4.7-s2-check$'); do
    k=$(docker exec "$c" bash -c 'ps -eo args | grep -c "[c]heck\.sh"')
    case "$k" in ''|*[!0-9]*) bad=1 ;; *) n=$((n + k)) ;; esac
  done
  if [ "$n" = 0 ] && [ "$bad" = 0 ]; then quiet=$((quiet + 1)); else quiet=0; fi
  echo "$(date -u +%FT%TZ) others=$n unreadable=$bad quiet=$quiet"
  if [ "$quiet" -ge 2 ]; then
    if [ -e "$B/m47s2-check.log" ]; then echo "NOT STARTED: a log is already there"; exit 3; fi
    docker exec -d m4.7-s2-check bash -c 'cd /work/cerastes && CERASTES_LONG=1 scripts/check.sh > build/m47s2-check.log 2>&1; echo $? > build/m47s2-check.exit'
    echo "$(date -u +%FT%TZ) STARTED at $(git -C "$HOME/cerastes-m4.7/base" rev-parse HEAD)"
    exit 0
  fi
  sleep 180
done
echo "GAVE UP: another check still runs"
exit 1
