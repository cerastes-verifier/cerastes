cd /work/cerastes
python3 build/e2-t12/timed_run.py tests/memory/ptr_step_owner_alias.c tests/memory/negative/ptr_step_owner_alias_wrong.c tests/memory/ptr_step_main_alias_loop.c tests/memory/negative/ptr_step_main_alias_loop_wrong.c tests/memory/ptr_step_main_null_loop.c tests/memory/negative/ptr_step_main_null_loop_wrong.c tests/memory/ptr_arith_copy_cond.c tests/memory/negative/ptr_arith_copy_cond_wrong.c -v > build/e2-t19r/outa.txt 2>&1
echo rc=$? >> build/e2-t19r/outa.txt
