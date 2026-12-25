#!/usr/bin/env bash
# Land a cut commit object after checking its tree in a detached checkout: format.sh --check (src), run_tests.py
# --check-headers (tests), check_parts.py verify. Usage: land.sh <commit object>
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7
cd "$W"
C=${1:?commit}
P=$(git rev-parse "$C^")
[[ "$(git rev-parse HEAD)" == "$P" ]] || { echo "HEAD is not the commit's parent" >&2; exit 1; }
D=$W/build/m4.7/s8/chk-land
if [ -e "$D" ]; then git worktree remove --force "$D"; fi
git worktree add --detach "$D" "$C" >/dev/null
for d in edg silicon vlibc; do rmdir "$D/third_party/$d" 2>/dev/null || true; ln -s "$W/third_party/$d" "$D/third_party/$d"; done
mkdir -p "$D/build"; for d in edg tools; do ln -s "$W/build/$d" "$D/build/$d"; done; cp "$W/build/env.sh" "$D/build/env.sh"
ok=1
(cd "$D" && scripts/format.sh --check 2>&1 | tail -1) || ok=0
(cd "$D" && python3 scripts/run_tests.py --check-headers 2>&1 | tail -2) || ok=0
(cd "$D" && python3 scripts/check_parts.py verify 2>&1 | tail -1) || ok=0
(cd "$D" && python3 scripts/check_doc_examples.py 2>&1 | tail -2) || ok=0
(cd "$D" && python3 scripts/check_paths.py 2>&1 | tail -1) || ok=0
(cd "$D" && python3 -m py_compile scripts/*.py && shellcheck scripts/*.sh && echo "scripts ok") || ok=0
for d in edg silicon vlibc; do rm -f "$D/third_party/$d"; done
git worktree remove --force "$D"
[[ $ok -eq 1 ]] || { echo "checks failed: not landed" >&2; exit 1; }
git update-ref refs/heads/m4.7 "$C" "$P"
git reset -q
git log --oneline -1
