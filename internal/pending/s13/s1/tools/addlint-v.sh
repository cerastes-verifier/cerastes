#!/usr/bin/env bash
# addlint-v.sh <checkout>: copies lint-owner-b's files (lint-owner-b/v/scripts) into a side checkout (a sidecut HOOK)
set -euo pipefail
L=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/lint-owner-b/v; C=$1
for f in lint_viper.py lint_mutate.py test_lint_viper.py test_lint_mutate.py test_viper_tokens.py; do cp "$L/scripts/$f" "$C/scripts/$f"; done
cp "$L"/scripts/testdata/predicates/chain_* "$L"/scripts/testdata/predicates/lemma_entry_snapshot* "$C/scripts/testdata/predicates/"
for f in "$L"/scripts/testdata/predicates/deep_*; do cmp -s "$f" "$C/scripts/testdata/predicates/$(basename "$f")" || { echo "deep fixture differs: $f"; cp "$f" "$C/scripts/testdata/predicates/"; }; done
