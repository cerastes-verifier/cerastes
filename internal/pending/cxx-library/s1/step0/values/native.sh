#!/usr/bin/env bash
# usage: native.sh: compile and run values.cpp with the host's compilers, one output per reader.
set -u
V="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
run() {
  local n="$1"; shift
  if nice -n 19 "$@" -std=c++20 -o "$V/work/$n.bin" "$V/values.cpp" -latomic > "$V/nat-build.$n.log" 2>&1; then
    env -C "$V/work" "$V/work/$n.bin" > "$V/values.$n.out"; echo "$n rc $? rows $(wc -l < "$V/values.$n.out")"
  else
    echo "$n BUILD FAILED (nat-build.$n.log)"
  fi
}
run clang-libcxx clang++-21 -stdlib=libc++
run clang-s16 clang++-21
run clang-s15 clang++-21 --gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15
run gxx-16 g++-16
run gxx-15 g++-15
