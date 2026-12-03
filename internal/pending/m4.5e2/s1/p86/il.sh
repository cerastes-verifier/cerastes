#!/usr/bin/env bash
# P86 front-end runs with verify mode's EDG options (src/driver/verify_main.cpp, 500-575). Usage: il.sh <file>...
# Each .c file runs in C23 and C++20, each .cpp in C++20; output <f>.<mode>.il and <f>.<mode>.err beside the file.
ROOT="${CERASTES_ROOT:-$PWD}"
common=(--no_use_before_set_warnings --display_error_number --no_wrap_diagnostics --no_colors
        --diag_suppress=61,62,63,39,179,68,69,188,546,940,1305,2803 --diag_error=161,1675 --diag_error=1422,1654,26,3255 --diag_error=175)
for f in "$@"; do
  modes=()
  case "$f" in *.c) modes=(c23 c++20);; *) modes=(c++20);; esac
  for m in "${modes[@]}"; do
    if [[ $m == c23 ]]; then
      opts=(--c23 --diag_suppress=257 --diag_error=1901 --diag_error=42,144,167,513,1162,138)
    else
      opts=(--c++20 --diag_error=144,167)
    fi
    "$ROOT/scripts/cerastes-fe.sh" "${opts[@]}" "${common[@]}" --il_display "$f" >"$f.$m.il" 2>"$f.$m.err"
    echo "$f $m rc=$? il=$(wc -l <"$f.$m.il") err=$(grep -c 'error' "$f.$m.err")"
  done
done
