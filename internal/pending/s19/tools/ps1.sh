#!/usr/bin/env bash
# proof of a snapshot: self-test files, regeneration, rejections and texts, against the base
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1
exec bash $S/tools/proof.sh "$1" "$S/$1-wt" "$1" "${2:-10}"
