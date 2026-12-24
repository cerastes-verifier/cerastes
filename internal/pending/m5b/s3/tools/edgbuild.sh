#!/usr/bin/env bash
# usage: edgbuild.sh <edg source worktree> <build dir>   -- native stock build (clang-21, no ASAN, no runtime library),
# at most two at once over the whole session (two lock files), 8 jobs.  Log: <build dir>.log
set -u
SRC=$1; B=$2
L=$(dirname "$(readlink -f "$0")")
run() {
    if [ ! -f "$B/build.ninja" ]; then
        cmake -S "$SRC" --preset linux-clang-debug -B "$B" -DCMAKE_C_COMPILER="$(command -v clang-21)" \
            -DCMAKE_CXX_COMPILER="$(command -v clang++-21)" -DEDG_CPFE_USE_ASAN=OFF -DEDG_BUILD_LIB=OFF \
            "-DEDG_BASE=$SRC/bases/docker/dev-env/clang" > "$B.cfg.log" 2>&1 || { tail -20 "$B.cfg.log"; return 1; }
    fi
    nice -n 10 ninja -j 8 -C "$B" > "$B.log" 2>&1 || { grep -n 'error:\|FAILED' "$B.log" | head -30; tail -5 "$B.log"; return 1; }
    ls -la "$B/bin" | head -20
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
