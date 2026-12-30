#!/usr/bin/env bash
# lane_run.sh run <name> <commands-file> [-i <file or dir>]... [-b <bin>] [-t <seconds per run>] [-m <GB per run>] [-j <slots>]
# lane_run.sh wait <name>        wait up to 3.5 minutes more; fetch the table when done
# lane_run.sh fetch <name>       fetch the table and the logs now
# Commands run on clang4 in the container s19-lane (tools/lane_runner.py says what a command may use); the inputs
# given by -i are copied into the run's directory, where every command starts.  Results: S/lane-runs/<name>/.
# All invocations together hold at most <slots> runs (default 4: the day's limit; more only 21:00-05:00 UTC, by load).
set -euo pipefail
S=$(cd "$(dirname "$0")/.." && pwd)
box=matt@clang4.cpp.al
jobs_dir=/work/cerastes/build/s19-jobs

sub=${1:-}; name=${2:-}
[[ "$sub" =~ ^(run|wait|fetch)$ && "$name" =~ ^[A-Za-z0-9._-]+$ ]] || { sed -n 2,7p "$0" >&2; exit 2; }
shift 2
out=$S/lane-runs/$name

ex() { ssh -o ServerAliveInterval=30 "$box" "docker exec -i s19-lane bash -c $(printf '%q' "$1")"; }

fetch() {
    mkdir -p "$out"
    ex "cd $jobs_dir/$name && tar -cf - cmds table.tsv out \$([ -f done ] && echo done) *.vpr *.vpr.map 2>/dev/null; true" | tar -C "$out" -xf -
}

await() {
    local n
    for n in $(seq 1 21); do
        if ex "test -f $jobs_dir/$name/done" 2>/dev/null; then
            fetch
            cut -f1-6 "$out/table.tsv"
            echo "done: $out (table.tsv, out/<n>.log)"
            return 0
        fi
        sleep 10
    done
    echo "not done after $n looks; finished so far:"
    ex "cut -f1-5 $jobs_dir/$name/table.tsv; tail -3 $jobs_dir/$name/runner.log"
    echo "again: $0 wait $name"
}

case "$sub" in
  wait) await ;;
  fetch) fetch; cut -f1-6 "$out/table.tsv" ;;
  run)
    cmds=${1:?commands file}; shift
    [ -f "$cmds" ] || { echo "lane_run: no file $cmds" >&2; exit 2; }
    inputs=(); bin=base; timeout=900; mem=10; slots=4
    while [ $# -gt 0 ]; do
        case "$1" in
          -i) inputs+=("$2") ;;
          -b) bin=$2 ;;
          -t) timeout=$2 ;;
          -m) mem=$2 ;;
          -j) slots=$2 ;;
          *) echo "lane_run: unknown option $1" >&2; exit 2 ;;
        esac
        shift 2
    done
    ex "mkdir -p /work/cerastes/build/s19-jobs && mkdir $jobs_dir/$name" || { echo "lane_run: run '$name' exists (choose another name)" >&2; exit 2; }
    stage=$(mktemp -d "$S/lane-stage.XXXXXX")
    cp "$cmds" "$stage/cmds"
    for i in "${inputs[@]}"; do cp -r "$i" "$stage/"; done
    cp "$S/tools/lane_runner.py" "$stage/runner.py"
    tar -C "$stage" -cf - . | ex "tar -C $jobs_dir/$name -xf -"
    rm -r "${stage:?}"
    ex "cd $jobs_dir/$name && { setsid nohup python3 runner.py --job $jobs_dir/$name --bin $bin --timeout $timeout --mem-gb $mem --slots $slots > runner.log 2>&1 < /dev/null & }"
    await ;;
esac
