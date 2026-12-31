# test-mutator T, report 1: items 1 to 11 done. scripts/stdlib_values.py is RED on 2 rows until the orchestrator decides.
W files: S/t-files.txt. N's files (in n-wt): S/t-files-n.txt and one line of n-wt/scripts/test_stdlib_macros.py (13 -> 19 aliases). Nothing committed or staged.
## Red rows (decision wanted; nothing dropped)
`sizeof std::__arm_array_cookie<char>` and `<int>` over libc++: the front end refuses the header's `__aligned__` (#1881, "alignment cannot be set to less than the default"), clang accepts; both give 16 (probed). Fail closed, not a wrong value; an EDG bug candidate. il-analyst's compare missed it (4 lines in his cmp log). The record has no mark for such a row. Recommended: drop the six `__arm_array_cookie` rows (reserved ARM-ABI internal).
## The check
- rows file: 14,638 rows in 40 `group` units (each its own headers), 34 `known edg-0043 libc++` marks. Result: libstdc++-16 13528, libc++-21 12020, libstdc++-15 13484 rows judged by every reader; 2 red, 34 known.
- time at -j 8: 141 s with load 27-33 (the other session); front end units 809 s of 1117 s summed, longest 43 s. Idle not measured; the 2-minute aim is missed under this load.
- added to the format: a line `group`; a mark holds in the libraries of its own condition; `differ` as item 8; a library the list asks nothing of is red; a g++-less libstdc++ row is red for the default library only.
- grouping was made by S/test-mutator-T/group/group.py (one-off; keep under internal/pending if rows are to be regenerated).
- self-test scripts/test_stdlib_values.py: 37 OK (real readers included). test_check_parts 83 OK, test_run_selftests 46 OK, check_headers 16514 ok, test_stdlib_macros (n-wt) 35 OK. Not run: run_selftests pool, test_run_tests, check.sh.
## Tests (against frozen/s1; N's against n2/n3): all pass
- Deleted unstaged (approved 2106, 2159, 2161): the three reject_library_class_sizeof*/reject_const_struct_copy_computed_member files.
- Lines of new tests corrected after first runs: const_struct_copy_library_size_libstdcxx L17->L16; reject_const_struct_copy_selected_list L14->L12; reject_library_member_in_a_structure_size gained two `unsupported_expression` lines (member and base refused too). Unused parameters and arrays removed for native-ok.
- write_behind: `rejected subscript_out_of_range` at both writes, as the plan says. 1617 under libstdc++: `catalog c = 3000000000` is `error conversion`; its must-verify holds 2147483647.
- C1 (e), new test: a list picked by `?:` reaches C1's own message, but AT THE OBJECT'S DECLARATION; no value I found passes the declaration and fails only at the copy.
- reject_array_bound_operand_library_class_wrong: stays rejected (now by C4); only its Pins comment changed.
- Not written: `std::array<int,3>` (reject_sizeof_std_array covers), noexcept (covered), the computed-template-argument tests (waiting for your message).
## Mutants
- library tests: 8 survivors, all in library_class_size_offset_libcxx (b[5] 4/6, /8 -> /7: same value; main's unreachable arm and fall-off). No entry added to tests/mutants-equivalent.txt.
- N's: presence 24 killed, 6 equivalent (dead `!defined` arm, main); cpuid 60 killed, 0 survivors.
## For you
- (a) of the addition says `T(e)`/`T{e}` is accepted; with s1 `sizeof(std::string("a"))` is refused by C7 and `sizeof(std::string{})` by the empty-braces rule (fail closed; the page must not promise them).
- check_doc_examples is red until a page includes examples/verifying/library_size.cpp by tag `source`.
Counsel calls: 0.
