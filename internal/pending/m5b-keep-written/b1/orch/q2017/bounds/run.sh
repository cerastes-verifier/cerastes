#!/usr/bin/env bash
# run.sh <binary> <file>: outcome of one bounds probe
out=$(timeout 300 $1 verify $2 --std=c++20 --cerastes_verify_selftest=silicon_timeout 2>&1)
n=$(basename $2 .cpp)
if grep -q 'Silicon did not finish' <<<"$out"; then r="encodes"; elif grep -q 'internal inconsistency' <<<"$out"; then r="internal: $(grep -o -E 'internal inconsistency: .{0,120}' <<<"$out" | head -1)"; else r="$(grep -E 'error' <<<"$out" | grep -o -E 'line [0-9]+: error #[a-z0-9_-]+: .{0,110}' | head -3 | tr '\n' ' ')"; fi
echo "$n | $r"
