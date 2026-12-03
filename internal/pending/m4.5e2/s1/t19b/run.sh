cd /work/cerastes
python3 build/e2-t19b/timed_run.py build/e2-t19b/t -v > build/e2-t19b/out.txt 2>&1
echo rc=$? >> build/e2-t19b/out.txt
