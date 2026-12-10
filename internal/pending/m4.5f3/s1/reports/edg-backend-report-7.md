# edg-backend report 7 (M4.5f3 session 1): the joint proof of Part A on frozen/a

Outcome: PASS on every check, with the differences listed below. Frozen binaries `build/m4.5f3/s1/frozen/a/` (cerastes 718305ac, cerastes-fe 4f0069e4,
vir-selftest 7f83df56); `git diff -- src include | sha256sum` of the live tree at the end of the run: df21fa58 (equal to the freeze's) [R]. Outputs in `build/m4.5f3/s1/a/`.
Machine limit kept (-j 6; one tool at a time). No process of mine is left running.

1. **Viper** [R]. `scripts/regen_vpr.py --out build/m4.5f3/s1/a/vpr --cerastes build/m4.5f3/s1/frozen/a/cerastes -j 6`: expected 10110, written 10104, missing 6
   (73 s; log `a/regen.log`). The 6 are the new tests `tests/annotations/negative/seq_of_out_of_range.c`, `seq_of_unsigned_negative.c`, `seq_of_variable_element.c` in both modes
   (e.g. "nothing to verify": the front end rejects them before Viper; the test-mutator is correcting these). `scripts/vprdiff.py base/vpr a/vpr` (`a/vprdiff.txt`):
   "compared 10104 entries (9974 in both): 9974 identical, 0 differences; 0 allowed, 0 unexpected"; entries only in the base: 0; only in the new tree: 130 (65 tests x 2 modes),
   all new files: 66 in `tests/annotations`, 64 in `tests/annotations/negative` (list: `a/new-files.txt`). No base file changed, none vanished.
2. **VIR self-test** [R]. `frozen/a/cerastes-vir-selftest build/m4.5f3/s1/a/selftest`: "4361 lowering cases written, 1075 rejection cases checked, 0 problems"
   (base: 4332 and 1040). `diff -rq base/selftest a/selftest` (`a/selftest.diff`): 0 differing files, 0 only-in-base, 58 only-in-new (29 cases x .vpr/.map): the 4332 old outputs are
   byte-identical. The 29 new cases: seq_a3_{at_negative_fail, at_past_end_fail, cond_check, cond_check_wrong_arm, contract, contract_at_fail, drop_negative_fail,
   drop_past_len_fail, guarded_row, len_as_count, len_returned, len_returned_unbounded_fail, loop_invariant, loop_invariant_at_fail, no_sequence_no_prelude, ops_check,
   ops_check_vacuity, prelude_printed_once_when_used, reverse, reverse_at_wrong_index_fail, reverse_measure_fail, rows_at_the_boundaries, sum, sum_applied, sum_wrong_bound_fail,
   take_negative_fail, take_past_len_fail, types_printed, unguarded_row_fail}.
3. **Rejections** [R]. `scripts/rejections.py a/rejections.txt --base base/rejections.txt --bin-dir frozen/a -j 6` (`a/rejections.log`, 93 s): 3463 runs (base 3399), 5440 lines;
   vs base: 0 removed, 0 changed, 102 lines added (64 runs, 32 new test files, all in `tests/annotations/negative`, both modes): 60 `cerastes-sequence`, 18 `cerastes-spec_call_in_code`
   (the `seq_typeof_*` tests), 12 `cerastes-annotation_macro_changed` (`seq_macro_define_*`, `seq_macro_undef_take`), and the EDG's own 8 `incompatible_operands`, 2 `exp_primary_expr`, 2 `expr_not_object_pointer`
   (`seq_reject_mismatch_*`, `seq_reject_mistype_*`, `seq_reject_operators`, `seq_reject_cast`). The 32 files: seq_macro_define_{ghost,lemma,len,seq,tag}, seq_macro_undef_take, seq_of_no_element, seq_reject_{behind_pointer,cast,
   concat_integer,element_type,global,in_code,index,local,local_initializer,member,mismatch_concat,mismatch_cond,mismatch_equal,mistype_kind,mistype_pair,operators,parameter,result}, seq_typeof_{hand_at,hand_concat,hand_drop,hand_nested,hand_take,in_code,in_type}.
   No `<verified>`, `<error:...>` or `<frontend-ok>` line anywhere. (The tool's exit status is 1 because the record differs from the base, as it always does when lines are added.)
   `rejtexts.py a/rej-out frozen/a -j 6` (`a/rej-out.log`: 3463 runs, 72 s; the script is `internal/pending/m4.5f5/s4/tools/rejtexts.py`): the 3399 base files, compared after
   normalising the first line (the binary's path): **17 files differ** (`a/rej-out.diff`), all texts:
   - 15 files (the `unsupported_type`/`unsupported_annotation` texts of `array_rows_struct_elem_value_limit`, `matrix_value_limit_eight`, `matrix_value_limit_eight_literal_init`,
     `matrix_value_reject_reads`, `pred_reject_predicate_forms`, `pred_reject_two_parameters`, `struct_array_reject_limit`, `struct_member_array_struct_reject_forms`): Commit R's rewordings
     ("M4.5f3" -> "M8"/the real home). Each is byte-identical to `commit-r/rej-out` (checked: the only files where a/rej-out differs from commit-r/rej-out are the next two).
   - 2 files (`tests/memory/negative/reject_pure_returns_pointer.c`, c23 and c++20, line 17): A2's text change in the `pure_function` diagnostic: "does not return `bool`, an integer or an enumeration" ->
     "does not return `bool`, an integer, an enumeration or a sequence" (a pointer or a structure: M8). Same error tag, same line; the `expect:` of the test is unchanged. Not in the plan's Flips; reported as a text-only deviation for you to accept.
   The two `macro_define_cerastes_*` warnings say line 148/150 again (as the base; N11).
4. `python3 scripts/run_tests.py --check-headers`: "8734 of 8734 headers ok, 0 orphan golden files, 1 skipped" (the skip is tests/differential/verifast), rc 0 [R].
5. `scripts/format.sh --check`: "118 files conform", rc 0 [R].

Earlier in this stretch (done, in the addendum of report 6): `len_exact` for the index/count of `_at`/`_take`/`_drop`; `seq_reject_local.c` gives `sequence` at L13 and L18 in both modes.
Not run: the full test suite (needs your go; one runner at a time).
