#!/usr/bin/env bash
# inside the container of the lane (mounted at /lane): viper_mutate.py over the tests of /lane/order.lst (paths under /lane/tree), 4 tests side by side.
# /lane holds bin/ (silicon.jar, z3, jdk), tree/ (scripts, tests with their twins, include/), vpr/ and order.lst.  A test with out/<name>.jsonl is skipped.
export CERASTES_JAVA=/lane/bin/jdk/bin/java SILICON_JAR=/lane/bin/silicon.jar Z3_EXE=/lane/bin/z3 TMPDIR=/lane/tmp HOME=/lane/tmp
mkdir -p /lane/tmp /lane/out
one() { local s n rc; s=$(date +%s); n=$(basename "$1"); [ -f "/lane/out/$n.jsonl" ] && return
  python3 /lane/tree/scripts/viper_mutate.py --vpr-dir /lane/vpr --jobs "${MUT_JOBS:-1}" --out "/lane/out/$n.jsonl.tmp" "/lane/tree/$1" > "/lane/out/$n.log" 2>&1; rc=$?
  grep -q "^skipped" "/lane/out/$n.log" && rc=99; [ $rc = 0 ] && mv "/lane/out/$n.jsonl.tmp" "/lane/out/$n.jsonl"; echo "$n rc=$rc secs=$(($(date +%s)-s)) (clang4)" >> /lane/progress.log; }
i=0
while read -r t; do one "$t" & i=$((i+1)); [ $((i % ${MUT_TESTS:-4})) = 0 ] && wait; done < /lane/order.lst
wait; echo DONE >> /lane/progress.log
