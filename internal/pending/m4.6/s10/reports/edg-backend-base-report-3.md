# edg-backend-base report 3 (session 10): differential of c4 against base (6e27aaf7): PASS, nothing outside the pre-registration

Outcome: all three pre-registered items hold. No STOP. [R] everything is from commands I ran (/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/edg-backend-base/run_diff.sh c4 and compare.sh c4; outputs in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c4/: compare.out, times.txt, regen.log, rejections.log/.txt/.diff, rej-out/, st/, added-rows.tsv, added-itemized.txt, only-new.txt). Run from $W with c4's binaries (c4/bin symlinks); at most 3 verifier runs at once. Nothing of mine is running. Times: st 14 s, rejections 306 s, regen 621 s, rejtexts 80 s.

## 1. Regeneration (c4, -j 2): 12709 files expected, written 12709, missing 0 (600 s)
- Common files: 25384 (vpr + map), byte-identical: 0 differ. (c3's 5 refused tests, loop_heap_read_chain_trap, struct_member_array_struct_{access,init,uninit}, warn_accepted_neighbours, are back and identical to base.)
- Only in base: exactly 8 files = tests/memory/lit_has_paste_not_a_file_query.c and tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c, each in c++20 and c23, .vpr and .map. Nothing else.
- Only in c4: 34 files (17 test-mode pairs), all new tests: doc/modules/ROOT/examples/verifying/config_macro_fixed.c (both modes); tests/annotations/config_own_macro_cpp.cpp (c++20); tests/scalar/config_define_in_macro_argument.c, config_define_operand.c, config_define_operand_digraph.c, config_names_in_comments_and_strings.c, config_own_macro_defined.c, config_own_macro_ifdef.c, config_paste_one_letter_names.c (both modes each). (c3 had 8 tests / 30 files: config_paste_one_letter_names.c is the new one.)

## 2. Rejections (c4/bin; rejections.py -j 1, --base base/rejections.txt)
- 4821 runs, 6971 lines (base 4731 / 6873). diff against base: 0 lines removed or changed, 98 lines added = 90 runs added, over 49 test files. Itemized (file | modes | tag | lines) in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c4/added-itemized.txt; all 98 rows in /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c4/added-rows.tsv. In short: every row is cerastes-config_macro_read except two rows of one test: tests/scalar/negative/config_read_linux_identifier.c, both modes, exp_identifier at L11 (EDG's own #40; its header expects exactly that: "rejected exp_identifier @ L11"; no config_macro_read there, by design). Rows by test (tests/scalar/negative/ unless shown; both modes unless marked cpp = c++20 only):
  - config_read_cpp_exceptions.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_gxx_rtti.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_has_builtin.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_has_cpp_attribute.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_has_feature.cpp | c++20 | config_macro_read | L7
  - config_read_cpp_libcpp_clang_ver.cpp | c++20 | config_macro_read | L8
  - config_read_cpp_libcpp_version.cpp | c++20 | config_macro_read | L8
  - config_read_cpp_raw_string.cpp | c++20 | config_macro_read | L7
  - tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c | c++20+c23 | config_macro_read | L9,15
  - config_read_char_literal.c | c++20+c23 | config_macro_read | L7
  - config_read_command_line.c | c++20+c23 | config_macro_read | L0,9
  - config_read_command_line_tainted_unused.c | c++20+c23 | config_macro_read | L0
  - config_read_command_line_undefined.c | c++20+c23 | config_macro_read | L0,9
  - config_read_command_line_unused.c | c++20+c23 | config_macro_read | L0
  - config_read_define_body_same_line.c | c++20+c23 | config_macro_read | L7
  - config_read_edg_code.c | c++20+c23 | config_macro_read | L11
  - config_read_edg_defined.c | c++20+c23 | config_macro_read | L7
  - config_read_elif.c | c++20+c23 | config_macro_read | L9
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
  - config_read_paste_linux_if.c | c++20+c23 | config_macro_read | L8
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
- The 49 files = 48 new test files + the re-expected pair's negative test (tests/memory/negative/lit_has_paste_not_a_file_query_wrong.c, both modes, config_macro_read at L9 and L15). Check against git status --short -uall tests/ doc/ (taken before and after the run, identical): 58 untracked files; 48 of them have rejection rows (every added file except the pair is in that list: comm shows no added file that is not new apart from the pair); the other 10 new files have no rejection rows: the 9 verified tests of item 1 (config_macro_fixed.c, config_own_macro_cpp.cpp, 7 scalar/config_*) and doc/modules/ROOT/examples/verifying/config_macro_rejected.c, a doc example outside rejections.py's scope (tests/ only; it has no Viper in item 1 either). 48 + 10 = 58. Runs: 8 cpp (c++20 only) + 41 files x 2 modes = 90 runs.
- Position-less refusals (L0; the command-line macros), listed from the raw texts and now also recorded by rejections.py (its run_tests.py is modified in $W, which the script imports; the base record came from the tip's scripts): config_read_command_line.c (L0 and L9), config_read_command_line_undefined.c (L0 and L9), config_read_command_line_tainted_unused.c (L0), config_read_command_line_unused.c (L0), each in c++20 and c23: 8 runs; raw texts say: error #cerastes-config_macro_read: the macro "X", defined on the command line, holds the macro "..." in its replacement list ...
- Raw texts (rejtexts, -j 3): 4821 files, every run exit 2. The 4731 base files: all present, 0 differ after normalizing the base-wt scripts path and the bin dir; 90 new files = the 90 added runs. Nothing else.

## 3. VIR self-test with c4's cerastes-vir-selftest: 4802 lowering, 1418 rejection cases, 0 problems; diff -rq against base/st: identical (9604 files). No lint of c4's Viper.

## Notes
- Base 12696 files in base's MANIFEST count test-mode pairs (vpr+map each); 12696 - 4 pairs + 17 pairs = 12709 = c4's count. [R]
- /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c2/ and /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/c3/ are kept as they are (c3's report 2 stands as history).
