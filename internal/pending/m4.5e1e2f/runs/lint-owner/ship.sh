#!/bin/bash
# ship.sh <nn>: snapshot every file the lint-owner holds as refs/tmp/e1e2f-lint<nn> and ship it to lane lint
cd /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1e2f || exit 1
. build/m4.5e1e2f/box.env
scripts/box_lane.sh snap e1e2f-lint$1 -- scripts/lintcmp.py scripts/lint_mutate.py scripts/test_lintcmp.py scripts/test_lint_mutate.py scripts/lint_viper.py scripts/test_lint_viper.py scripts/testdata 2>&1 | tail -1
scripts/box_lane.sh ship lint refs/tmp/e1e2f-lint$1 2>&1 | tail -1
ssh -i ~/.ssh/id_rsa matt@clang4.cpp.al 'cd ~/cerastes-e1e2/lint && echo "status: $(git status --short | wc -l)"'
