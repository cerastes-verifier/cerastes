#!/usr/bin/env bash
# inside the container: five tests side by side, 48 Silicon runs in all
export CERASTES_JAVA=/lane/bin/jdk/bin/java SILICON_JAR=/lane/bin/silicon.jar Z3_EXE=/lane/bin/z3 TMPDIR=/lane/tmp HOME=/lane/tmp
mkdir -p /lane/tmp /lane/out
one() { local s=$(date +%s); python3 /lane/tree/scripts/viper_mutate.py --vpr-dir /lane/vpr --jobs $2 --out /lane/out/$1.c.jsonl.tmp /lane/tree/tests/memory/negative/$1.c > /lane/out/$1.log 2>&1; local rc=$?; grep -q "^skipped" /lane/out/$1.log && rc=99; [ $rc = 0 ] && mv /lane/out/$1.c.jsonl.tmp /lane/out/$1.c.jsonl; echo "$1.c rc=$rc secs=$(($(date +%s)-s)) (clang4)" >> /lane/progress.log; }
one const_mem_arr_range_wrong 4 & one const_mem_arr_two_wrong 24 & one const_mem_arr_range_meet 9 & one const_mem_arr_forall_wrong 5 & one const_mem_arr_loop_forgets_wrong 6 &
wait; echo DONE >> /lane/progress.log
