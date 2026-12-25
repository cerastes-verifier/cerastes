#!/usr/bin/env bash
# testwt.sh <dir> <rev> <frozen name> [install dir]: a checkout to run tests in, on frozen binaries; the drafts of the install dir copied in
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s8; D=$S/$1; F=$S/frozen/$3
git -C "$W" worktree add -q --detach "$D" "$2"
for d in edg silicon vlibc; do rmdir "$D/third_party/$d"; ln -s "$W/third_party/$d" "$D/third_party/$d"; done
mkdir -p "$D/build"; for d in edg tools; do ln -s "$W/build/$d" "$D/build/$d"; done; for b in cerastes cerastes-fe cerastes-vir-selftest; do ln -s "$F/$b" "$D/build/$b"; done
sed -e "s#^export CERASTES_ROOT=.*#export CERASTES_ROOT=\"$D\"#" -e "s#^export CERASTES_INCLUDE_DIR=.*#export CERASTES_INCLUDE_DIR=\"$D/include\"#" -e "s#^export CERASTES_FE=.*#export CERASTES_FE=\"$F/cerastes-fe\"#" -e "s#^export CERASTES_VERIFY=.*#export CERASTES_VERIFY=\"$F/cerastes\"#" "$W/build/env.sh" > "$D/build/env.sh"
if [ -n "${4:-}" ]; then cp -r "$4/tests/." "$D/tests/"; while read -r f; do [ -z "$f" ] || rm -f "$D/$f"; done < "$4/DELETE.txt"; fi
