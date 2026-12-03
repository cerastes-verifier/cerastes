#!/usr/bin/env bash
cd /work/cerastes
for f in build/e2s2-probe25c/*.c build/e2s2-probe25c/*.cpp; do
  case "$f" in *.cpp) modes="c++20";; *) modes="c23 c++20";; esac
  for m in $modes; do
    echo "=== $(basename "$f") $m"
    timeout 120 build/cerastes verify "$f" --std=$m 2>&1 | head -8
    echo "rc=${PIPESTATUS[0]}"
  done
done
