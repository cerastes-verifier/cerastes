#!/usr/bin/env bash
# rd.sh E|B <file> [opts]: E = today's erased reading; B = without the shim directory
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s2
k=$1; f=$2; shift 2
a=(cerastes -D__CERASTES__=1 --clang_version=210108)
[ $k = E ] && a+=(--sys_include=$W/third_party/vlibc/include/vlibc)
a+=(--sys_include=$W/third_party/vlibc/include)
case $f in *.c) l=--c23; x=(--diag_suppress=257 --diag_error=1901 --diag_error=42,144,167,513,1162,1828,138);; *) l=--c++20; x=(--diag_error=144,167); a+=(--sys_include=/usr/include/c++/16 --sys_include=/usr/include/x86_64-linux-gnu/c++/16 --sys_include=/usr/include/c++/16/backward);; esac
a+=(--sys_include=/usr/lib/llvm-21/lib/clang/21/include -I/usr/local/include --sys_include=/usr/include/x86_64-linux-gnu --sys_include=/usr/include --sys_include=$S/audit-w2/include $l --display_error_number --no_wrap_diagnostics --no_colors --diag_suppress=61,62,63,39,179,68,69,188,541,546,940,1305,2803 --no_use_before_set_warnings "${x[@]}" --diag_error=161,1675 --diag_error=1665 --diag_error=1422,1654,26,3255 --diag_error=175 --diag_error=pp_value_wraps --incl_suffixes=::)
exec $S/frozen/w2/cerastes --cerastes_preprocess erased "${a[@]}" "$@" -E "$f"
