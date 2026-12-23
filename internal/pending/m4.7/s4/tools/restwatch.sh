#!/usr/bin/env bash
# restwatch.sh: ends when box-rest.sh is done, or at once when a failing result of the check is not a Silicon time limit; prints both logs' ends
S='ssh -o BatchMode=yes -o ConnectTimeout=15 matt@clang4.cpp.al'
while :; do
  o=$($S 'cd ~/cerastes-m4.7/base/build 2>/dev/null; echo "F $(grep -c "^FAIL" m47s4-check.log) $(grep -A1 "^FAIL" m47s4-check.log | grep -c "Silicon did not finish within")"; grep -x DONE m47s4-rest.log' 2>/dev/null)
  if echo "$o" | grep -qx DONE; then break; fi
  set -- $(echo "$o" | grep '^F'); if [ $# = 3 ] && [ "$2" != "$3" ]; then break; fi
  sleep 90
done
$S 'cd ~/cerastes-m4.7/base/build; date -u +%T; cat m47s4-rest.log | cut -c1-300; grep -A2 "^FAIL" m47s4-check.log | cut -c1-260 | head -30; tail -6 m47s4-check.log | cut -c1-260; tail -12 m47s4-rest-stages.log 2>/dev/null | cut -c1-260; cut -d" " -f1-3 /proc/loadavg'
