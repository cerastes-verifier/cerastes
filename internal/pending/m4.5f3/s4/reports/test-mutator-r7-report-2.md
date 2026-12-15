# test-mutator-r7 report 2 (Task 2: the run on the frozen r7 build)

Outcome: **81 passed, 0 failed, 0 skipped** (native-ok runs: clang 20, GCC 20). No expect line was corrected: every
pre-registered line, including the uncertain ones (the chain pin's two reports at L9, the system pin at the `ElfW` line L9,
the libc++ pin `pp_lone_quote_relex.cpp` with exactly L10, L18, L22), matched the build's output [R, run1.txt].

- Build checked [R]: `sha256sum build/cerastes` = ff9a7457050920ccb749..., `build/cerastes-fe` = a4be80d550942084d9e9...,
  equal to `build/m4.5f3/s4/frozen/r7/`'s.
- Command: `. build/env.sh; python3 scripts/run_tests.py -j 2 <exactly the 20 files>`; started 13:42:35 UTC, ended 13:42:42;
  `real 0m6.701s`, user 22.8 s. Raw output: `build/m4.5f3/s4/test-mutator-r7/run1.txt`.
- Per file, all PASS in every listed mode (the rejections stop before Silicon, so each file is a few hundred ms):
  pp_char_sep_harmless.c (L7), pp_paste_ident_outer_harmless.c (verified, both modes), negative/{pp_char_sep_relex.c, .cpp (L9, L10, L11),
  pp_counter_paste_three.c (L10, L15), pp_lone_quote_relex.cpp, pp_dquote_relex.c, pp_nonlone_quote_relex.c, pp_prefixed_quote_relex.c,
  pp_formed_quote_relex.c, pp_paste_middle_{param_outer,literal_outer,digraph,unused}.c, pp_paste_chain_params.c, pp_lone_quote_alone.c,
  pp_dquote_alone.c, pp_nonlone_quote_alone.c, pp_prefixed_quote_alone.c, pp_system_paste_middle.c}. Per-file times were not
  printed by the harness; the whole run is the 6.7 s above.
- Header corrections under question 160: none. The four re-expected files kept the pre-registered lines (they match the rule).
- Note: the run does not check that each pin fails for the cause named in its header (a pass means the line set matched). The
  two-rule pins (A and B) pass on the set of lines; the "alone" and "formed" pins isolate each rule.
- Processes: none left running [R: no run_tests.py/viper_mutate.py/lint_viper.py process; the run finished in the foreground].
