#!/usr/bin/env bash
# usage: edgbuild-nomsft.sh <edg source worktree> <build dir>  -- the stock build with MICROSOFT_EXTENSIONS_ALLOWED=0;
# takes one of the same two build locks.
set -u
SRC=$1; B=$2
L=$(dirname "$(dirname "$(readlink -f "$0")")")/tools
run() {
    if [ ! -f "$B/build.ninja" ]; then
        D="-DMICROSOFT_EXTENSIONS_ALLOWED=0 -DCPPCLI_ENABLING_POSSIBLE=0 -DCPPCX_ENABLING_POSSIBLE=0 -DREAD_CPPCLI_PORTABLE_ASSEMBLIES=0"
        cmake -S "$SRC" --preset linux-clang-debug -B "$B" -DCMAKE_C_COMPILER="$(command -v clang-21)" \
            -DCMAKE_CXX_COMPILER="$(command -v clang++-21)" -DEDG_CPFE_USE_ASAN=OFF -DEDG_BUILD_LIB=OFF \
            "-DEDG_BASE=$SRC/bases/docker/dev-env/clang" "-DCMAKE_C_FLAGS=$D" "-DCMAKE_CXX_FLAGS=$D" \
            > "$B.cfg.log" 2>&1 || { tail -20 "$B.cfg.log"; return 1; }
    fi
    nice -n 10 ninja -k 0 -j 8 -C "$B" cpfe cpfe-cp > "$B.log" 2>&1 || { grep -n 'error:\|FAILED' "$B.log" | head -30; tail -5 "$B.log"; return 1; }
    echo "warnings: $(grep -c 'warning:' "$B.log")"; ls "$B/bin"
}
mkdir -p "$(dirname "$B")"
while :; do
    for n in 1 2; do
        exec 9> "$L/build.lock.$n"
        if flock -n 9; then run; exit $?; fi
        exec 9>&-
    done
    sleep 5
done
