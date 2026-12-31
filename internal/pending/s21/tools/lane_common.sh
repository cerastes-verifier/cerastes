# shellcheck shell=bash
# shellcheck disable=SC2034,SC2029  # used by the sourcing scripts; the arguments are meant to expand here
# Sourced by the lane_*.sh tools of S21 session 2.
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21
S=$W/build/s21/s2
BOX=matt@clang4.cpp.al
LANE=cerastes-lanes/s21
CTR=cerastes-s21
IMAGE=cerastes-e1d:26.04
MUX=(-o BatchMode=yes -o ControlMaster=auto -o "ControlPath=$HOME/.ssh/s21-%C" -o ControlPersist=60 -o ConnectTimeout=20)
lssh() { ssh "${MUX[@]}" "$BOX" "$@"; }
lsync() { rsync -a -z -e "ssh ${MUX[*]}" "$@"; }
# mirror <local absolute path under W> [rsync options]: copy it to the same place under the lane's w/, which the container mounts at W
mirror() {
    local p=$1
    shift
    [[ $p == "$W"/* ]] || { echo "lane: $p is not under $W" >&2; return 1; }
    local r=$LANE/w${p#"$W"}
    if [[ -d $p ]]; then
        lssh "mkdir -p $r" && lsync "$@" "$p/" "$BOX:$r/"
    else
        lssh "mkdir -p $(dirname "$r")" && lsync "$@" -L "$p" "$BOX:$r"
    fi
}
# new_run: a fresh run directory on the box; sets ID (the name under runs/), prints nothing
new_run() { ID=$(date -u +%H%M%S)-$$-$RANDOM; }
put() { scp -q "${MUX[@]}" "$@" "$BOX:$LANE/runs/$ID/"; }
