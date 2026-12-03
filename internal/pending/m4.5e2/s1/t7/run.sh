cd /work/cerastes
python3 build/e2-t7/timed_run.py build/e2-t7/t -v > build/e2-t7/out.txt 2>&1
echo rc=$? >> build/e2-t7/out.txt
