#!/usr/bin/env bash
# The briefed switch without an agent: when the mutation run's phase 2 is complete (or its container has stopped), stop it and give
# mutate_run.py 48 jobs.  Ends by itself then, after 6 h, or when the file watch-stop exists (never needs a kill).
M=$HOME/cerastes-lanes/m4.8-mutate
U=$HOME/cerastes-lanes/m4.8-mut
for _ in $(seq 720); do
    [[ -e $M/watch-stop ]] && { echo "$(date -u +%FT%TZ) ended by watch-stop"; exit 0; }
    running=$(docker inspect -f '{{.State.Running}}' cerastes-m4.8-mut 2>/dev/null)
    if [[ $running == false ]] || grep -q "mutants 66873/66873" "$U/progress.txt"; then
        [[ $running != true ]] || docker stop -t 30 cerastes-m4.8-mut
        echo 48 > "$M/jobs"
        echo "$(date -u +%FT%TZ) mutation run stopped, jobs 48"
        exit 0
    fi
    sleep 30
done
echo "$(date -u +%FT%TZ) gave up after 6 h"
