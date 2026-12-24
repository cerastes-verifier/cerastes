S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; T=$S/f2-wt
while kill -0 $(cat $S/audit-r1/run1.pid) 2>/dev/null; do sleep 2; done
$S/audit-r1/run.sh 2 c23 f2 $T/tests/memory/negative/own_deep_payload_root_*.c $T/tests/memory/negative/own_deep_limit_null_test_after_call.c $T/tests/memory/negative/own_deep_limit_root_payload_site.c $(find $T/doc -name lists_owning_second_unset_error.c -o -name permission_payload_shared_error.c)
$S/audit-r1/run.sh 2 c++20 f2 $T/tests/memory/negative/own_deep_payload_root_*.c
