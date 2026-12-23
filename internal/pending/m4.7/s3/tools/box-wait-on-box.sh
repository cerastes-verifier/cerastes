#!/usr/bin/env bash
# m47s3-wait.sh (runs on the box): wait until no other session's check.sh runs in a container here, then build the lane's commit and start our full check once, in m4.7-s3-check.
# Looks only at the others; starts only ours. Jobs: 24 when it can start before 19:20Z; later it waits for the uncapped window (21:00Z to 05:00Z) and uses 64. One instance (flock).
set -uo pipefail
B="$HOME/cerastes-m4.7/base/build"
exec 9> "$B/m47s3-wait.lock"
flock -n 9 || { echo "another instance runs"; exit 2; }
echo $$ > "$B/m47s3-wait.pid"
quiet=0
for _ in $(seq 1 300); do
  n=0; bad=0
  for c in $(docker ps --format '{{.Names}}' | grep -E '^(s[0-9]+|m4\.)' | grep -v '^m4\.7-s3-'); do
    k=$(docker exec "$c" bash -c 'ps -eo args | grep -c "[c]heck\.sh"')
    case "$k" in ''|*[!0-9]*) bad=1 ;; *) n=$((n + k)) ;; esac
  done
  if [ "$n" = 0 ] && [ "$bad" = 0 ]; then quiet=$((quiet + 1)); else quiet=0; fi
  hm=$(date -u +%H%M); jobs=0
  if [ $((10#$hm)) -ge 2100 ] || [ $((10#$hm)) -lt 330 ]; then jobs=64; elif [ $((10#$hm)) -lt 1920 ]; then jobs=24; fi
  echo "$(date -u +%FT%TZ) others=$n unreadable=$bad quiet=$quiet jobs=$jobs load=$(cut -d' ' -f1 /proc/loadavg)"
  if [ "$quiet" -ge 2 ] && [ "$jobs" -gt 0 ]; then
    if [ -e "$B/m47s3-check.log" ]; then echo "NOT STARTED: a log is already there"; exit 3; fi
    docker exec -d -e CERASTES_JOBS="$jobs" m4.7-s3-check bash -c 'cd /work/cerastes && scripts/bootstrap.sh --build-only > build/m47s3-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m47s3-check.log 2>&1; echo $? > build/m47s3-check.exit'
    echo "$(date -u +%FT%TZ) STARTED at $(git -C "$HOME/cerastes-m4.7/base" rev-parse HEAD) with $jobs jobs"
    exit 0
  fi
  sleep 120
done
echo "GAVE UP"
exit 1
