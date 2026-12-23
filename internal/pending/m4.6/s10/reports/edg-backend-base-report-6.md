# edg-backend-base report 6 (session 10): lint of the 17 new .vpr files of c6

Outcome: `lint_viper: 17 files clean`, exit 0. [R] Command (from $W, after . build/env.sh): CERASTES_JOBS=1 python3 scripts/lint_viper.py $(cat /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c6/new-vpr-list.txt); log /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c6/new-vpr-lint.log. scripts/lint_viper.py is unmodified in $W (git status scripts: only run_tests.py and test_run_tests.py differ), so it is the base's lint.

The 17 files (only-in-c6 .vpr files of /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c6/vpr/, list in new-vpr-list.txt): doc/modules/ROOT/examples/verifying/config_macro_fixed.c (c++20, c23); tests/annotations/config_own_macro_cpp.cpp (c++20); tests/scalar/config_define_in_macro_argument.c, config_define_operand.c, config_define_operand_digraph.c, config_names_in_comments_and_strings.c, config_no_paste_one_letter_names.c, config_own_macro_defined.c, config_own_macro_ifdef.c (c++20, c23 each). 2 + 1 + 14 = 17.

No process of mine is running. base-wt (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/base-wt) is kept.
