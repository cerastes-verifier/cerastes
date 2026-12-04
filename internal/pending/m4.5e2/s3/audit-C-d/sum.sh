#!/usr/bin/env bash
# sum.sh <glob-prefix> : one line per diagnostic, path stripped
A=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-d
D=${OUTD:-out}
for o in $A/$D/$1*.txt; do [ -f "$o" ] || continue; echo "== $(basename $o .txt): $(tail -1 $o)"; grep -E "error|verified|internal|timed out|timeout" "$o" | grep -v "errors\? detected" | sed -E 's#"?/home/[^ ]*/([^/ ":]+)"?, line ([0-9]+)#\1:L\2#; s#/home/[^ ]*/([^/ :]+):([0-9]+):#\1:L\2:#; s#/home/[^ ]*/##; s# is not supported by "cerastes verify" \(decision 0012\)##' | cut -c1-${CUT:-260} | sort | uniq -c | head -${N:-10}; done
