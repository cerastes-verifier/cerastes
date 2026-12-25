#!/usr/bin/env bash
E=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/audit-e
( for f in x1_loaded_struct x2_global x3_array x4_order x5_unreachable x6_check x7_assert x8_loop_inv x9_pp; do echo "$E/run.sh new $E/p3/$f.c"; done
for f in $(cat $E/ten.list); do echo "$E/pair.sh base $f"; echo "$E/pair.sh new $f"; done ) | xargs -P 2 -L 1 bash -c '"$0" "$@"'
echo done > $E/batch4.done
