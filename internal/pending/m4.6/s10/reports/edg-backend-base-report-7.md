# edg-backend-base report 7 (session 10): differential of c7 against base (6e27aaf7): PASS, nothing outside the pre-registration (five new test files appeared during pass 1; a second pass covers them)

Outcome: every pre-registered claim holds. No STOP. [R] all from commands I ran (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/edg-backend-base/run_diff.sh c7, compare.sh c7, a second rejections/rejtexts pass, the lint); outputs in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c7/ (compare.out, compare2.out, times.txt, regen.log, rejections.log/.txt/.diff (pass 2), rejections-pass1.*, rej-out/ (pass 2), rej-out-pass1/, vpr/, st/, added-rows.tsv, added-itemized.txt, only-new.txt, new-vpr-lint.log). Times: st 18 s, rejections 515 s, regen 990 s, rejtexts 140 s (pass 1, under load 13). Nothing of mine is running.

## The tree moved once
Hashes of all files under tests/ and doc/modules/ROOT/examples: 11197 at the start, 11203 at the end of pass 1. Added during pass 1 (none removed, none changed): tests/annotations/negative/pp_counter_command_line_unreadable_body.c, tests/scalar/negative/config_read_command_line_paste_gate_utf8.c, config_read_command_line_unreadable_body.c, config_read_unreadable_define_body.c, config_read_unreadable_define_body_header.c, and tests/scalar/negative/headers/config_unreadable_body.h (mtime 23:02 to 23:06 UTC, about 15 to 19 min into the run). So the end-of-pass-1 tree DIFFERS from snapshot D by these 6 untracked files (c7's tree = D + those 6; the 11197 files of D are unchanged). They are all negative/ tests (no Viper), so the regeneration is unaffected. Pass 1's rejections (4857 runs) had not seen them; its rejtexts saw some. I therefore repeated rejections.py (-j 3) and rejtexts.py (-j 3) once on the then-stable tree (hashes at the end of pass 2 equal to those at the end of pass 1, 11203 files): those are the numbers below. [I: the snapshot-D equality at the start was not re-hashed against D; only the 6-file addition is established.]

## 1. Regeneration (c7, -j 2, from $W): 12709 expected, 12709 written, 0 missing
- Common files: 25384 (vpr + map), byte-identical (0 differ), including tests/annotations/pp_paste_ident_outer_harmless.c (4 files) and the five tests c3 refused (20 files), compared one by one: all identical.
- Only in base: exactly 8 files (tests/memory/lit_has_paste_not_a_file_query.c and tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c, both modes, vpr and map).
- Only in c7: 34 files = the same 17 pairs as c6 (list identical to c6's only-new.txt; each byte-identical to c6's): doc/modules/ROOT/examples/verifying/config_macro_fixed.c (both modes), tests/annotations/config_own_macro_cpp.cpp (c++20), tests/scalar/config_define_in_macro_argument.c, config_define_operand.c, config_define_operand_digraph.c, config_names_in_comments_and_strings.c, config_no_paste_one_letter_names.c, config_own_macro_defined.c, config_own_macro_ifdef.c (both modes each).

## 2. Rejections (c7/bin) against base/rejections.txt (pass 2, tree stable)
- 4867 runs, 7021 lines (base 4731 / 6873). 0 lines removed or changed, 148 added = 136 runs over 73 files. Itemized: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c7/added-itemized.txt (all rows: added-rows.tsv). Rows by tag: 128 config_macro_read, 14 preprocessor_scan_incomplete, 4 preprocessor_state_change, 2 exp_identifier (config_read_linux_identifier.c, L11, as its header expects).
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
  - pp_counter_command_line_unreadable_body.c | c++20+c23 | preprocessor_scan_incomplete | L0
  - pp_counter_hidden_control.c | c++20+c23 | preprocessor_state_change | L9
  - pp_counter_hidden_digsep.c | c++20+c23 | preprocessor_state_change | L9
  - tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c | c++20+c23 | config_macro_read | L15,9
  - config_read_char_literal.c | c++20+c23 | config_macro_read | L7
  - config_read_command_line.c | c++20+c23 | config_macro_read | L0,9
  - config_read_command_line_paste_concat.c | c++20+c23 | config_macro_read | L0
  - config_read_command_line_paste_gate_utf8.c | c++20+c23 | config_macro_read | L10
  - config_read_command_line_paste_system_cfg.c | c++20+c23 | config_macro_read | L0
  - config_read_command_line_paste_undefined.c | c++20+c23 | config_macro_read | L8
  - config_read_command_line_tainted_unused.c | c++20+c23 | config_macro_read | L0
  - config_read_command_line_undefined.c | c++20+c23 | config_macro_read | L0,9
  - config_read_command_line_unreadable_body.c | c++20+c23 | preprocessor_scan_incomplete | L0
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
  - config_read_macro_body_used.c | c++20+c23 | config_macro_read | L13,8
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
  - config_read_unreadable_define_body.c | c++20+c23 | preprocessor_scan_incomplete | L1,9
  - config_read_unreadable_define_body_header.c | c++20+c23 | preprocessor_scan_incomplete | Ltests/scalar/negative/headers/config_unreadable_body.h:1,tests/scalar/negative/headers/config_unreadable_body.h:2
- The 73 files = 72 new test files + the pair's negative test (tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c, both modes, config_macro_read at L9 and L15). Against git status --short -uall tests/ doc/ (83 untracked): 72 have rows; the other 11 have none: the 9 verified tests above, doc/modules/ROOT/examples/verifying/config_macro_rejected.c (doc example, outside rejections.py's scope) and the header tests/scalar/negative/headers/config_unreadable_body.h. 72 + 11 = 83.
- Compared with c6's additions (report 5): the same 126 runs plus 10 runs (5 new files x 2 modes: pp_counter_command_line_unreadable_body.c scan_incomplete L0; config_read_command_line_unreadable_body.c scan_incomplete L0; config_read_command_line_paste_gate_utf8.c config_macro_read L10; config_read_unreadable_define_body.c scan_incomplete L1 and L9; config_read_unreadable_define_body_header.c scan_incomplete at the header's lines 1 and 2), and no c6 row changed.
- The 124 existing preprocessor_state_change rows are intact (base 124, c7 128: +4 = the new pp_counter_hidden_control.c and pp_counter_hidden_digsep.c rows of c6's report; no removal or change in the diff).
- NO existing test is newly preprocessor_scan_incomplete: base has 0 rows with that tag; c7 has 14 and all 14 belong to new files: Counted by file: pp_counter_command_line_unreadable_body.c (2 rows), config_read_command_line_unreadable_body.c (2), config_read_unreadable_define_body.c (4), config_read_unreadable_define_body_header.c (4), config_read_hidden_direct_dollar_number.c (2) = 14. The diff has no removed or changed line, and every added file is a new file except the pair, so no existing test (system-macro-reaching included) gets it: the existing run set is unchanged.
- Raw texts (rejtexts pass 2, -j 3): 4867 files, every run exit 2. The 4731 base files all present and identical after normalization (paths of base-wt/bin only; the sysroute_* and system_route_rejected runs included: 0 files differ); 136 new files = the 136 added runs.

## 3. VIR self-test with c7's cerastes-vir-selftest: 4802 lowering, 1418 rejection cases, 0 problems; diff -rq with base/st: identical (9604 files).

## Lint of the new .vpr files: CERASTES_JOBS=1 python3 scripts/lint_viper.py on the 17 only-in-c7 .vpr files (list: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c7/new-vpr-list.txt; the same 17 as c6's, byte-identical to them): "lint_viper: 17 files clean", exit 0 (log /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c7/new-vpr-lint.log).
