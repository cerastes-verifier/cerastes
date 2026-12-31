#!/usr/bin/env bash
# The row S20's lane on clang4: ~/cerastes-lanes/s20/w there is mounted in the container cerastes-s20 at this worktree's own
# path, so the frozen builds (tool paths are compiled in) run unchanged. See $S/tools/README.
#   lane.sh setup                        lane directory, toolchain files, container (idempotent)
#   lane.sh ship <path>...               copy files or directories under the worktree to the same place in the lane
#   lane.sh ship-frozen <name>           copy frozen/<name> and its checkout <name>-wt (without build/cmake and internal/)
#   lane.sh vpr <jobs> <limit s> <list> [table]              direct Silicon on each .vpr of <list> (one path a line)
#   lane.sh verify <jobs> <limit s> <frozen name> <list> [table]   each .c of <list> in C23 and C++20 with frozen/<name>
#   lane.sh run <command line>           a shell command in the container, in the worktree's path (build/env.sh sourced)
#   lane.sh status                       load, memory, the container, our processes
# vpr and verify ship their own files, wait, print the table (file, mode, outcome, seconds) and copy it to <table>
# (default $S/lane/<mode>-<time>.tsv; the raw outputs stay in the lane, under the table's name). They wait at most
# LANE_WAIT seconds (default 230) and then say how to wait again: lane.sh wait <run id> [table].
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20; S=$W/build/s20/s1; T=$S/tools
BOX=matt@clang4.cpp.al; SSH=(ssh -i "$HOME/.ssh/id_rsa" -o BatchMode=yes -o ConnectTimeout=20)
LANE=cerastes-lanes/s20; LW=/home/matt/$LANE/w; C=cerastes-s20; IMAGE=cerastes-e1d:26.04
box() { "${SSH[@]}" "$BOX" "$@"; }
die() { echo "lane.sh: $*" >&2; exit 2; }

ship() {
  local p abs rel; local -a rels=()
  for p in "$@"; do
    abs=$(realpath -s -- "$p"); [ -e "$abs" ] || die "no such file: $p"
    case "$abs" in "$W"/*) rel=${abs#"$W"/};; *) die "$abs is not under the worktree";; esac
    rels+=("$W/./$rel")
  done
  rsync -azR --exclude='build/cmake/' --exclude='__pycache__/' --exclude='/internal/' --exclude='.git' \
    -e "${SSH[*]}" "${rels[@]}" "$BOX:$LW/"
}

# the requested jobs cut to the box rule: 4 by day (05:00 to 21:00 UTC); at night by its load and memory, at most 12
jobs_for() {
  local req=$1 load nprocs avail hour cap=4
  # shellcheck disable=SC2016
  read -r load nprocs avail hour < <(box 'echo "$(cut -d. -f1 /proc/loadavg) $(nproc) $(free -g | awk "/^Mem/{print \$7}") $(date -u +%H)"')
  hour=$((10#$hour))
  if [ "$hour" -ge 21 ] || [ "$hour" -lt 5 ]; then
    if [ $((nprocs - load)) -ge 64 ] && [ "$avail" -ge 80 ]; then cap=12; elif [ $((nprocs - load)) -ge 24 ] && [ "$avail" -ge 50 ]; then cap=8; fi
  fi
  [ "$req" -lt "$cap" ] && cap=$req
  echo "lane.sh: load $load of $nprocs, $avail GB free, hour $hour UTC: $cap jobs" >&2
  echo "$cap"
}

wait_run() {
  local id=$1 table=$2 end=$(($(date +%s) + ${LANE_WAIT:-230}))
  local rdir="$LW/build/s20/s1/lane/$id"
  while ! box "test -f $rdir/done"; do
    if [ "$(date +%s)" -ge "$end" ]; then
      echo "lane.sh: still running ($(box "wc -l < $rdir/table.tsv; wc -l < $rdir/jobs.lst" | tr '\n' ' '): done, total). Wait again: $T/lane.sh wait $id $table" >&2
      return 75
    fi
    sleep 15
  done
  box "cat $rdir/table.tsv" | cut -f2- | sed "s#$W/##" > "$table"
  cat "$table"
  echo "lane.sh: table in $table; raw outputs in $BOX:$rdir/" >&2
}

start_run() { # mode jobs limit frozen list table
  local mode=$1 jobs=$2 limit=$3 frozen=$4 list=$5 table=$6 id f
  id="$mode-$(date -u +%H%M%S)-$$"
  [ -n "$table" ] || table="$S/lane/$id.tsv"
  mkdir -p "$S/lane"
  : > "$S/lane/$id.lst"
  local -a files=()
  while read -r f; do
    case "$f" in ''|'#'*) continue;; esac
    f=$(realpath -s -- "$f"); files+=("$f"); echo "$f" >> "$S/lane/$id.lst"
  done < "$list"
  [ "${#files[@]}" -gt 0 ] || die "empty list: $list"
  ship "${files[@]}" "$S/lane/$id.lst" "$T/lane_run.sh"
  jobs=$(jobs_for "$jobs")
  box "docker exec -d $C bash -c '$T/lane_run.sh $mode $jobs $limit $frozen $S/lane/$id.lst $S/lane/$id > $S/lane/$id.log 2>&1'"
  echo "lane.sh: started $id (${#files[@]} files)" >&2
  wait_run "$id" "$table"
}

cmd=${1:-}; [ $# -gt 0 ] && shift
case "$cmd" in
  setup)
    box "mkdir -p $LW"
    ship "$W/third_party/silicon/target/scala-2.13/silicon.jar" "$W/third_party/edg/bases" "$W/third_party/vlibc" \
      "$W/build/tools/z3-4.16.0-x64-glibc-2.39" "$W/build/edg/src/includes" "$W/build/env.sh" "$T/lane_run.sh"
    box "docker inspect $C >/dev/null 2>&1 || docker run -d --init --name $C --memory 40g --user \$(id -u):\$(id -g) -e HOME=/tmp -v $LW:$W -w $W $IMAGE sleep infinity >/dev/null; docker start $C >/dev/null; docker inspect -f 'init={{.HostConfig.Init}} mem={{.HostConfig.Memory}} {{.State.Status}}' $C"
    ;;
  ship) [ $# -ge 1 ] || die "ship <path>..."; ship "$@" ;;
  ship-frozen)
    [ $# -eq 1 ] || die "ship-frozen <name>"
    [ -f "$S/frozen/$1/README" ] || die "frozen/$1 is not ready (no README)"
    if [ -d "$S/$1-wt" ]; then ship "$S/frozen/$1" "$S/$1-wt"; else ship "$S/frozen/$1"; fi ;;
  vpr) [ $# -ge 3 ] && [ $# -le 4 ] || die "vpr <jobs> <limit> <list> [table]"; start_run vpr "$1" "$2" - "$3" "${4:-}" ;;
  verify) [ $# -ge 4 ] && [ $# -le 5 ] || die "verify <jobs> <limit> <frozen name> <list> [table]"
    [ -f "$S/frozen/$3/README" ] || die "frozen/$3 is not ready"
    box "test -x $LW/build/s20/s1/frozen/$3/cerastes" || die "ship-frozen $3 first"
    start_run verify "$1" "$2" "$3" "$4" "${5:-}" ;;
  wait) [ $# -ge 1 ] || die "wait <run id> [table]"; wait_run "$1" "${2:-$S/lane/$1.tsv}" ;;
  run) [ $# -ge 1 ] || die "run <command line>"; box "docker exec $C bash -c $(printf '%q' "cd $W && . build/env.sh && $*")" ;;
  status) box "date -u; uptime; free -g | head -2; docker ps --filter name=^$C\$ --format '{{.Names}} {{.Status}}'; docker top $C 2>/dev/null | tail -n +2 | cut -c1-200 | head -20" ;;
  *) die "usage: lane.sh setup|ship|ship-frozen|vpr|verify|wait|run|status" ;;
esac
