#!/usr/bin/env bash
# cut2.sh: Commit 2's tree = c4 plus the files changed since for Commit 2 (the lint, viper_mutate.py, three tests, two documents); 2b's changes stay out
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14; S=$W/build/s14/s1; cd "$W"
export GIT_INDEX_FILE="$S/idx-cut2"
git read-tree refs/tmp/s14-s1-c4
git add -- scripts/lint_viper.py scripts/lint_mutate.py scripts/test_lint_viper.py scripts/test_lint_mutate.py scripts/testdata/part_k scripts/viper_mutate.py scripts/test_viper_mutate.py \
  tests/memory/own_walk_return_inner_loop_advanced.c tests/memory/negative/own_walk_return_inner_loop_advanced_post.c tests/memory/negative/own_walk_for_step_null.c internal/notes/s9.md internal/decisions/0067-viper-lint-row-rules-frozen.md
t=$(git write-tree); unset GIT_INDEX_FILE
c=$(git commit-tree "$t" -p "$(git rev-parse HEAD)" -F "$S/rec/msg-2.txt"); git update-ref refs/tmp/s14-s1-cut2 "$c"; echo "$c"; git diff --stat HEAD "$c" | tail -45
