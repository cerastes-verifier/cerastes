#!/usr/bin/env bash
# usage: cp.sh [cpfe opts] file ; runs the FP stock cpfe (no system headers)
D=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork
export EDG_BASE=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork/bases/docker/dev-env/clang
exec ${CPFE_BIN:-$D/stock/bin/cpfe} --clang_version=210108 "$@"
