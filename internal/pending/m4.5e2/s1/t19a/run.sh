cd /work/cerastes
python3 build/e2-t19a/timed_run.py build/e2-t19a/t -v > build/e2-t19a/out.txt 2>&1
echo rc=$? >> build/e2-t19a/out.txt
