#!/usr/bin/env bash
# usage: conf.sh <base-v1|x-v1|x-s16|x-s15>: configure the scratch build for one library and vlibc, build at 12 jobs
# (niced), copy the driver and cerastes-fe to S/bin/.  After the planning's conf3h.sh, re-pointed.
set -eu
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library
S=$W/build/cxx-library/s1
A=$S/edg-backend-A
n="$1"
case "$n" in
  base-v1) lib=libcxx; vl=$S/base-tree/third_party/vlibc ;;
  x-v1)    lib=libcxx; vl=$S/vlibc-exact ;;
  x-s16)   lib=s16;    vl=$S/vlibc-exact ;;
  x-s15)   lib=s15;    vl=$S/vlibc-exact ;;
  x-s14)   lib=s14;    vl=$S/vlibc-exact; clist="/usr/lib/llvm-21/lib/clang/21/include:$A/g14/local-include:$A/g14/usr/include/x86_64-linux-gnu:$A/g14/usr/include" ;;
  x-s14c20) lib=s14c20; vl=$S/vlibc-exact; ver=200102; clist="$A/g14/clang20/include:$A/g14/local-include:$A/g14/usr/include/x86_64-linux-gnu:$A/g14/usr/include" ;;
  base-s16) lib=s16;   vl=$S/base-tree/third_party/vlibc ;;
  *) echo "bad name $n" >&2; exit 9 ;;
esac
CXX="$(cat "$A/scrape/$lib.cxx")"
C="${clist:-$(cat "$A/scrape/c.includes")}"
nice -n 19 cmake -S "$S/base-tree" -B "$A/b/cmake" -G Ninja -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_C_COMPILER=/usr/bin/clang-21 -DCMAKE_CXX_COMPILER=/usr/bin/clang++-21 \
  "-DCERASTES_EDG_SRC=$W/third_party/edg" "-DCERASTES_EDG_GEN=$W/build/edg/src/includes" \
  "-DCERASTES_OUTPUT_DIR=$A/b/out" "-DCERASTES_VLIBC_DIR=$vl" \
  -DCERASTES_JAVA=/usr/lib/jvm/java-17-openjdk-amd64/bin/java \
  "-DCERASTES_SILICON_JAR=$W/third_party/silicon/target/scala-2.13/silicon.jar" \
  "-DCERASTES_Z3_EXE=$W/build/tools/z3-4.16.0-x64-glibc-2.39/bin/z3" \
  "-DCERASTES_CLANG_VERSION=${ver:-210108}" "-DCERASTES_EDG_BASE=$W/third_party/edg/bases/docker/dev-env/clang" \
  "-DCERASTES_CXX_SYS_INCLUDES=$CXX" "-DCERASTES_C_SYS_INCLUDES=$C" > "$A/b/configure-$n.log" 2>&1
nice -n 19 ninja -j 12 -C "$A/b/cmake" cerastes cerastes-fe > "$A/b/build-$n.log" 2>&1
cp "$A/b/out/cerastes" "$S/bin/cerastes-$n"
cp "$A/b/out/cerastes-fe" "$S/bin/cerastes-fe-$n"
echo "BUILT $n $(date -u +%T)"
