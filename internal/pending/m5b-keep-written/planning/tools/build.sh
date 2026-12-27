#!/usr/bin/env bash
# Prototype build on the old computer (planning spike of m5b-keep-written, 2026-12-26): patched EDG, stock cpfe, then cerastes-fe.
set -u
L=$HOME/cerastes-lanes/keep-written-proto
rm -f "$L/DONE"
{
  patch -p1 -d "$L/edg" < "$L/proto-mixed.diff" &&
  cmake -S "$L/edg" --preset linux-clang-debug -B "$L/edg-build" -DCMAKE_C_COMPILER="$(command -v clang-21)" \
      -DCMAKE_CXX_COMPILER="$(command -v clang++-21)" -DEDG_CPFE_USE_ASAN=OFF -DEDG_BUILD_LIB=OFF \
      "-DEDG_BASE=$L/edg/bases/docker/dev-env/clang" > "$L/edg-cfg.log" 2>&1 &&
  nice -n 10 ninja -j 6 -C "$L/edg-build" cpfe > "$L/edg-build.log" 2>&1 &&
  cmake -S "$L/cerastes" -B "$L/cerastes-build" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER="$(command -v clang++-21)" \
      "-DCERASTES_EDG_SRC=$L/edg" "-DCERASTES_EDG_GEN=$L/edg-build/src/includes" "-DCERASTES_OUTPUT_DIR=$L/out" \
      "-DCERASTES_VLIBC_DIR=$HOME/cerastes-lanes/base/third_party/vlibc" > "$L/cerastes-cfg.log" 2>&1 &&
  nice -n 10 ninja -j 6 -C "$L/cerastes-build" cerastes-fe > "$L/cerastes-build.log" 2>&1
  echo "DONE $? $(date +%H:%M:%S)" > "$L/DONE"
}
