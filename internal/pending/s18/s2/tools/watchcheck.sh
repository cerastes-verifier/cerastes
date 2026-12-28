#!/usr/bin/env bash
# waits for the joint check: prints and ends when it has ended, when a FAIL that is no time limit appears beyond $1 known ones (time limits are counted only), when the container is gone, or after $2 seconds
K=${1:-0}; END=$((SECONDS + ${2:-3300})); B=matt@clang4.cpp.al; bad=0
while (( SECONDS < END )); do
  r=$(ssh -o BatchMode=yes -o ConnectTimeout=20 "$B" 'L=$HOME/cerastes-s18/base/build; run=$(docker inspect -f "{{.State.Running}}" s18-check 2>/dev/null || echo gone); f=$(grep -A1 "^FAIL" $L/s18-check.log | grep -v "^FAIL" | grep -v "^--" | grep -vc "did not finish within"); lost=$(grep -A1 "^FAIL" $L/s18-check.log | grep -c "did not finish within"); p=$(grep -c "^PASS" $L/s18-check.log); s=$(grep "^==== " $L/s18-check.log | tail -1); o=$(docker exec s18-check sh -c "grep -E ^oom_kill /sys/fs/cgroup/memory.events; cat /sys/fs/cgroup/memory.peak" 2>/dev/null | tr "\n" " "); [ -e $L/s18-check.exit ] && x=$(tr "\n" " " < $L/s18-check.exit) || x=-; echo "$run|$f|$p|$s (lost to the time limit: $lost)|$o|$x"' 2>/dev/null)
  if [ -z "$r" ]; then bad=$((bad+1)); (( bad >= 8 )) && { echo "clang4 not reached for 16 minutes"; exit 3; }; sleep 120; continue; fi
  bad=0; IFS='|' read -r run f p s o x <<< "$r"
  if [ "$x" != "-" ]; then echo "ENDED: exit $x; PASS $p FAIL $f; $s; $o"; exit 0; fi
  if [ "$run" != true ]; then echo "CONTAINER $run; PASS $p FAIL $f; $s"; exit 4; fi
  if (( f > K )); then echo "FAIL lines $f (known $K); PASS $p; $s; $o"; ssh -o BatchMode=yes "$B" 'grep -A3 "^FAIL" $HOME/cerastes-s18/base/build/s18-check.log | cut -c1-400 | tail -24'; exit 5; fi
  sleep 120
done
echo "STILL RUNNING: PASS $p FAIL $f; $s; $o"
