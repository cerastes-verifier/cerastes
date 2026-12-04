#!/usr/bin/env bash
# Cleanup of worktrees that earlier sessions left (the re-plan of 2026-12-04; the owner's cleanup rule).
# Dry run by default: prints what it would do. Run with --run to act. Explicit paths only, no globs.
# Measured on 2026-12-04: every worktree below has a HEAD that is in main (or is a detached audit snapshot of a
# finished milestone) and no uncommitted change outside build/. About 20 GB.
# KEPT (session 4 needs them): .claude/worktrees/m4.5e2-s3 (Part C's tree), .claude/worktrees/m4.5e2-s3-local
# (session 3's baseline build/e2s3-base), .claude/worktrees/m4.5e2-audit (session 4's close removes it).
# NOT TOUCHED, inspect first (uncommitted changes): .claude/worktrees/m4.5e1e2c-e (2 paths),
# .claude/worktrees/m4.5e1e2b (6,845 paths: run `git -C .claude/worktrees/m4.5e1e2b status --short | head`).
set -euo pipefail
cd "$(git -C "$(dirname "$0")" rev-parse --show-toplevel)"
run=0; [[ "${1:-}" == "--run" ]] && run=1
do_() { if (( run )); then echo "+ $*"; "$@"; else echo "would: $*"; fi; }

worktrees=(
  .claude/worktrees/m4.5e1e2e          # branch m4.5e1e2e-arrays-of-structures, in main, 4.8 GB
  .claude/worktrees/m4.5e1e2f          # branch m4.5e1e2f-arrays-of-structures, in main, 4.4 GB
  .claude/worktrees/m4.5e2-s1          # branch m4.5e2-s1, in main, 4.6 GB
  .claude/worktrees/m4.5e2-s2          # branch m4.5e2-s2, in main, 6.0 GB
  .claude/worktrees/m4.5e1e2-audit     # detached audit snapshot of M4.5e1e2
  .claude/worktrees/m4.5e1e2c-audit    # detached audit snapshot
  .claude/worktrees/m4.5e1e2d-audit    # detached audit snapshot
  .claude/worktrees/m4.5e1e2e-audit    # detached audit snapshot
  .claude/worktrees/m4.5e1e2e-audit3   # detached audit snapshot
  .claude/worktrees/m4.5e1e2f-audit    # detached audit snapshot
)
branches=( m4.5e1e2e-arrays-of-structures m4.5e1e2f-arrays-of-structures m4.5e2-s1 m4.5e2-s2 )

for w in "${worktrees[@]}"; do
  [[ -d "$w" ]] || { echo "gone already: $w"; continue; }
  n=$(git -C "$w" status --short | { grep -v '^?? build' || true; } | wc -l)
  if (( n != 0 )); then echo "SKIP (uncommitted changes appeared): $w"; continue; fi
  do_ git worktree remove --force "$w"
done
for b in "${branches[@]}"; do
  git rev-parse --verify -q "refs/heads/$b" >/dev/null || { echo "gone already: branch $b"; continue; }
  do_ git branch -d "$b"     # -d refuses a branch that is not merged
done
do_ git worktree prune
echo "done ($([[ $run == 1 ]] && echo ran || echo 'dry run; pass --run to act'))"
