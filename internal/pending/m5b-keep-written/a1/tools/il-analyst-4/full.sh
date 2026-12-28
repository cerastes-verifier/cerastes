#!/usr/bin/env bash
# usage: full.sh <mode> <file> <out> [options]   completed IL display (gdbcomplete) by the kw-snap-4 binary
set -euo pipefail
D=$(dirname "$(readlink -f "$0")"); A4=$(dirname "$D"); S=$(dirname "$A4")
export EDG_BASE=$S/pin/edg-base
mode=$1; file=$2; out=$3; shift 3
FE=${FE:-$A4/s4/out/cerastes-fe}
args=$(cd "$D" && python3 -c 'import sys,shlex; sys.path.insert(0,sys.argv[1]); import tv2; print(" ".join(shlex.quote(x) for x in tv2.fe_command(sys.argv[2], sys.argv[3], sys.argv[4], sys.argv[5])[1:]))' "$D" "$file" "${mode#--}" "$*" "$FE")
jobs=$(mktemp "$A4/tmp/jobsXXXXXX")
printf '%s\t%s\n' "$out" "$args" > "$jobs"
JOBS=$jobs nice -n 10 gdb -batch -nx -x "$D/gdbcomplete.py" "$FE" 2>&1 | grep '^DONE' || true
rm -f "$jobs"
