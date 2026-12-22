# edg-backend-base report 4 (session 10): differential of c5 against base (6e27aaf7): PASS on the base set; the new-test part moved under me (files listed); no STOP

Outcome: every pre-registered claim about the BASE set holds: regen common files byte-identical, only-in-base exactly the 8 files of the re-expected pair, the 5 tests c3 refused identical to base, rejections 0 removed/changed, raw texts of the 4731 base runs identical after normalization, VIR self-test identical. The new tests changed under the run (list below), so the new-test side was completed by a second pass (regen2, rejections2) on a stable tree; 10 more new files appeared after that pass and are NOT covered. [R] all from commands I ran: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/edg-backend-base/run_diff.sh c5 and compare.sh c5, plus the second pass; outputs in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c5/ (compare.out, times.txt, times2.txt, regen.log, regen2.log, rejections.log/.txt/.diff, rejections2.log/.txt/.diff, rej-out/, vpr/, vpr2/, st/, added-rows2.tsv, added-itemized.txt, only-new.txt). Never more than 3 verifier runs of mine live; the machine load was 15 to 18 from others (times: st 15 s, rejections 422 s, regen 953 s, rejtexts 212 s; second pass: regen2 1 s, rejections2 about 11 min). Nothing of mine is running.

## Files that changed under me (snapshot of every file under tests/ and doc/modules/ROOT/examples taken about 1 to 2 min after the first pass started, again at its end, again at the second pass; c5-allhash-*.txt)
- Added after the snapshot: tests/annotations/negative/config_read_cpp_isascii.cpp, tests/scalar/config_no_paste_one_letter_names.c, tests/scalar/negative/config_read_float_snan.c, tests/scalar/negative/config_read_paste_one_letter_names.c.
- Removed (moved to negative/): tests/scalar/config_paste_one_letter_names.c. The first regen had it expected and reports it MISSING (both modes: "Compilation terminated", it was gone when the run reached it); c4's report listed it as a new verified test.
- Content changed (all untracked new tests): tests/scalar/negative/config_read_paste_linux_if.c, config_read_paste_unix_code.c, config_read_paste_unix_if.c.
- No tracked file's content changed. Between the end of pass 1 and pass 2 nothing changed.
- Appeared AFTER pass 2 (untracked list now 76, was 66; not run by me): tests/annotations/negative/config_read_hidden_paste_dollar_digsep.cpp, tests/annotations/negative/pp_counter_hidden_control.c, pp_counter_hidden_digsep.c, tests/scalar/negative/config_read_hidden_direct_control.c, config_read_hidden_direct_digsep.c, config_read_hidden_direct_dollar_number.c, config_read_hidden_paste_control.c, config_read_hidden_paste_dollar_digsep.c, config_read_hidden_paste_utf8_digsep.c, config_read_hidden_paste_value_dollar.c.

## 1. Regeneration (c5, -j 2, from $W): 12709 expected, 12707 written, 2 missing (the moved test, above), 953 s
- Common files: 25384, byte-identical (0 differ), including the 5 tests c3 refused (loop_heap_read_chain_trap, struct_member_array_struct_{access,init,uninit}, warn_accepted_neighbours).
- Only in base: exactly 8 files (tests/memory/lit_has_paste_not_a_file_query.c and tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c, both modes, vpr and map).
- Only in c5 (pass 1): 30 files = 15 pairs, new tests: doc/modules/ROOT/examples/verifying/config_macro_fixed.c (both modes), tests/annotations/config_own_macro_cpp.cpp (c++20), tests/scalar/config_define_in_macro_argument.c, config_define_operand.c, config_define_operand_digraph.c, config_names_in_comments_and_strings.c, config_own_macro_defined.c, config_own_macro_ifdef.c (both modes each). Second pass (regen --only over the 48 non-negative new files: 17 files expected, 17 written, 0 missing): the same 15 pairs byte-identical to pass 1 (30 files compared, 0 differ) plus tests/scalar/config_no_paste_one_letter_names.c (both modes, 4 files; new verified test, only in pass 2). So only in c5 = 17 pairs / 34 files, all new tests.

## 2. Rejections (c5/bin) against base/rejections.txt
- Pass 1 (tree moving): 4831 runs, 6981 lines, 0 removed or changed. Pass 2 (stable tree, -j 1): 4836 runs, 6986 lines (base 4731 / 6873): 0 lines removed or changed, 113 lines added = 105 runs added over 57 files. Itemized (file | modes | tag | lines) in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c5/added-itemized.txt; every row is cerastes-config_macro_read except config_read_linux_identifier.c (both modes, exp_identifier L11: EDG's own #40, as its header expects). Count of rows per tag: 111 config_macro_read, 2 exp_identifier. Rows (tests/scalar/negative/ or tests/annotations/negative/ only for the .cpp ones; cpp = c++20 only):
  - config_read_cpp_exceptions.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_gxx_rtti.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_has_builtin.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_has_cpp_attribute.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_has_feature.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_isascii.cpp | c++20 | config_macro_read | L13
  - config_read_cpp_libcpp_clang_ver.cpp | c++20 | config_macro_read | L8
  - config_read_cpp_libcpp_version.cpp | c++20 | config_macro_read | L8
  - config_read_cpp_raw_string.cpp | c++20 | config_macro_read | L7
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
- The 57 files = 56 new test files + the re-expected pair's negative test tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c (both modes, config_macro_read at L9 and L15). Check against the untracked list at pass 2 (66 files, git status --short -uall tests/ doc/): 56 of them have rejection rows; the other 10 have none: the 8 verified new tests (config_macro_fixed.c, config_own_macro_cpp.cpp, config_define_in_macro_argument.c, config_define_operand.c, config_define_operand_digraph.c, config_names_in_comments_and_strings.c, config_own_macro_defined.c, config_own_macro_ifdef.c) plus tests/scalar/config_no_paste_one_letter_names.c (verified) = 9, plus doc/modules/ROOT/examples/verifying/config_macro_rejected.c (a doc example, outside rejections.py's scope of tests/). 56 + 10 = 66. Runs: 9 cpp files (c++20 only) + 48 files x 2 modes = 105.
- Position-less (L0) refusals, from the raw texts (rejections.py records them as L0 rows): config_read_command_line.c (L0 and L9), config_read_command_line_undefined.c (L0 and L9), config_read_command_line_paste_concat.c (L0), config_read_command_line_paste_system_cfg.c (L0), config_read_command_line_tainted_unused.c (L0), config_read_command_line_unused.c (L0), each both modes; config_read_command_line_paste_undefined.c has L8.
- Raw texts (rejtexts, -j 3, run during/after pass 1; 4836 runs, all exit 2, the same run count as pass 2): the 4731 base files all present, 0 differ after normalizing paths; 105 new files (= the 105 added runs of pass 2).

## 3. VIR self-test with c5's cerastes-vir-selftest: 4802 lowering, 1418 rejection cases, 0 problems; diff -rq with base/st: identical (9604 files). No lint of c5's Viper.

## Open
- The 10 hidden_* / pp_counter_hidden_* files above (and any later ones) have no run of mine; give me the word and I run rejections/regen --only on them with c5 (a few minutes), or on a later freeze.
