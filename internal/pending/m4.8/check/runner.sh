#!/usr/bin/env bash
# runner.sh <checkout> <log directory> <jobs> [build jobs]: runs the parts named in <log directory>/queue, one at a time, the first line
# first; a line is taken off as its part starts, so the queue can be edited while a part runs.  Each part has <part>.log,
# <part>.start, <part>.commit and <part>.exit (status, then the end time).  It stops at the first part that does not end with
# status 0 (unless its only failures are time limits and each passed alone: check.sh's keep-going), and before the next part when <log directory>/stop exists.
set -u
L=$2
J=$3
# the build stage's -j (ninja's own default on a 172-thread machine would take the whole machine)
BJ=${4:-$J}
S=$(cd "$(dirname "$0")" && pwd)
cd "$1" || exit 1
while [[ ! -e $L/stop ]]; do
    part=$(head -n 1 "$L/queue" 2>/dev/null)
    [[ -n $part ]] || break
    sed -i 1d "$L/queue"
    if [[ -e $L/$part.log ]]; then
        echo "runner.sh: part $part has a log already" >&2
        exit 1
    fi
    long=0
    [[ $part != long ]] || long=1
    git rev-parse HEAD > "$L/$part.commit"
    date -u +%FT%TZ > "$L/$part.start"
    CERASTES_CHECK_KEEP_GOING=1 CERASTES_CHECK_PART=$part CERASTES_LONG=$long CERASTES_JOBS=$J CERASTES_BUILD_JOBS=$BJ PYTHONUNBUFFERED=1 \
        nice -n 10 scripts/check.sh 2>&1 | python3 -u "$S/stamp.py" > "$L/$part.log"
    status=${PIPESTATUS[0]}
    { echo "$status"; date -u +%FT%TZ; } > "$L/$part.exit"
    # red for any reason but time limits that all passed alone: stop
    (( status == 0 )) || grep -q '^check\.sh: NOT green: .* and 0 did not; every later stage was green; the run alone ended with status 0$' "$L/$part.log" || break
done
date -u +%FT%TZ > "$L/runner.end"
