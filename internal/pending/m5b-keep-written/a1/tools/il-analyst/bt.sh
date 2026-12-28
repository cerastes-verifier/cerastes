#!/usr/bin/env bash
# usage: bt.sh <mode> <file> <breakpoint>...   runs the pin's cerastes-fe under gdb on one file and prints, for every hit
# of a breakpoint (a function or file:line), the first 6 frames.  Evidence for which function of the front end makes a
# constant.
set -euo pipefail
here=$(dirname "$(readlink -f "$0")"); P=$here/../../pin
mode=$1; file=$(readlink -f "$2"); shift 2
args=$(python3 -c "import sys,shlex; sys.path.insert(0,'$here'); import tv; print(' '.join(shlex.quote(x) for x in tv.fe_command(sys.argv[1], sys.argv[2], '', tv.FE)[1:]))" "$file" "$mode")
cmdfile=$(mktemp); trap 'rm -f "$cmdfile"' EXIT
{
    echo 'set pagination off'; echo 'set confirm off'; echo 'set print frame-arguments none'; echo 'set print address off'
    n=0
    for b in "$@"; do
        n=$((n+1)); printf 'break %s\ncommands %d\nsilent\necho --- hit %d\\n\nbt 6\ncontinue\nend\n' "$b" "$n" "$n"
    done
    printf 'run %s >/dev/null 2>&1\n' "$args"
} > "$cmdfile"
EDG_BASE=$P/edg-base timeout 100 gdb -batch -nx -x "$cmdfile" "$P/cerastes-fe" < /dev/null 2>&1 | grep -v '^Breakpoint\|^Inferior\|^\[' || true
