#!/usr/bin/env bash
# addlint.sh <checkout>: copies the lint-owner's files of W into a side checkout (a sidecut HOOK)
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13; C=$1
for f in scripts/lint_viper.py scripts/lint_mutate.py scripts/test_lint_viper.py scripts/test_lint_mutate.py scripts/test_viper_tokens.py; do cp "$W/$f" "$C/$f"; done
cp "$W"/scripts/testdata/predicates/deep_* "$C/scripts/testdata/predicates/"
