#!/usr/bin/env bash
# c5_start.sh <job name> (c4_start.sh for the binary c5) <commands file> <maxjobs> [timeout] [GB]: start a batch on the lane with lane_runner_c4.py,
# detached, and return.  Watch with lane_run.sh wait|fetch <job>; widen with c4_jobs.sh <job> <n>.
set -euo pipefail
S=$(cd "$(dirname "$0")/.." && pwd)
box=matt@clang4.cpp.al
jobs_dir=/work/cerastes/build/s19-jobs
name=${1:?job}; cmds=${2:?commands}; max=${3:?maxjobs}; timeout=${4:-7500}; mem=${5:-12}
[[ "$name" =~ ^[A-Za-z0-9._-]+$ && "$max" =~ ^[0-9]+$ ]] || { echo "c4_start: bad name or maxjobs" >&2; exit 2; }
ex() { ssh -o ServerAliveInterval=30 "$box" "docker exec -i s19-lane bash -c $(printf '%q' "$1")"; }
ex "mkdir -p $jobs_dir && mkdir $jobs_dir/$name"
stage=$(mktemp -d "$S/lane-stage.XXXXXX")
cp "$cmds" "$stage/cmds"
cp "$S/tools/lane_runner_c4.py" "$stage/runner.py"
cp "$S/tools/rt_lane.py" "$stage/"
echo "$max" > "$stage/maxjobs"
for bin in a1 base c5; do
    ex "sed -E 's#^export (CERASTES_FE)=.*#export \\1=\"/work/cerastes/build/s19-bin/$bin/cerastes-fe\"#; s#^export (CERASTES_VERIFY)=.*#export \\1=\"/work/cerastes/build/s19-bin/$bin/cerastes\"#' /work/cerastes/build/env.sh" > "$stage/env_$bin.sh"
done
tar -C "$stage" -cf - . | ex "tar -C $jobs_dir/$name -xf -"
rm -r "${stage:?}"
ex "cd $jobs_dir/$name && { setsid nohup python3 runner.py --job $jobs_dir/$name --bin c5 --timeout $timeout --mem-gb $mem --slots 4 > runner.log 2>&1 < /dev/null & }"
echo "started $name (maxjobs $max, $timeout s and $mem GB a command)"
