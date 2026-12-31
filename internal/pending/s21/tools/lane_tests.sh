#!/usr/bin/env bash
# lane_tests.sh <frozen name> <checkout> <list file> <jobs>: scripts/run_tests.py on clang4 over the test files of <list file>
# (one path per line, relative to <checkout>, "tests/..."; '#' starts a comment), with the frozen build <frozen name>
# (pushed if need be), both modes and the native compilers as each header asks.  <checkout> gives tests/ and scripts/.
# The run is named <frozen>-<list file's base name> (RUN= overrides); calling it again resumes it (tests with a pass or fail are
# kept, not-measured ones run again) and refuses if the build or the tree changed.  The box's runner is detached: a killed
# call leaves it running, and the same call attaches again.
#   OUT=<dir>   where the logs come back (default S/lane-runs): <OUT>/<run>/{results.tsv,run.log,out/*.log}
#   NOWAIT=1    start and return        STOP=1  ask the runner to stop before its next test
#   LIMIT=<s>   wall limit of one test (all its runs; default 3600): past it, not measured
# Jobs: the box allows the row 4 from 05:00 to 21:00 UTC and 16 from 21:00 to 05:00 (with a 1-minute load under 130); the runner
# keeps to that over all runs, whatever <jobs> says.  Exit: 0 all pass, 1 a fail, 75 none failed but some not measured, 2 usage.
. "$(dirname "$0")/lane_common.sh"
T=$S/tools
usage() { echo "usage: lane_tests.sh <frozen name> <checkout> <list file> <jobs>" >&2; exit 2; }
[ $# = 4 ] || usage
N=$1 C=$(cd "$2" && pwd -P) L=$3 J=$4
[ -d "$C/tests" ] && [ -d "$C/scripts" ] && [ -f "$L" ] && [[ $J =~ ^[1-9][0-9]*$ ]] || usage
RUN=${RUN:-$N-$(basename "$L" | sed 's/\.[^.]*$//')}
[[ ${LIMIT:-3600} =~ ^[1-9][0-9]*$ ]] || usage
[[ $RUN =~ ^[A-Za-z0-9._-]+$ ]] || { echo "lane_tests: run name '$RUN'" >&2; exit 2; }
R=$LANE/t/$RUN
OUT=${OUT:-$S/lane-runs}/$RUN
mkdir -p "$OUT" || exit 2
fetch() { lsync "$BOX:$R/out" "$BOX:$R/results.tsv" "$BOX:$R/run.log" "$OUT/" 2>/dev/null; }
if [ -n "${STOP:-}" ]; then lssh "touch $R/stop"; exit; fi
list=$(sed -e 's/#.*//' -e 's/[[:space:]]*$//' "$L" | grep -v '^$' | awk '!seen[$0]++')
[ -n "$list" ] || { echo "lane_tests: the list is empty" >&2; exit 2; }
while read -r t; do [ -f "$C/$t" ] || { echo "lane_tests: no file $C/$t" >&2; exit 2; }; done <<<"$list"
alive() { [ "$(lssh "if [ -f $R/lock ] && ! flock -n $R/lock true; then echo yes; fi")" = yes ]; }
key=$( (cat "$S/frozen/$N/SHA256SUMS" && cd "$C" && find tests scripts -type f ! -name '*.pyc' -print0 | LC_ALL=C sort -z | xargs -0 sha256sum) | sha256sum | cut -d' ' -f1)
old=$(lssh "cat $R/key 2>/dev/null")
[ -z "$old" ] || [ "$old" = "$key" ] || { echo "lane_tests: run $RUN was made with another build or tree; give another RUN=" >&2; exit 2; }
if alive; then
    echo "lane_tests: the runner of $RUN is going; attaching"
else
    "$T/lane_push.sh" "$N" || exit 2
    lssh "mkdir -p $R/tree/build $R/out" || exit 2
    lsync --delete --exclude='__pycache__' "$C/tests" "$C/scripts" "$BOX:$R/tree/" || exit 2
    lsync -L "$S/$N-wt/build/env.sh" "$BOX:$R/tree/build/env.sh" || exit 2
    lsync "$T/lane_runner.py" "$BOX:$LANE/bin/" || exit 2
    printf '%s\n' "$list" | lssh "cat > $R/list && echo $key > $R/key && rm -f $R/stop" || exit 2
    lssh "docker exec -d -e TEST_LIMIT_S=${LIMIT:-3600} $CTR bash -c 'exec python3 /lane/bin/lane_runner.py run /lane/t/$RUN $J >> /lane/t/$RUN/run.log 2>&1'" || exit 2
    sleep 5
fi
if [ -n "${NOWAIT:-}" ]; then echo "lane_tests: started $RUN ($BOX:$R)"; exit 0; fi
while alive; do sleep 30; lssh "tail -n 1 $R/run.log" 2>/dev/null; done
fetch
python3 -I "$T/lane_runner.py" summary "$OUT" <(printf '%s\n' "$list")
