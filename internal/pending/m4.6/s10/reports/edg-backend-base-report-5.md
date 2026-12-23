# edg-backend-base report 5 (session 10): differential of c6 against base (6e27aaf7): PASS, nothing outside the pre-registration

Outcome: every pre-registered claim holds, including the 10 files the c5 pass missed (they are in this run's tree). No STOP. [R] all from commands I ran (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/edg-backend-base/run_diff.sh c6, compare.sh c6, plus the checks below); outputs in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c6/ (compare.out, times.txt, regen.log, rejections.log/.txt/.diff, rej-out/, vpr/, st/, added-rows.tsv, added-itemized.txt, only-new.txt). Times: st 17 s, rejections 446 s, regen 816 s, rejtexts 109 s. At most 3 verifier runs of mine at once. Nothing of mine is running.

## The tree did not move
Every file under tests/ and doc/modules/ROOT/examples: 11197 files hashed at the start and at the end of the run: none added, removed or changed (c6-allhash-*.txt). The hashes of all 11197 files also equal the blobs of snapshot C (refs/tmp/m4.6-s10-snapC, 5dd13e4d): the tree I ran on is snapshot C's (snap-blobs.txt vs wt-blobs.txt, no diff).

## 1. Regeneration (c6, -j 2, from $W): 12709 expected, 12709 written, 0 missing
- Common files: 25384 (vpr + map), byte-identical (0 differ). That includes tests/annotations/pp_paste_ident_outer_harmless.c (both modes, vpr and map: present in base and c6, identical) and the five tests c3 refused (loop_heap_read_chain_trap, struct_member_array_struct_{access,init,uninit}, warn_accepted_neighbours: 20 files compared one by one, all identical).
- Only in base: exactly 8 files (tests/memory/lit_has_paste_not_a_file_query.c and tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c, both modes, vpr and map).
- Only in c6: 34 files = 17 test-mode pairs, all new verified tests: doc/modules/ROOT/examples/verifying/config_macro_fixed.c (both modes), tests/annotations/config_own_macro_cpp.cpp (c++20), tests/scalar/config_define_in_macro_argument.c, config_define_operand.c, config_define_operand_digraph.c, config_names_in_comments_and_strings.c, config_no_paste_one_letter_names.c, config_own_macro_defined.c, config_own_macro_ifdef.c (both modes each). (config_macro_fixed 2 pairs + config_own_macro_cpp 1 + 7 scalar tests x 2 = 17 pairs.)

## 2. Rejections (c6/bin, -j 1) against base/rejections.txt
- 4857 runs, 7007 lines (base 4731 / 6873). diff: 0 lines removed or changed, 134 lines added = 126 runs added over 68 files. Itemized (file | modes | tag | lines): /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c6/added-itemized.txt; all 134 rows: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c6/added-rows.tsv. Rows by tag: 126 cerastes-config_macro_read, 4 cerastes-preprocessor_state_change, 2 cerastes-preprocessor_scan_incomplete, 2 exp_identifier (config_read_linux_identifier.c, both modes, L11: EDG's own #40, as its header expects).
  - config_read_cpp_exceptions.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_gxx_rtti.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_has_builtin.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_has_cpp_attribute.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_has_feature.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_isascii.cpp | c++20 | config_macro_read | L13
  - config_read_cpp_libcpp_clang_ver.cpp | c++20 | config_macro_read | L8
  - config_read_cpp_libcpp_version.cpp | c++20 | config_macro_read | L8
  - config_read_cpp_raw_string.cpp | c++20 | config_macro_read | L7
  - config_read_hidden_paste_dollar_digsep.cpp | c++20 | config_macro_read | L10
  - pp_counter_hidden_control.c | c++20+c23 | preprocessor_state_change | L9
  - pp_counter_hidden_digsep.c | c++20+c23 | preprocessor_state_change | L9
  - tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c | c++20+c23 | config_macro_read | L9,15
  - config_read_char_literal.c | c++20+c23 | config_macro_read | L7
  - config_read_command_line.c | c++20+c23 | config_macro_read | L0,9
  - config_read_command_line_paste_concat.c | c++20+c23 | config_macro_read | L0
  - config_read_command_line_paste_system_cfg.c | c++20+c23 | config_macro_read | L0
  - config_read_command_line_paste_undefined.c | c++20+c23 | config_macro_read | L8
  - config_read_command_line_tainted_unused.c | c++20+c23 | config_macro_read | L0
  - config_read_command_line_undefined.c | c++20+c23 | config_macro_read | L0,9
  - config_read_command_line_unused.c | c++20+c23 | config_macro_read | L0
  - config_read_define_body_same_line.c | c++20+c23 | config_macro_read | L7
  - config_read_edg_code.c | c++20+c23 | config_macro_read | L11
  - config_read_edg_defined.c | c++20+c23 | config_macro_read | L7
  - config_read_elif.c | c++20+c23 | config_macro_read | L9
  - config_read_float_snan.c | c++20+c23 | config_macro_read | L9
  - config_read_flt_eval_method.c | c++20+c23 | config_macro_read | L8
  - config_read_fortify_if.c | c++20+c23 | config_macro_read | L7
  - config_read_gnuc_ifdef.c | c++20+c23 | config_macro_read | L7
  - config_read_has_builtin.c | c++20+c23 | config_macro_read | L7
  - config_read_hidden_direct_control.c | c++20+c23 | config_macro_read | L9
  - config_read_hidden_direct_digsep.c | c++20+c23 | config_macro_read | L9
  - config_read_hidden_direct_dollar_number.c | c++20+c23 | preprocessor_scan_incomplete | L1
  - config_read_hidden_paste_control.c | c++20+c23 | config_macro_read | L10
  - config_read_hidden_paste_dollar_digsep.c | c++20+c23 | config_macro_read | L10
  - config_read_hidden_paste_utf8_digsep.c | c++20+c23 | config_macro_read | L10
  - config_read_hidden_paste_value_dollar.c | c++20+c23 | config_macro_read | L10
  - config_read_include_guard.c | c++20+c23 | config_macro_read | L7
  - config_read_linux_identifier.c | c++20+c23 | exp_identifier | L11
  - config_read_linux_ifdef.c | c++20+c23 | config_macro_read | L7
  - config_read_macro_body_unused.c | c++20+c23 | config_macro_read | L7
  - config_read_macro_body_used.c | c++20+c23 | config_macro_read | L8,13
  - config_read_macro_parameter.c | c++20+c23 | config_macro_read | L7
  - config_read_optimize_ifdef.c | c++20+c23 | config_macro_read | L7
  - config_read_paste_defined.c | c++20+c23 | config_macro_read | L8
  - config_read_paste_defined_operator_linux.c | c++20+c23 | config_macro_read | L8
  - config_read_paste_defined_operator_undefined.c | c++20+c23 | config_macro_read | L8
  - config_read_paste_gate_comment_reach.c | c++20+c23 | config_macro_read | L10
  - config_read_paste_linux_if.c | c++20+c23 | config_macro_read | L8
  - config_read_paste_one_letter_names.c | c++20+c23 | config_macro_read | L10
  - config_read_paste_three_levels.c | c++20+c23 | config_macro_read | L10
  - config_read_paste_undefined.c | c++20+c23 | config_macro_read | L8
  - config_read_paste_unix_code.c | c++20+c23 | config_macro_read | L12
  - config_read_paste_unix_if.c | c++20+c23 | config_macro_read | L8
  - config_read_paste_va_opt.c | c++20+c23 | config_macro_read | L8
  - config_read_pp_number.c | c++20+c23 | config_macro_read | L7
  - config_read_pragma.c | c++20+c23 | config_macro_read | L7
  - config_read_skipped_group.c | c++20+c23 | config_macro_read | L8
  - config_read_splice_after_undef.c | c++20+c23 | config_macro_read | L8
  - config_read_splice_code.c | c++20+c23 | config_macro_read | L11
  - config_read_splice_if.c | c++20+c23 | config_macro_read | L7
  - config_read_splice_ifdef.c | c++20+c23 | config_macro_read | L7
  - config_read_stdc_hosted.c | c++20+c23 | config_macro_read | L7
  - config_read_tainted_has_builtin.c | c++20+c23 | config_macro_read | L8
  - config_read_tainted_ifdef.c | c++20+c23 | config_macro_read | L8
  - config_read_tainted_prereq.c | c++20+c23 | config_macro_read | L8
  - config_read_through_system_macro.c | c++20+c23 | config_macro_read | L8
  - config_read_undef_then_ifdef.c | c++20+c23 | config_macro_read | L8
- The 68 files = 67 new test files + the re-expected pair's negative test (tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c, both modes, config_macro_read at L9 and L15). Check against git status --short -uall tests/ doc/ (77 untracked files): 67 have rejection rows; the other 10 have none: the 9 verified tests above and doc/modules/ROOT/examples/verifying/config_macro_rejected.c (a doc example, outside rejections.py's scope of tests/). 67 + 10 = 77. Runs: 126 distinct (file, mode) runs; rejections.log lists 126 "added".
- EVERY EXISTING preprocessor_state_change and preprocessor_scan_incomplete verdict is unchanged: base has 124 preprocessor_state_change rows and 0 preprocessor_scan_incomplete; c6 has 128 and 2; the diff has no removed or changed line, so the 124 are intact; the 4 + 2 are additions of new tests only: tests/annotations/negative/pp_counter_hidden_control.c and pp_counter_hidden_digsep.c (both modes, preprocessor_state_change L9; 4 rows) and tests/scalar/negative/config_read_hidden_direct_dollar_number.c (both modes, preprocessor_scan_incomplete L1; 2 rows).
- The 10 files the c5 pass missed, now run: config_read_hidden_paste_dollar_digsep.cpp (c++20, config_macro_read L10); pp_counter_hidden_control.c and pp_counter_hidden_digsep.c (both modes, preprocessor_state_change L9); config_read_hidden_direct_control.c and config_read_hidden_direct_digsep.c (both modes, config_macro_read L9); config_read_hidden_direct_dollar_number.c (both modes, preprocessor_scan_incomplete L1); config_read_hidden_paste_control.c, config_read_hidden_paste_dollar_digsep.c, config_read_hidden_paste_utf8_digsep.c, config_read_hidden_paste_value_dollar.c (both modes, config_macro_read L10).
- Position-less (L0) refusals (command-line macros), from the rows: config_read_command_line.c and config_read_command_line_undefined.c (L0 and L9), config_read_command_line_paste_concat.c, config_read_command_line_paste_system_cfg.c, config_read_command_line_tainted_unused.c, config_read_command_line_unused.c (L0), each both modes (rejections.py records them as L0).
- Raw texts (rejtexts -j 3): 4857 files, every run exit 2. The 4731 base files are all present and identical after normalization (the base-wt scripts path vs $W, the base bin dir vs c6/bin; this includes the sysroute_* and system_route_rejected runs: they quote the compiled-in include path, which normalizes to the same text, so no differing file remains); 126 new files = the 126 added runs.

## 3. VIR self-test with c6's cerastes-vir-selftest: 4802 lowering, 1418 rejection cases, 0 problems; diff -rq with base/st: identical (9604 files). No lint of c6's Viper.
