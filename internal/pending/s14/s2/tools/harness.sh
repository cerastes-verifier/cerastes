#!/usr/bin/env bash
# the harness self-tests that the lint suites did not cover, by class, on W's build; then the static stages
cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14 || exit 1
/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/tools/lintsuites.sh /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/h-suites 12 test_run_tests test_run_contracts test_check_parts test_check_paths test_lintcmp test_mutate test_run_selftests test_vlibc_contracts test_walker_oracle test_object_identity
bash /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/tools/static-stages.sh
