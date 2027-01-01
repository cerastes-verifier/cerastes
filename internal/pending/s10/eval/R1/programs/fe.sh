#!/bin/zsh
# fe.sh <c23|c++20> <file> [extra cerastes-fe options, e.g. --il_display]
# The frozen front end alone, with the driver's own EDG words (vlibc as system directories, as `verify` passes them) plus --remarks:
# every remark, warning and error the front end has for the file.  No Silicon: 0.2 s.
W=/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10
F=$W/build/s10/frozen/eval
mode=$1; file=$2; shift 2
args=("${(@f)$($F/cerastes --cerastes_print_edg_command $mode | grep -v '^-D' | sed -e 's|^-I|--sys_include=|')}")
EDG_BASE=$F/edg-base S10_SHARE=R1 S10_RUNS=3 $W/build/s10/s1/tools/memrun $F/cerastes-fe $args --remarks "$@" $file
