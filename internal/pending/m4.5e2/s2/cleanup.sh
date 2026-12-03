#!/usr/bin/env bash
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#
# Cleanup after M4.5e2 session 2 (2026-12-03).  A DRY RUN by default: it prints what it would do.
#   internal/pending/m4.5e2/s2/cleanup.sh          print the commands
#   internal/pending/m4.5e2/s2/cleanup.sh --run    run them
# Run it from the main checkout, after `m4.5e2-s2` is merged into `main`.  Every path and name is written out;
# nothing is matched by a pattern.  It removes only what session 2 made and no later session needs.
#
# What session 2 already removed itself is listed in internal/status.md ("Cleanup").  What this script does NOT
# touch, because a later session needs it:
#   - the six box lanes ~/cerastes-e1e2/{base,il,edg,work,lint,audit} and their containers;
#   - the full check's container cerastes-fullcheck-ubuntu-26.04 and ~/cerastes-s8/p-ubuntu-26.04;
#   - the worktree .claude/worktrees/m4.5e2-s3 and the branch m4.5e2-s3 (session 3);
#   - refs/tmp/e2-edg24, refs/tmp/e2-edg30 and refs/tmp/e2-edg30o (Part C's saved encoder half) and every other
#     refs/tmp/e2-* (the reports of M4.5e2 name them; they go when the row closes).
# Session 1's script, internal/pending/m4.5e2/s1/cleanup.sh, lists what earlier sessions left (ten worktrees,
# four merged branches, 810 temporary refs, containers, old lane outputs); run it too if you have not yet.
set -euo pipefail

run=0
[[ "${1:-}" == "--run" ]] && run=1
do_() {
  echo "+ $*"
  if (( run )); then "$@"; fi
}

repo="$HOME/Documents/cerastes/cerastes"

# 1. Session 2's own worktree and branch, once the branch is merged (git refuses to delete an unmerged branch).
#    --force: the worktree is clean but has its three submodules checked out, which `git worktree remove` refuses
#    otherwise.  Its build/ (a native build and the session's scratch, which is copied to
#    internal/pending/m4.5e2/s2/) goes with it.
if [[ -d "$repo/.claude/worktrees/m4.5e2-s2" ]]; then
  do_ git -C "$repo" worktree remove --force "$repo/.claude/worktrees/m4.5e2-s2"
fi
do_ git -C "$repo" branch -d m4.5e2-s2

# 2. Session 1's worktree and branch (merged and pushed on 2026-12-03), if session 1's script did not remove them.
if [[ -d "$repo/.claude/worktrees/m4.5e2-s1" ]]; then
  do_ git -C "$repo" worktree remove --force "$repo/.claude/worktrees/m4.5e2-s1"
  do_ git -C "$repo" branch -d m4.5e2-s1
fi

if (( ! run )); then
  echo "(dry run: nothing was changed; pass --run to act)"
fi
