#!/usr/bin/env bash
# usage: drv.sh <pin|tip> <file>  -- the front end with the options the driver passes (--cerastes_print_edg_command c++20 of the pin's cerastes)
P=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/pin
if [ "$1" = pin ]; then fe=$P/cerastes-fe; else fe=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-5/s4/out/cerastes-fe; fi
mapfile -t opts < <($P/cerastes --cerastes_print_edg_command c++20 | grep -v '^-D__CERASTES__')
[ "$1" = tip ] && opts=("${opts[@]/\/home\/matt\/Documents\/cerastes\/cerastes\/.claude\/worktrees\/m5b\/include//home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst-3/cerastes/include}")
export EDG_BASE=$P/edg-base
exec timeout 300 "$fe" "${opts[@]}" "$2"
