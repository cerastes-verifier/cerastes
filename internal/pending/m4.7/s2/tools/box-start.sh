#!/usr/bin/env bash
# box-start.sh: wait (from this workstation, tracked by the session) until no other session's check.sh runs in a container on the box,
# then start ours once. Looks only at other containers; starts only m4.7-s2-check.
set -uo pipefail
SSH=(ssh -o ConnectTimeout=20 -o BatchMode=yes -i "$HOME/.ssh/id_rsa" matt@clang4.cpp.al)
quiet=0
for _ in $(seq 1 200); do
  r=$("${SSH[@]}" 'n=0; for c in $(docker ps --format "{{.Names}}" | grep -E "^(s11|m4\.6|m4\.7)" | grep -v "^m4.7-s2-check$"); do k=$(docker exec "$c" bash -c "ps -eo args | grep -c \"[c]heck\\.sh\""); n=$((n + k)); done; echo "N=$n"' 2>/dev/null)
  case "$r" in
    *N=0*) quiet=$((quiet + 1)) ;;
    *) quiet=0 ;;
  esac
  if [ "$quiet" -ge 2 ]; then
    "${SSH[@]}" 'date -u; uptime; free -g | sed -n 2p; docker ps --format "{{.Names}} {{.Status}}" | grep -E "s11|m4"; docker exec m4.7-s2-check bash -c "test ! -e /work/cerastes/build/m47s2-check.log" && docker exec -d m4.7-s2-check bash -c "cd /work/cerastes && CERASTES_LONG=1 scripts/check.sh > build/m47s2-check.log 2>&1; echo \$? > build/m47s2-check.exit"; sleep 120; ls -la ~/cerastes-m4.7/base/build/m47s2-check.log; tail -3 ~/cerastes-m4.7/base/build/m47s2-check.log; git -C ~/cerastes-m4.7/base log --oneline -1'
    echo STARTED
    exit 0
  fi
  sleep 180
done
echo "GAVE UP: another check still runs"
exit 1
