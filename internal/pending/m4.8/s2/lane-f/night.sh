#!/usr/bin/env bash
# night.sh: lane F stage 2 on clang4, run from the workstation.  Container cerastes-m4.8-f2 (ours; --init) over the lane
# ~/cerastes-lanes/m4.8; results in the lane's build/stage2/night/.
#   start [jobs=48] [long jobs=24]   refuses while the mutation container runs a workload, or with under 120 GB available;
#                                    also the RESUME: the same command goes on where the records end (removes `stop`).
#   status | stop | kill | fetch | clean
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8
B=matt@clang4.cpp.al
SSH=(ssh -o BatchMode=yes -o ConnectTimeout=30 -i /home/matt/.ssh/id_rsa)
C=cerastes-m4.8-f2
box() { "${SSH[@]}" "$B" bash -s -- "$@"; }
case ${1:-} in
start)
    J=${2:-48} LJ=${3:-24}
    [[ $J =~ ^[1-9][0-9]*$ && $J -le 64 ]] || { echo "jobs: 1 to 64" >&2; exit 1; }
    [[ $LJ =~ ^[1-9][0-9]*$ && $LJ -le 24 ]] || { echo "long jobs: 1 to 24" >&2; exit 1; }
    box "$J" "$LJ" "$C" <<'REMOTE'
set -euo pipefail
J=$1 LJ=$2 C=$3 L=$HOME/cerastes-lanes/m4.8
date -u; uptime; free -g
[[ $(git -C "$L" rev-parse HEAD) == ae00c4b00f* ]] || { echo "the lane is not at ae00c4b00f" >&2; exit 1; }
[[ -f $L/frozen/head/README && -f $L/frozen/head-measure/README ]] || { echo "frozen binaries missing" >&2; exit 1; }
# the mutation run keeps its container running between phases: what counts is whether it runs tools now
busy=$(docker top cerastes-m4.8-mut -eo pid,args 2>/dev/null | grep -cE 'silicon[.]jar|viper_mutate|mutate[.]py|/lane/run[.]py' || true)
(( busy == 0 )) || { echo "cerastes-m4.8-mut has $busy tool processes: stop the mutation run first (test-mutator-M)" >&2; exit 1; }
avail=$(free -g | awk '/^Mem:/{print $7}')
mem=$(( avail - 30 )); (( mem <= 180 )) || mem=180
(( mem >= 120 )) || { echo "only $avail GB available: not started" >&2; exit 1; }
# the deadline: the next 04:50 UTC
dl=$(date -u -d 'today 04:50' +%s); (( dl > $(date +%s) + 600 )) || dl=$(date -u -d 'tomorrow 04:50' +%s)
if [[ -n $(docker ps -aq --filter name="^$C\$") ]]; then
    [[ -z $(docker top "$C" -eo pid,args 2>/dev/null | grep -E 'stage2|queue.sh') ]] || { echo "$C is running a queue already" >&2; exit 1; }
    [[ $(docker inspect -f '{{range .Mounts}}{{.Source}}{{end}}' "$C") == "$L" ]] || { echo "$C mounts another tree" >&2; exit 1; }
    docker rm -f "$C" >/dev/null
fi
docker run -d --init --memory "${mem}g" --memory-swap "${mem}g" --name "$C" -v "$L:/work/cerastes" -e CERASTES_CI_PROFILE=ubuntu-26.04 cerastes-e1d:26.04 sleep infinity >/dev/null
[[ $(docker inspect -f '{{.HostConfig.Init}}' "$C") == true ]] || { echo "$C has no init" >&2; exit 1; }
mkdir -p "$L/build/stage2/night"
rm -f "$L/build/stage2/night/stop"
docker exec -d "$C" bash -c "bash /work/cerastes/tools/queue.sh /work/cerastes/build/stage2/night $J $LJ $dl >> /work/cerastes/build/stage2/night/run.log 2>&1"
sleep 20
echo "started $C with ${mem} GB"; tail -n 4 "$L/build/stage2/night/run.log"
REMOTE
    ;;
status)
    box "$C" <<'REMOTE'
C=$1 O=$HOME/cerastes-lanes/m4.8/build/stage2/night
date -u; uptime; free -g | head -2
[[ -f $O/run.log ]] || { echo "not started yet (no $O/run.log)"; exit 0; }
docker stats --no-stream --format '{{.Name}} cpu {{.CPUPerc}} mem {{.MemUsage}}' "$C" 2>/dev/null || echo "no container $C"
docker exec "$C" sh -c 'grep -E "^oom" /sys/fs/cgroup/memory.events; cat /sys/fs/cgroup/memory.peak' 2>/dev/null | tr '\n' ' '; echo
grep -E '^(queue:|--|[0-9]{4}-)' "$O/run.log" | tail -n 8
tail -n 3 "$O/run.log"
printf 'records %s, differing so far %s, stage2 processes %s\n' "$(wc -l < "$O/results.jsonl")" "$(grep -c DIFFERS "$O/run.log")" "$(docker top "$C" -eo pid,args 2>/dev/null | grep -c 'stage2.py')"
grep DIFFERS "$O/run.log" | tail -n 10
REMOTE
    ;;
stop)
    box <<'REMOTE'
[[ -d $HOME/cerastes-lanes/m4.8/build/stage2/night ]] || { echo "not started: nothing to stop"; exit 0; }
touch "$HOME/cerastes-lanes/m4.8/build/stage2/night/stop" && echo "stop file set: no new test starts; the running ones end (long ones may take minutes)"
REMOTE
    ;;
kill)
    box "$C" <<'REMOTE'
docker kill "$1" && echo "killed $1 (the tests that were running are not recorded; start resumes)"
REMOTE
    ;;
fetch)
    D=$W/build/m4.8/s2/lane-f/night
    mkdir -p "$D"
    "${SSH[@]}" "$B" 'cd cerastes-lanes/m4.8/build/stage2/night && tar cf - results.jsonl run.log report*.txt confirm*.list text 2>/dev/null' | tar xf - -C "$D"
    ls "$D"
    ;;
clean)
    box "$C" <<'REMOTE'
set -euo pipefail
C=$1 L=$HOME/cerastes-lanes/m4.8
[[ -n $(docker ps -aq --filter name="^$C\$") ]] || { echo "no container $C"; exit 0; }
[[ $(docker inspect -f '{{range .Mounts}}{{.Source}}{{end}}' "$C") == "$L" ]] || { echo "$C mounts another tree: not removed" >&2; exit 1; }
# what the container wrote belongs to root: give it back before it goes
docker exec "$C" chown -R "$(id -u):$(id -g)" /work/cerastes/build 2>/dev/null || true
docker rm -f "$C"
REMOTE
    ;;
*) echo "usage: night.sh start [jobs] [long jobs]|status|stop|kill|fetch|clean" >&2; exit 1 ;;
esac
