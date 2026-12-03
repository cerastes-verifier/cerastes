cd /work/cerastes
python3 build/e2-t13/timed_run.py $(cat build/e2-t13/sample-200.txt) -v > build/e2-t13/out-sample.txt 2>&1
echo rc=$? >> build/e2-t13/out-sample.txt
