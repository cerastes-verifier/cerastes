#!/usr/bin/env bash
# fe.sh <16|15|x> <file>: the audited build's front end alone, on the row's command line
. /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3/j3-wt/build/env.sh
V=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3/j3-wt/../../../../third_party/vlibc/include
case $1 in x) L="--sys_include=/usr/lib/llvm-21/include/c++/v1";; *) L="--sys_include=/usr/include/c++/$1 --sys_include=/usr/include/x86_64-linux-gnu/c++/$1 --sys_include=/usr/include/c++/$1/backward";; esac
exec /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3/frozen/j3/cerastes-fe --clang_version=210108 -I$V/vlibc -I$V $L --sys_include=/usr/lib/llvm-21/lib/clang/21/include -I/usr/local/include --sys_include=/usr/include/x86_64-linux-gnu --sys_include=/usr/include --sys_include=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3/j3-wt/include --c++20 --display_error_number --no_wrap_diagnostics --no_colors --incl_suffixes=:: --error_limit=100000 --no_warnings "${@:2}"
