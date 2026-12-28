#!/usr/bin/env bash
# usage: kwbuild.sh <label> <edg tree (dir under the lane)> [cerastes]   -- runs ON THE OLD COMPUTER (192.168.1.167),
# copied to ~/cerastes-lanes/keep-written/kwbuild.sh.  Stock cpfe and cpfe-cp (linux-clang-debug, clang 21, no ASan) into
# build/<label>/bin; with "cerastes" also cerastes-fe in cerastes's configuration into out/<label>.  Logs in logs/.
# Incremental: a rebuild of the same label reuses its build directories.  CERA_DIR: another cerastes export (default cerastes).
set -u
L=$HOME/cerastes-lanes/keep-written
label=$1; tree=$L/$2; what=${3:-}
B=$L/build/$label; CB=$L/cbuild/$label; O=$L/out/$label; CERA=${CERA_DIR:-$L/cerastes}
mkdir -p "$L/logs" "$L/build" "$L/cbuild" "$O"
echo "$2" > "$L/out/$label.tree"
rm -f "$L/logs/$label.DONE"
rc=0
{
  { [ -f "$B/build.ninja" ] || cmake -S "$tree" --preset linux-clang-debug -B "$B" -DCMAKE_C_COMPILER="$(command -v clang-21)" \
      -DCMAKE_CXX_COMPILER="$(command -v clang++-21)" -DEDG_CPFE_USE_ASAN=OFF -DEDG_BUILD_LIB=OFF \
      "-DEDG_BASE=$tree/bases/docker/dev-env/clang" > "$L/logs/$label.edg-cfg.log" 2>&1; } &&
  nice -n 10 ninja -j "${JOBS:-12}" -C "$B" cpfe cpfe-cp > "$L/logs/$label.edg-build.log" 2>&1
} || rc=$?
if [ $rc = 0 ] && [ "$what" = cerastes ]; then
  { { [ -f "$CB/build.ninja" ] || cmake -S "$CERA" -B "$CB" -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER="$(command -v clang++-21)" \
        "-DCERASTES_EDG_SRC=$tree" "-DCERASTES_EDG_GEN=$B/src/includes" "-DCERASTES_OUTPUT_DIR=$O" \
        "-DCERASTES_VLIBC_DIR=$L/vlibc" > "$L/logs/$label.cerastes-cfg.log" 2>&1; } &&
    nice -n 10 ninja -j "${JOBS:-12}" -C "$CB" cerastes-fe > "$L/logs/$label.cerastes-build.log" 2>&1
  } || rc=$?
fi
echo "DONE $rc $(date -u +%H:%M:%SZ)" > "$L/logs/$label.DONE"
echo "DONE $rc"
