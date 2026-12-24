#!/usr/bin/env bash
# boxwait.sh: ends when the box's follow-up script says DONE (green, or red and dealt with), or on the first failing test line; one line per state
B=matt@clang4.cpp.al
while :; do
  o=$(ssh -o ConnectTimeout=20 $B 'cd ~/cerastes-m4.7/base/build; tail -3 m47s6-rest.out | grep -c "^DONE"; cat m47s6-check.exit 2>/dev/null | head -1; grep "^==== " m47s6-check.log | tail -1' 2>/dev/null) || { sleep 120; continue; }
  if [ "$(head -1 <<<"$o")" != 0 ] && [ -n "$(head -1 <<<"$o")" ]; then ssh $B 'cd ~/cerastes-m4.7/base/build; cat m47s6-check.exit m47s6-rest.out; tail -5 m47s6-check.log'; exit 0; fi
  sleep 120
done
