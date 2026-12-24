#!/usr/bin/env bash
# lintf.sh <name>: waits for <name>'s regeneration, then runs that snapshot's own lint over <name>/vpr and <name>/st with env.sh sourced (the token-level check needs it)
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1; N=$1
until grep -q '^regen rc=' "$S/$N/steps.txt" 2>/dev/null; do sleep 20; done
cd "$S/$N-wt" || exit 1
# shellcheck disable=SC1091
. build/env.sh
export CERASTES_JOBS=5
nice -n 5 python3 scripts/lint_viper.py "$S/$N/vpr" > "$S/$N/lint-vpr.log" 2>&1; echo "vpr rc=$?" > "$S/$N/lint.txt"
nice -n 5 python3 scripts/lint_viper.py "$S/$N"/st/*.vpr > "$S/$N/lint-st.log" 2>&1; echo "st rc=$?" >> "$S/$N/lint.txt"
r=$(grep -vc "rc=0" "$S/$N/lint.txt"); tail -n 2 "$S/$N/lint-vpr.log" "$S/$N/lint-st.log" | cut -c1-300; cat "$S/$N/lint.txt"; exit "$r"
