#!/usr/bin/env bash
# lintst.sh <name>: the lint over a snapshot's self-test files as check.sh calls it, and the token table over both corpora
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; N=$1; cd "$S/$N-wt" || exit 1
# shellcheck disable=SC1091
. build/env.sh; export CERASTES_JOBS=5
python3 scripts/lint_viper.py "$S/$N"/st/*.vpr | tail -n 1; echo "st rc=${PIPESTATUS[0]}"
CERASTES_TOKEN_CORPUS="$S/$N/vpr:$S/$N/st" python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table 2>&1 | tail -n 2; echo "tokens rc=${PIPESTATUS[0]}"
