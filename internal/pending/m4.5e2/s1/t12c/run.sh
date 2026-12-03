cd /work/cerastes
python3 build/e2-t12c/timed_run.py build/e2-t12c/t -v > build/e2-t12c/out.txt 2>&1
echo rc=$? >> build/e2-t12c/out.txt
