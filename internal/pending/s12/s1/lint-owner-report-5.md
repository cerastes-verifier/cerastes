# lint-owner report 5: Commit 1's lint step, done in C (`S/audit-lintc1-wt`); $W/scripts not touched
1. Diff vs refs/tmp/s12-s1-L2 [R]: 16 files, +256 -247 (lint_viper.py +36 -72, md5 c59169f9; test_lint_viper.py +66 -27; 14 testdata files +154 -148); lint_mutate and its test unchanged. File list: lint-owner/c1/numstat.txt.
2. To carry: copy those 16 files. `git -C C diff` shows the three aggregate_array_if_block files as deleted only because C's index lacks them (.vpr/.map equal the ref's).
3. Done: `goto l_end` in a `while` refused in every method; `return_tail_reaches_end` gone; a holder's rows are followed by `goto l_end`/`label l_end` in every method; the two old-shape fixtures are the emitter's (the 8 + 1 `returns/` .vpr/.map equal the moved text, only the .c headers change).
4. Tests [R]: test_lint_viper 2650 OK; test_lint_mutate 107 OK; test_lintcmp 13 OK; test_viper_tokens 121 OK, 1 skipped (its corpus test: not run).
5. Lints [R]: 0 refused over regen1's 113 changed, st6's 37 + 38; all 13086 regen1 and 4928 st6 clean with the lint before F1 (F1 reaches only methods with landings). Old shape: 113/113 and 37/37 refused by (1).
6. Fixtures [R]: 552 files, returns/ and the refreshed two clean; 66 other problem lines identical to the base lint's. new-tests: only the 2 known (freed_in_loop, main's false refusal).
7. Battery [R] (c1/battery.py): 55 mutants (40 + 15 "goto l_end in a while", each refused by (1)), 48 refused, the same 7 clean.
8. Not run: check.sh, run_tests.py, test_run_tests.py, Silicon (not mine). No processes running.
