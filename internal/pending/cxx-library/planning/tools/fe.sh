#!/usr/bin/env bash
# usage: fe.sh <config: v1|s16|s15|g16|g15> <file> [extra EDG options...]
# Runs the copied front end with the driver's EDG command line, the C++ library directories replaced.
set -u
S=/tmp/claude-1000/s/094487129815/scratchpad
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b
export EDG_BASE="$W/third_party/edg/bases/docker/dev-env/clang"
cfg="$1"; file="$2"; shift 2
CR=/usr/lib/llvm-21/lib/clang/21/include
emu=(--clang_version=210108)
VL=(); [[ "${NOVLIBC:-0}" == 1 ]] || VL=(-I$W/third_party/vlibc/include/vlibc -I$W/third_party/vlibc/include)
case "$cfg" in
  v1)  cxx=(--sys_include=/usr/lib/llvm-21/include/c++/v1 --sys_include=$CR) ;;
  s16) cxx=(--sys_include=/usr/include/c++/16 --sys_include=/usr/include/x86_64-linux-gnu/c++/16 --sys_include=/usr/include/c++/16/backward --sys_include=$CR) ;;
  s15) cxx=(--sys_include=/usr/include/c++/15 --sys_include=/usr/include/x86_64-linux-gnu/c++/15 --sys_include=/usr/include/c++/15/backward --sys_include=$CR) ;;
  g16) cxx=(--sys_include=/usr/include/c++/16 --sys_include=/usr/include/x86_64-linux-gnu/c++/16 --sys_include=/usr/include/c++/16/backward --sys_include=/usr/lib/gcc/x86_64-linux-gnu/16/include); emu=(--g++ --gnu_version=160001) ;;
  g15) cxx=(--sys_include=/usr/include/c++/15 --sys_include=/usr/include/x86_64-linux-gnu/c++/15 --sys_include=/usr/include/c++/15/backward --sys_include=/usr/lib/gcc/x86_64-linux-gnu/15/include); emu=(--g++ --gnu_version=150200) ;;
  *) echo "bad config $cfg" >&2; exit 9 ;;
esac
exec nice -n 19 "$S/bin/cerastes-fe" "${emu[@]}" \
  ${VL[@]+"${VL[@]}"} \
  "${cxx[@]}" -I/usr/local/include --sys_include=/usr/include/x86_64-linux-gnu --sys_include=/usr/include \
  --sys_include=$W/include --c++20 --display_error_number --no_wrap_diagnostics --no_colors \
  --diag_suppress=61,62,63,39,179,68,69,188,546,940,1305,2803 --no_use_before_set_warnings \
  --diag_error=161,1675 --diag_error=1665 --diag_error=1422,1654,26,3255 --diag_error=144,167 --diag_error=175 \
  --diag_error=pp_value_wraps "$@" "$file"
