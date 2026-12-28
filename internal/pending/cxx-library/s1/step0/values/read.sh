#!/usr/bin/env bash
# usage: read.sh <job>: one reader on one assertion unit; the full log, then the failing rows in <log>.rows.
set -u
V="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
S=$(dirname "$(dirname "$V")")
G=$S/edg-backend-A/g14
job="$1"
case "$job" in
  fe.libcxx) env -C "$V/work" env NOVLIBC=1 nice -n 19 "$S/bin/fe.sh" base-v1 "$V/asserts.libcxx.cpp" > "$V/$job.log" 2>&1 ;;
  fe.s16) env -C "$V/work" env NOVLIBC=1 nice -n 19 "$S/bin/fe.sh" x-s16 "$V/asserts.s16.cpp" > "$V/$job.log" 2>&1 ;;
  fe.s15) env -C "$V/work" env NOVLIBC=1 nice -n 19 "$S/bin/fe.sh" x-s15 "$V/asserts.s15.cpp" > "$V/$job.log" 2>&1 ;;
  fe.s14) env -C "$V/work" env NOVLIBC=1 nice -n 19 "$G/fe14.sh" x-s14 "$V/asserts.s14.cpp" > "$V/$job.log" 2>&1 ;;
  fe.s14c20) env -C "$V/work" env NOVLIBC=1 nice -n 19 "$G/fe14.sh" x-s14c20 "$V/asserts.s14.cpp" > "$V/$job.log" 2>&1 ;;
  verify.*) n=${job#verify.}; lib=${n#x-}; [[ "$n" == base-v1 ]] && lib=libcxx; env -C "$V/work" nice -n 19 "$S/bin/cerastes-$n" verify "$V/asserts.$lib.cpp" --cerastes_verify_selftest=silicon_timeout > "$V/$job.log" 2>&1 ;;
  clang.libcxx) nice -n 19 clang++-21 -stdlib=libc++ -std=c++20 -fsyntax-only -ferror-limit=0 "$V/asserts.libcxx.cpp" > "$V/$job.log" 2>&1 ;;
  clang.s16) nice -n 19 clang++-21 -std=c++20 -fsyntax-only -ferror-limit=0 "$V/asserts.s16.cpp" > "$V/$job.log" 2>&1 ;;
  clang.s15) nice -n 19 clang++-21 --gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15 -std=c++20 -fsyntax-only -ferror-limit=0 "$V/asserts.s15.cpp" > "$V/$job.log" 2>&1 ;;
  gxx.s16) nice -n 19 g++-16 -std=c++20 -fsyntax-only -fmax-errors=0 "$V/asserts.s16.cpp" > "$V/$job.log" 2>&1 ;;
  gxx.s15) nice -n 19 g++-15 -std=c++20 -fsyntax-only -fmax-errors=0 "$V/asserts.s15.cpp" > "$V/$job.log" 2>&1 ;;
  clang.s14) docker exec cxxlib-s1-gcc14 bash -c 'cd /probe && clang++-20 -std=c++20 -fsyntax-only -ferror-limit=0 asserts.s14.cpp' > "$V/$job.log" 2>&1 ;;
  gxx.s14) docker exec cxxlib-s1-gcc14 bash -c 'cd /probe && g++-14 -std=c++20 -fsyntax-only -fmax-errors=0 asserts.s14.cpp' > "$V/$job.log" 2>&1 ;;
esac
echo "$job rc $?"
