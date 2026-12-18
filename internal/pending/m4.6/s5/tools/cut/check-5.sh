#!/usr/bin/env bash
# Check the assembled Commit 5 tree before it lands: a detached checkout, format --check, run_tests.py --check-headers.
set -uo pipefail
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
S=$W/build/m4.6/s5
C=$(cat $S/cut5.commit)
[[ -d $S/check-5 ]] || git -C $W worktree add -q --detach $S/check-5 "$C"
cd $S/check-5
[[ "$(git rev-parse HEAD)" == "$C" ]] || { echo "check-5 not at $C" >&2; exit 1; }
mkdir -p build
[[ -e build/edg ]] || ln -s $W/build/edg build/edg
[[ -e build/tools ]] || ln -s $W/build/tools build/tools
for d in edg silicon vlibc; do [[ -L third_party/$d ]] || { rm -rf third_party/$d; ln -s $W/third_party/$d third_party/$d; }; done
. $W/build/env.sh
echo "== format.sh --check"; scripts/format.sh --check; echo "format exit $?"
echo "== check-headers"; python3 scripts/run_tests.py --check-headers 2>&1 | tail -15; echo "check-headers exit ${PIPESTATUS[0]}"
echo "== status"; git status --short | head
