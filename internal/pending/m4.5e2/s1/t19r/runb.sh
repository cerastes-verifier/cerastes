cd /work/cerastes
python3 build/e2-t12/timed_run.py tests/memory/ptr_step_global_alias_loop.c tests/memory/negative/ptr_step_global_alias_loop_wrong.c -v > build/e2-t19r/outb.txt 2>&1
echo rc=$? >> build/e2-t19r/outb.txt
