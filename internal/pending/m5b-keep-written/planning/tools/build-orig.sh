#!/usr/bin/env bash
# The unpatched twin of the prototype build (same sources but for the one patch), for a like-for-like comparison.
set -u
L=$HOME/cerastes-lanes/keep-written-proto
rm -f "$L/DONE-orig"
{
  rm -rf "$L/edg-orig" && cp -r "$L/edg" "$L/edg-orig" && patch -R -p1 -d "$L/edg-orig" < "$L/proto-mixed.diff" &&
  cmake -S "$L/edg-orig" --preset linux-clang-debug -B "$L/edg-orig-build" -DCMAKE_C_COMPILER="$(command -v clang-21)" \
      -DCMAKE_CXX_COMPILER="$(command -v clang++-21)" -DEDG_CPFE_USE_ASAN=OFF -DEDG_BUILD_LIB=OFF \
      "-DEDG_BASE=$L/edg-orig/bases/docker/dev-env/clang" > "$L/edg-orig-cfg.log" 2>&1 &&
  nice -n 10 ninja -j 6 -C "$L/edg-orig-build" cpfe > "$L/edg-orig-build.log" 2>&1 &&
  cmake -S "$L/cerastes" -B "$L/cerastes-build-orig" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER="$(command -v clang++-21)" \
      "-DCERASTES_EDG_SRC=$L/edg-orig" "-DCERASTES_EDG_GEN=$L/edg-orig-build/src/includes" "-DCERASTES_OUTPUT_DIR=$L/out-orig" \
      "-DCERASTES_VLIBC_DIR=$HOME/cerastes-lanes/base/third_party/vlibc" > "$L/cerastes-orig-cfg.log" 2>&1 &&
  nice -n 10 ninja -j 6 -C "$L/cerastes-build-orig" cerastes-fe > "$L/cerastes-orig-build.log" 2>&1
  echo "DONE $? $(date +%H:%M:%S)" > "$L/DONE-orig"
}
