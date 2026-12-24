#!/usr/bin/env bash
# snap_lane.sh <name> <frozen name|-> [pathspec ...] : (orchestrator) snapshot commit of the session worktree W's changed, new and
# deleted paths under the pathspecs (default: every path but third_party) on top of HEAD, through a temporary index, ref
# refs/tmp/s12-s1-<name>, and the audit worktree S/audit-<name>-wt (binaries of S/frozen/<frozen name>; `-` for none).
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s12
S=$W/build/s12/s1
name=${1:?name}
fz=${2:?frozen name or -}
shift 2
[[ $# -gt 0 ]] || set -- . ':!third_party'
export GIT_INDEX_FILE=$S/idx-snap-$name
rm -f "$GIT_INDEX_FILE"
git -C "$W" read-tree HEAD
git -C "$W" ls-files -z --modified --deleted --others --exclude-standard -- "$@" | sort -zu \
    | git -C "$W" update-index -z --add --remove --stdin
t=$(git -C "$W" write-tree)
c=$(echo "S12 snapshot $name (audit only)" | git -C "$W" commit-tree "$t" -p "$(git -C "$W" rev-parse HEAD)")
unset GIT_INDEX_FILE
git -C "$W" update-ref "refs/tmp/s12-s1-$name" "$c"
D=$S/audit-$name-wt
git -C "$W" worktree add --detach "$D" "$c" >/dev/null 2>&1
for d in edg silicon vlibc; do
    rmdir "$D/third_party/$d" 2>/dev/null || true
    ln -s "$W/third_party/$d" "$D/third_party/$d"
done
mkdir -p "$D/build"
for d in edg tools; do
    ln -s "$W/build/$d" "$D/build/$d"
done
sed "s#$W#$D#g" "$W/build/env.sh" > "$D/build/env.sh"
if [[ $fz != - ]]; then
    for b in cerastes cerastes-fe cerastes-vir-selftest; do
        ln -sf "$S/frozen/$fz/$b" "$D/build/$b"
    done
fi
echo "$c"
git -C "$W" diff --stat "$c^" "$c" | tail -40
