#!/usr/bin/env bash
# usage: run.sh <mode> <file> : gdb over the pin with m9.py
set -euo pipefail
P=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/pin
H=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1/il-analyst/tools
mode=$1; file=$(readlink -f "$2")
args=$(python3 -c "import sys,shlex; sys.path.insert(0,'$H'); import tv; print(' '.join(shlex.quote(x) for x in tv.fe_command(sys.argv[1], sys.argv[2], '', tv.FE)[1:]))" "$file" "$mode")
EDG_BASE=$P/edg-base timeout 300 nice -n 10 gdb -batch -nx -ex 'set pagination off' -ex 'set confirm off' -x "$(dirname "$(readlink -f "$0")")/m9.py" -ex "run $args >/dev/null 2>&1" "$P/cerastes-fe" < /dev/null 2>&1 | grep '^M9' || true
