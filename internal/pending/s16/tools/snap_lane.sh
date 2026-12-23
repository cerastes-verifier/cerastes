#!/usr/bin/env bash
# snap_lane.sh <lane letter> <n> <frozen name> : (orchestrator) snapshot commit of a lane's working tree (every changed/new path but
# third_party) through a temporary index, ref refs/tmp/s16-s1-<lane><n>, and the audit worktree $S/audit-<lane><n>-wt.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16; S=$W/build/s16/s1
x=$1; n=$2; fz=$3; L=$S/lane-$x
export GIT_INDEX_FILE=$S/idx-snap-$x$n; rm -f "$GIT_INDEX_FILE"
git -C "$L" read-tree HEAD
git -C "$L" ls-files -z --modified --deleted --others --exclude-standard -- . ':!third_party' | sort -zu | git -C "$L" update-index -z --add --remove --stdin
t=$(git -C "$L" write-tree); c=$(echo "S16 snapshot lane $x $n (audit only)" | git -C "$L" commit-tree "$t" -p "$(git -C "$L" rev-parse HEAD)")
unset GIT_INDEX_FILE
git -C "$W" update-ref "refs/tmp/s16-s1-$x$n" "$c"
D=$S/audit-$x$n-wt
git -C "$W" worktree add --detach "$D" "$c" >/dev/null 2>&1
for d in edg silicon vlibc; do rmdir "$D/third_party/$d" 2>/dev/null || true; ln -s "$W/third_party/$d" "$D/third_party/$d"; done
mkdir -p "$D/build"; for d in edg tools; do ln -s "$W/build/$d" "$D/build/$d"; done
sed "s#$L#$D#g" "$L/build/env.sh" > "$D/build/env.sh"
for b in cerastes cerastes-fe cerastes-vir-selftest; do ln -sf "$S/frozen/$fz/$b" "$D/build/$b"; done
echo "$c"; git -C "$W" diff --stat "$c^" "$c" | tail -40
