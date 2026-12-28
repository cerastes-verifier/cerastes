#!/usr/bin/env bash
f=$1; JB=$2; n=${f#*/orch/}
if [[ $f == *.c ]]; then set -- ""; else set -- libc++ libstdc++; fi
for l in "$@"; do o=(); [ -n "$l" ] && o=("--stdlib=$l"); r=$(timeout 120 "$JB" verify "${o[@]}" --cerastes_verify_selftest=silicon_timeout "$f" 2>&1 | grep -aoE '#cerastes-[a-z_]+|error #[0-9]+|Silicon did not|internal error|cannot' | head -1); echo "$n|$l|$r"; done
