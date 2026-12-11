#!/bin/sh
# Copies the Part G drafts into tests/ (never overwrites: cp -n).  Run from the worktree root, on the orchestrator's word
# (Commit 4 cut).
set -eu
src=build/m4.5f3/s3/test-mutator/g/tests
for d in annotations annotations/negative memory memory/negative; do
  for f in "$src/$d"/ghost_*; do
    [ -f "$f" ] || continue
    cp -n "$f" "tests/$d/$(basename "$f")"
  done
done
