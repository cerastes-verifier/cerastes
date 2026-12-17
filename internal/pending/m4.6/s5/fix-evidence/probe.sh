#!/usr/bin/env bash
# probe.sh <bindir> <dir> <names...>: run each <dir>/<name>.c (or .cpp) in c23 and c++20 (driver, silicon_timeout hook, no Silicon);
# one line each: name mode exit: the errors as <file>:<line>:<tag> (file = its basename); PROBE_EXTRA = extra driver arguments
W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
E=${E:-$(cd "$(dirname "$0")" && pwd)}  # the probes (session 5: $W/build/m4.6/s5/edg-backend-fix)
bin="$1"; dir="$2"; shift 2
for n in "$@"; do
  for s in c23 c++20; do
    f="$dir/$n.c"; [ -f "$f" ] || f="$dir/$n.cpp"
    out=$("$E/run.sh" "$bin" "$s" "$f" $PROBE_EXTRA 2>&1); rc=$?
    printf '%s %s exit=%s: %s\n' "$n" "$s" "$rc" "$(printf '%s\n' "$out" | python3 "$E/digest.py")"
  done
done
