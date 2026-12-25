#!/usr/bin/env bash
# precheck.sh <commit>: land.sh's checks on a commit, without landing it
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7; S=$W/build/m4.7/s8; D=$S/chk-pre; [ -e "$D" ] && git -C $W worktree remove --force "$D"; git -C $W worktree add -q --detach "$D" "$1"
for d in edg silicon vlibc; do rmdir "$D/third_party/$d" 2>/dev/null; ln -s "$W/third_party/$d" "$D/third_party/$d"; done; mkdir -p "$D/build"; for d in edg tools; do ln -s "$W/build/$d" "$D/build/$d"; done; cp "$W/build/env.sh" "$D/build/env.sh"
(cd "$D" && scripts/format.sh --check 2>&1 | tail -1; python3 scripts/run_tests.py --check-headers 2>&1 | tail -2; python3 scripts/check_doc_examples.py 2>&1 | tail -2; python3 scripts/check_parts.py verify 2>&1 | tail -1; python3 scripts/mutate.py --validate 2>&1 | tail -1 | cut -c1-160)
for d in edg silicon vlibc; do rm -f "$D/third_party/$d"; done; git -C $W worktree remove --force "$D"
