#!/usr/bin/env bash
# cut.sh <name> <message file> <path>...: the commit object of HEAD plus the working tree's state of the paths, through a temporary index; its tree checked in a
# detached checkout (format, test headers, doc examples, paths), the checks side by side. Prints the commit; `land.sh` or `git merge --ff-only` lands it.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15; S=$W/build/s15/s7; N=$1; M=$2; shift 2
export GIT_INDEX_FILE=$S/idx-cut-$N; rm -f "$GIT_INDEX_FILE"
git -C "$W" read-tree HEAD; git -C "$W" add -A -- "$@"
t=$(git -C "$W" write-tree); c=$(git -C "$W" commit-tree "$t" -p HEAD -F "$M"); unset GIT_INDEX_FILE
echo "commit $c"; git -C "$W" diff --stat HEAD "$c" | tail -1; git -C "$W" diff --name-status HEAD "$c"
D=$S/cut-$N-wt; git -C "$W" worktree add --detach "$D" "$c" >/dev/null 2>&1
for d in edg silicon vlibc; do rmdir "$D/third_party/$d"; ln -s "$W/third_party/$d" "$D/third_party/$d"; done
mkdir -p "$D/build"; for d in edg tools; do ln -s "$W/build/$d" "$D/build/$d"; done
for b in cerastes cerastes-fe cerastes-vir-selftest; do ln -s "$W/build/$b" "$D/build/$b"; done
sed -e "s#^export CERASTES_ROOT=.*#export CERASTES_ROOT=\"$D\"#" -e "s#^export CERASTES_INCLUDE_DIR=.*#export CERASTES_INCLUDE_DIR=\"$D/include\"#" "$W/build/env.sh" > "$D/build/env.sh"
cd "$D"
(scripts/format.sh --check > "$S/orch/cut-$N-format.log" 2>&1; echo "format rc=$? $(tail -1 "$S/orch/cut-$N-format.log")") &
(python3 scripts/run_tests.py --check-headers > "$S/orch/cut-$N-headers.log" 2>&1; echo "headers rc=$? $(tail -1 "$S/orch/cut-$N-headers.log")") &
(python3 scripts/check_doc_examples.py > "$S/orch/cut-$N-doc.log" 2>&1; echo "doc rc=$? $(tail -1 "$S/orch/cut-$N-doc.log")") &
wait
