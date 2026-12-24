#!/usr/bin/env bash
# lintc2.sh: Commit 2's own lint over v3's regeneration (the same src as c2) and self-test files, the token table
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; cd "$S/c2-wt" || exit 1
# shellcheck disable=SC1091
. build/env.sh; export CERASTES_JOBS=8; r=0
python3 scripts/lint_viper.py "$S/v3/vpr" > "$S/v3/c2-lint-vpr.log" 2>&1 || r=1; tail -n 2 "$S/v3/c2-lint-vpr.log" | cut -c1-250
python3 scripts/lint_viper.py "$S"/v3/st/*.vpr > "$S/v3/c2-lint-st.log" 2>&1 || r=1; tail -n 2 "$S/v3/c2-lint-st.log" | cut -c1-250
CERASTES_TOKEN_CORPUS="$S/v3/vpr:$S/v3/st" python3 scripts/test_viper_tokens.py > "$S/v3/c2-tokens.log" 2>&1 || r=1; tail -n 2 "$S/v3/c2-tokens.log"
echo "lintc2 r=$r"; exit $r
