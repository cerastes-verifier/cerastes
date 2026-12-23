#!/usr/bin/env bash
# freeze.sh <side worktree> <frozen name> <binary>... : move the side worktree's built binaries into
# S/frozen/<name>/ with SHA256SUMS, leave links to them in <side>/build, and write <side>/build/env.sh (the session
# worktree's, with the side's root and include directory and the frozen binaries).  The README, the ready signal
# others poll, is written by the caller afterwards.
set -euo pipefail

W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16
S=$W/build/s16/s1
side=$(cd "${1:?side worktree}" && pwd)
dir=$S/frozen/${2:?name}
shift 2
[[ ! -e $dir ]] || { echo "freeze.sh: $dir exists: a freeze is never overwritten" >&2; exit 1; }
mkdir -p "$dir"
for b in "$@"; do
    cp "$side/build/$b" "$dir/$b"
    ln -sfn "$dir/$b" "$side/build/$b"
done
(cd "$dir" && sha256sum "$@" > SHA256SUMS && sha256sum -c --quiet SHA256SUMS)
sed -e "s#^export CERASTES_ROOT=.*#export CERASTES_ROOT=\"$side\"#" \
    -e "s#^export CERASTES_INCLUDE_DIR=.*#export CERASTES_INCLUDE_DIR=\"$side/include\"#" \
    -e "s#^export CERASTES_FE=.*#export CERASTES_FE=\"$dir/cerastes-fe\"#" \
    -e "s#^export CERASTES_VERIFY=.*#export CERASTES_VERIFY=\"$dir/cerastes\"#" \
    "$W/build/env.sh" > "$side/build/env.sh"
cat "$dir/SHA256SUMS"
