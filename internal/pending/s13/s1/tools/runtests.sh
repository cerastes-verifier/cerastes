#!/usr/bin/env bash
# runtests.sh <checkout with build/env.sh> <list file> <jobs> <out log>: run_tests.py on the files of the list, from that checkout, in the session's memory slice
set -u
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1
if ! { [ -s "$2" ] && grep -q . "$2"; }; then echo "empty list: nothing run"; exit 0; fi
cd "$1" || exit 1
# shellcheck disable=SC1091
. build/env.sh
# shellcheck disable=SC2046
MEM_ONE=20G "$S/tools/memrun" python3 scripts/run_tests.py -v -j "$3" $(cat "$2") > "$4" 2>&1; rc=$?
grep -c '^PASS' "$4"; grep '^FAIL' "$4"; tail -2 "$4"; exit $rc
