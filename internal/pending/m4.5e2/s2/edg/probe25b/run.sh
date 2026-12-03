#!/usr/bin/env bash
# runs every probe in both modes; one block per run: file, mode, rc, first lines of output
cd /work/cerastes
for f in build/e2s2-probe25b/*.c; do
  for m in c23 c++20; do
    echo "=== $(basename "$f") $m"
    timeout 120 build/cerastes verify "$f" --std=$m 2>&1 | head -8
    echo "rc=${PIPESTATUS[0]}"
  done
done
