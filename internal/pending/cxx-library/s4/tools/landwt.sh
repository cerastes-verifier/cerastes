#!/usr/bin/env bash
# landwt.sh <commit>: bring the session's one landing worktree (s4/land-wt) to <commit> and build it there; only what changed is
# built again.  Nothing is frozen: never run an audit or a long lane on it.  Refuses a worktree with changes of its own.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s4; D=$S/land-wt; REV=$1
if [ ! -d "$D" ]; then
  git -C "$W" worktree add --detach "$D" "$REV" >/dev/null
  for d in edg silicon vlibc; do rmdir "$D/third_party/$d" 2>/dev/null || true; ln -s "$W/third_party/$d" "$D/third_party/$d"; done
  mkdir -p "$D/build"; for d in edg tools; do ln -s "$W/build/$d" "$D/build/$d"; done
  [ -d "$W/doc/node_modules" ] && ln -s "$W/doc/node_modules" "$D/doc/node_modules"
  # what a full bootstrap leaves for `bootstrap.sh --build-only`, which two classes of test_run_tests.py run for real
  for f in doc-npm.stamp toolchain.env compilers.stamp; do [ -f "$W/build/$f" ] && cp "$W/build/$f" "$D/build/$f"; done
  args=()
  while IFS= read -r l; do args+=("-D$l"); done < <(grep -E '^(CERASTES_[A-Z0-9_]+:(STRING|PATH|FILEPATH)=|CMAKE_BUILD_TYPE:|CMAKE_CXX_COMPILER:|CMAKE_C_COMPILER:)' "$W/build/cmake/CMakeCache.txt" | grep -v '^CERASTES_OUTPUT_DIR')
  src=$(grep '^CMAKE_HOME_DIRECTORY' "$W/build/cmake/CMakeCache.txt" | cut -d= -f2)
  cmake -G Ninja -S "${src/#$W/$D}" -B "$D/build/cmake" "${args[@]}" -DCERASTES_OUTPUT_DIR:PATH="$D/build" >/dev/null
  sed -e "s#^export CERASTES_ROOT=.*#export CERASTES_ROOT=\"$D\"#" -e "s#^export CERASTES_INCLUDE_DIR=.*#export CERASTES_INCLUDE_DIR=\"$D/include\"#" -e "s#^export CERASTES_FE=.*#export CERASTES_FE=\"$D/build/cerastes-fe\"#" -e "s#^export CERASTES_VERIFY=.*#export CERASTES_VERIFY=\"$D/build/cerastes\"#" "$W/build/env.sh" > "$D/build/env.sh"
else
  [ -z "$(git -C "$D" status --porcelain --untracked-files=no --ignore-submodules=all || echo unreadable)" ] || { echo "landwt: $D has changes" >&2; exit 2; }
  git -C "$D" checkout -q --detach "$REV"
fi
nice -n 5 cmake --build "$D/build/cmake" -j "${JOBS:-12}" --target cerastes cerastes-fe cerastes-vir-selftest | tail -1
git -C "$D" rev-parse HEAD
