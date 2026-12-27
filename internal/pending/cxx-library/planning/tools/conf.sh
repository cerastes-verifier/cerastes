#!/usr/bin/env bash
# usage: conf.sh <v1|s16|s15>: configure the scratch build for one C++ library, build at 4 jobs (niced), copy the two programs to bin/.
set -eu
case "$1" in
  v1)  CXX=/usr/lib/llvm-21/include/c++/v1:/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include ;;
  s16) CXX=/usr/include/c++/16:/usr/include/x86_64-linux-gnu/c++/16:/usr/include/c++/16/backward:/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include ;;
  s15) CXX=/usr/include/c++/15:/usr/include/x86_64-linux-gnu/c++/15:/usr/include/c++/15/backward:/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include ;;
  *) exit 9 ;;
esac
nice -n 19 cmake -S /tmp/claude-1000/s/094487129815/scratchpad/tree -B /tmp/claude-1000/s/094487129815/scratchpad/b/cmake -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=/usr/bin/clang-21 -DCMAKE_CXX_COMPILER=/usr/bin/clang++-21 \
  -DCERASTES_EDG_SRC=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/third_party/edg -DCERASTES_EDG_GEN=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/edg/src/includes -DCERASTES_OUTPUT_DIR=/tmp/claude-1000/s/094487129815/scratchpad/b/out \
  -DCERASTES_VLIBC_DIR=/tmp/claude-1000/s/094487129815/scratchpad/tree/third_party/vlibc -DCERASTES_JAVA=/usr/lib/jvm/java-17-openjdk-amd64/bin/java \
  -DCERASTES_SILICON_JAR=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/third_party/silicon/target/scala-2.13/silicon.jar -DCERASTES_Z3_EXE=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/tools/z3-4.16.0-x64-glibc-2.39/bin/z3 \
  -DCERASTES_CLANG_VERSION=210108 -DCERASTES_EDG_BASE=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/third_party/edg/bases/docker/dev-env/clang \
  "-DCERASTES_CXX_SYS_INCLUDES=$CXX" "-DCERASTES_C_SYS_INCLUDES=/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include" > /tmp/claude-1000/s/094487129815/scratchpad/b/configure-$1.log 2>&1
nice -n 19 ninja -j 4 -C /tmp/claude-1000/s/094487129815/scratchpad/b/cmake > /tmp/claude-1000/s/094487129815/scratchpad/b/build-$1.log 2>&1
cp /tmp/claude-1000/s/094487129815/scratchpad/b/out/cerastes /tmp/claude-1000/s/094487129815/scratchpad/bin/cerastes-$1
cp /tmp/claude-1000/s/094487129815/scratchpad/b/out/cerastes-fe /tmp/claude-1000/s/094487129815/scratchpad/bin/cerastes-fe-$1
echo "BUILT $1 $(date -u +%T)"
