#!/usr/bin/env bash
# build-asm.sh <tree under b2> <frozen name>: configure (once) and build <tree> over the fork's worktree, as S/edg-backend-F2 does, and freeze it.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written; S=$W/build/m5b-keep-written/b2; X=$S/$1; O=$S/frozen/$2
F=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork
if [ ! -f $X/build/cmake/build.ninja ]; then
  args=(); while IFS= read -r l; do args+=("-D$l"); done < <(grep -E '^(CERASTES_[A-Z0-9_]+:(STRING|PATH|FILEPATH)=|CMAKE_BUILD_TYPE:|CMAKE_CXX_COMPILER:|CMAKE_C_COMPILER:)' $S/p3/build/cmake/CMakeCache.txt | grep -v -E '^CERASTES_(OUTPUT_DIR|EDG_SRC|EDG_BASE|EDG_GEN)' | sed 's/:UNINITIALIZED=/:FILEPATH=/')
  src=$(grep '^CMAKE_HOME_DIRECTORY' $S/p3/build/cmake/CMakeCache.txt | cut -d= -f2)
  cmake -G Ninja -S "${src/#$S\/p3/$X}" -B $X/build/cmake "${args[@]}" -DCERASTES_EDG_SRC:PATH=$F -DCERASTES_EDG_GEN:PATH=$S/edg-backend-F/edg/src/includes -DCERASTES_EDG_BASE:PATH=$F/bases/docker/dev-env/clang -DCERASTES_OUTPUT_DIR:PATH=$X/build
fi
nice -n 10 cmake --build $X/build/cmake -j ${JOBS:-10} --target cerastes cerastes-fe cerastes-vir-selftest
mkdir -p $O; for b in cerastes cerastes-fe cerastes-vir-selftest; do cp -L $X/build/$b $O/$b; done
(cd $O && sha256sum cerastes cerastes-fe cerastes-vir-selftest > SHA256SUMS)
sed "s#$S/p3#$X#g; s#frozen/p3base#frozen/$2#g; s#frozen/p3all#frozen/$2#g" $S/p3/build/env.sh > $X/build/env.sh
echo "$(git -C $X rev-parse --short=10 HEAD) + $(git -C $X diff -- src | sha256sum | cut -c1-12) over fork $(git -C $F rev-parse --short=10 HEAD), built $(date -u +%FT%TZ) from $X (keep it)" > $O/README; cat $O/README
