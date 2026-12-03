cd /work/cerastes
python3 build/e2-t19c/timed_run.py build/e2-t19c/t -v > build/e2-t19c/out.txt 2>&1
echo rc=$? >> build/e2-t19c/out.txt
