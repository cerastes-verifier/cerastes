#!/usr/bin/env bash
# boxwait.sh [failures already seen]: ends when the box's follow-up script says DONE, or when the log holds more failing lines than already seen; prints the state
B=matt@clang4.cpp.al; seen=${1:-0}
while :; do
  o=$(ssh -o ConnectTimeout=20 $B 'cd ~/cerastes-m4.7/base/build; grep -c "^DONE" m47s7-rest.log; cat m47s7-check.log m47s7-part*.log 2>/dev/null | grep -c "FAIL  \|FAILED"; docker inspect -f "{{.State.Status}}" m4.7-s7-check 2>&1 | tail -1' 2>/dev/null) || { sleep 120; continue; }
  d=$(sed -n 1p <<<"$o"); f=$(sed -n 2p <<<"$o"); r=$(sed -n 3p <<<"$o")
  if [ "${d:-0}" != 0 ] || [ "${f:-0}" -gt "$seen" ] || [ "$r" != running ]; then
    ssh $B 'cd ~/cerastes-m4.7/base/build; echo "container: $(docker inspect -f "{{.State.Status}}" m4.7-s7-check 2>&1)"; cat m47s7-check.exit m47s7-rest.log 2>/dev/null; grep "^==== " m47s7-check.log; grep "FAIL  \|FAILED" m47s7-check.log | head -20; tail -4 m47s7-check.log'; exit 0
  fi
  sleep 120
done
