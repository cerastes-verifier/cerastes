#!/usr/bin/env bash
A=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-f
std=$1; shift
for f in "$@"; do n=$(basename "$f"); [ -e $A/out/$n.$std.f1 ] || [ -e $A/out/$n.$std.base ] || continue; echo "=== $n ($std)"; for b in base f1; do [ -e $A/out/$n.$std.$b ] || continue; echo "  [$b] $(tail -1 $A/out/$n.$std.$b)"; grep -vE "^exit|^$" $A/out/$n.$std.$b | sed "s#$A/p/##g; s/^/      /" | cut -c1-${C:-300} | head -${N:-14}; done; done
