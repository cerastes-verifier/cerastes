#!/usr/bin/env bash
# Part D: the lint's three suites whole on W's final scripts, side by side
cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f || exit 1
export CERASTES_JOBS=1
F="scripts/lint_viper.py scripts/lint_mutate.py scripts/test_lint_viper.py scripts/test_lint_mutate.py scripts/viper_tokens/allowed.txt scripts/test_viper_tokens.py"
sha256sum $F $(find scripts/testdata -type f | sort) > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/orch/lintfinal2.sha
: > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/orch/lintfinal2.txt
( python3 -B scripts/test_lint_mutate.py > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/orch/mutate-d.log 2>&1; echo "lint_mutate rc=$? $(date -u +%H:%M:%SZ)" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/orch/lintfinal2.txt ) &
( python3 -B scripts/test_viper_tokens.py > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/orch/tokens-d.log 2>&1; echo "tokens rc=$? $(date -u +%H:%M:%SZ)" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/orch/lintfinal2.txt; python3 -B scripts/test_lint_viper.py > /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/orch/lint-d.log 2>&1; echo "lint_viper rc=$? $(date -u +%H:%M:%SZ)" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/orch/lintfinal2.txt ) &
wait
sha256sum -c --quiet /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/orch/lintfinal2.sha >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/orch/lintfinal2.txt 2>&1 && echo "files unchanged" >> /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/orch/lintfinal2.txt
