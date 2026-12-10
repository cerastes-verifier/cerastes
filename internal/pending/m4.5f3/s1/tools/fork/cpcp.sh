#!/usr/bin/env bash
# usage: cpcp.sh out.cpp [cpfe-cp opts] file ; runs the cp_gen_be (C++ -> C++) stock build
D=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork
export EDG_BASE=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork/bases/docker/dev-env/clang
out=$1; shift
exec ${CPFE_CP_BIN:-$D/stock/bin/cpfe-cp} --clang_version=210108 --gen_c_file_name=$out "$@"
