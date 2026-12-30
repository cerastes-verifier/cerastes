# shellcheck shell=bash
# shellcheck disable=SC2034,SC2029  # used by the sourcing scripts; the arguments are meant to expand here
# Sourced by the lane_*.sh tools of S21 session 1.
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21
S=$W/build/s21/s1
BOX=matt@clang4.cpp.al
LANE=cerastes-lanes/s21
CTR=cerastes-s21
MUX=(-o ControlMaster=auto -o "ControlPath=$HOME/.ssh/s21-%C" -o ControlPersist=60 -o ConnectTimeout=20)
lssh() { ssh "${MUX[@]}" "$BOX" "$@"; }
# new_run: a fresh run directory on the box; sets ID (the name under runs/), prints nothing
new_run() { ID=$(date -u +%H%M%S)-$$-$RANDOM; }
put() { scp -q "${MUX[@]}" "$@" "$BOX:$LANE/runs/$ID/"; }
