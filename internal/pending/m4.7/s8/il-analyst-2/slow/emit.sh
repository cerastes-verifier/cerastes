#!/usr/bin/env bash
# emit <src.c> <out.vpr>: the program the frozen base emits, no Silicon (self-test hook silicon_timeout)
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8
$S/frozen/base/cerastes verify "$1" --std=c23 --cerastes_verify_selftest=silicon_timeout --keep-vpr="$2"
