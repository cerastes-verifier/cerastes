#!/usr/bin/env bash
# boxwatch.sh <n>: ends when the box's check has more than <n> failed results or has ended; prints both
while :; do
  o=$(ssh -o BatchMode=yes -o ConnectTimeout=15 matt@clang4.cpp.al 'cd ~/cerastes-m4.7/base/build 2>/dev/null; echo "F $(grep -c "^FAIL" m47s4-check.log 2>/dev/null)"; [ -s m47s4-check.exit ] && echo "E $(tr "\n" " " < m47s4-check.exit)"' 2>/dev/null)
  f=$(echo "$o" | awk '/^F/{print $2}'); if echo "$o" | grep -q '^E' || [ "${f:-0}" -gt "$1" ]; then break; fi
  sleep 120
done
echo "$o"; ssh -o BatchMode=yes matt@clang4.cpp.al 'cd ~/cerastes-m4.7/base/build; date -u +%T; grep "^====" m47s4-check.log | tail -2; grep -A3 "^FAIL" m47s4-check.log | cut -c1-220 | head -20; tail -2 m47s4-check.log | cut -c1-200; cut -d" " -f1-3 /proc/loadavg'
