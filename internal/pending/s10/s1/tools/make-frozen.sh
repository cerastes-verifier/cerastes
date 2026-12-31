#!/usr/bin/env bash
# S10 s1: builds the frozen copy build/s10/frozen/eval (the binaries and, beside them, everything whose path is
# compiled into them, but for the JDK and the SDK).  Run once, after scripts/bootstrap.sh; refuses an existing copy.
set -euo pipefail
W=/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10
S=$W/build/s10/s1
F=$W/build/s10/frozen/eval
COMMIT=16b59a7724
cache() { sed -n "s/^$1:[A-Z]*=//p" "$W/build/cmake/CMakeCache.txt" | head -1; }
[[ ! -e "$F" ]] || { echo "make-frozen: $F exists" >&2; exit 1; }
mkdir -p "$F/src" "$F/z3" "$F/edg-base"
git -C "$W" archive "$COMMIT" CMakeLists.txt cmake src include scripts tests | tar -x -C "$F/src"
git clone -q --no-hardlinks "$W/third_party/vlibc" "$F/vlibc"
git -C "$F/vlibc" checkout -q "$(git -C "$W/third_party/vlibc" rev-parse HEAD)"
cp "$W/third_party/silicon/target/scala-2.13/silicon.jar" "$F/silicon.jar"
cp -R "$W"/build/tools/z3-4.16.0-arm64-osx-15.7.3/. "$F/z3/"
cp -R "$W"/third_party/edg/bases/cmake-native/macos-arm/clang/. "$F/edg-base/"
B=$S/frozen-cmake
rm -rf "$B"
cmake -S "$F/src" -B "$B" -G Ninja -DCMAKE_BUILD_TYPE=Debug \
    "-DCERASTES_EDG_SRC=$(cache CERASTES_EDG_SRC)" "-DCERASTES_EDG_GEN=$(cache CERASTES_EDG_GEN)" \
    "-DCERASTES_OUTPUT_DIR=$F" "-DCERASTES_VLIBC_DIR=$F/vlibc" \
    "-DCERASTES_JAVA=$(cache CERASTES_JAVA)" "-DCERASTES_SILICON_JAR=$F/silicon.jar" "-DCERASTES_Z3_EXE=$F/z3/bin/z3" \
    "-DCERASTES_CLANG_VERSION=$(cache CERASTES_CLANG_VERSION)" "-DCERASTES_EDG_BASE=$F/edg-base" \
    "-DCERASTES_CXX_LIBRARY_TABLE=$(cache CERASTES_CXX_LIBRARY_TABLE)" \
    "-DCERASTES_C_SYS_INCLUDES=$(cache CERASTES_C_SYS_INCLUDES)" > "$S/frozen-configure.log" 2>&1
ninja -j 10 -C "$B" > "$S/frozen-build.log" 2>&1
[[ -x "$F/cerastes" && -x "$F/cerastes-fe" ]]
echo "make-frozen: built $F"
