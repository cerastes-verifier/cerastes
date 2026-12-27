#!/usr/bin/env bash
# mkwt.sh <dir under s1> <revision> <frozen name>: a detached worktree of <revision> with its own build of the three
# binaries, frozen into s1/frozen/<name> (README last: the ready signal); the worktree's build/* point at the frozen files.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f
S=$W/build/m4.5e1f/s1
D=$S/$1
REV=$2
F=$S/frozen/$3
git -C "$W" worktree add --detach "$D" "$REV" >/dev/null
for d in edg silicon vlibc; do rmdir "$D/third_party/$d" 2>/dev/null || true; ln -s "$W/third_party/$d" "$D/third_party/$d"; done
mkdir -p "$D/build"
for d in edg tools; do ln -s "$W/build/$d" "$D/build/$d"; done
args=()
while IFS= read -r l; do args+=("-D$l"); done < <(grep -E '^(CERASTES_[A-Z0-9_]+:(STRING|PATH|FILEPATH)=|CMAKE_BUILD_TYPE:|CMAKE_CXX_COMPILER:|CMAKE_C_COMPILER:)' "$W/build/cmake/CMakeCache.txt" | grep -v '^CERASTES_OUTPUT_DIR' | sed 's/:UNINITIALIZED=/:FILEPATH=/')
src=$(grep '^CMAKE_HOME_DIRECTORY' "$W/build/cmake/CMakeCache.txt" | cut -d= -f2)
cmake -G Ninja -S "${src/#$W/$D}" -B "$D/build/cmake" "${args[@]}" -DCERASTES_OUTPUT_DIR:PATH="$D/build"
flock "$W/build/m4.5e1f/build.lock" nice -n 5 cmake --build "$D/build/cmake" -j "${JOBS:-12}" --target cerastes cerastes-fe cerastes-vir-selftest
mkdir -p "$F"
for b in cerastes cerastes-fe cerastes-vir-selftest; do cp -L "$D/build/$b" "$F/$b"; rm -f "$D/build/$b"; ln -s "$F/$b" "$D/build/$b"; done
# rejections.py takes the front end of a --bin-dir from its cerastes-fe.sh: the frozen worktree's script, whose env.sh names the frozen binary
printf '#!/usr/bin/env bash\nexec "%s/scripts/cerastes-fe.sh" "$@"\n' "$D" > "$F/cerastes-fe.sh"
chmod +x "$F/cerastes-fe.sh"
(cd "$F" && sha256sum cerastes cerastes-fe cerastes-vir-selftest > SHA256SUMS)
sed -e "s#^export CERASTES_ROOT=.*#export CERASTES_ROOT=\"$D\"#" -e "s#^export CERASTES_INCLUDE_DIR=.*#export CERASTES_INCLUDE_DIR=\"$D/include\"#" -e "s#^export CERASTES_FE=.*#export CERASTES_FE=\"$F/cerastes-fe\"#" -e "s#^export CERASTES_VERIFY=.*#export CERASTES_VERIFY=\"$F/cerastes\"#" "$W/build/env.sh" > "$D/build/env.sh"
echo "$REV built $(date -u +%FT%TZ) from $D (keep it: its include/ is compiled in)" > "$F/README"
