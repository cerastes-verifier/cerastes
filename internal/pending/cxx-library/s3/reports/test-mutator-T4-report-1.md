# T4 report 1: all four items done; no wrong program verifies on x6 or xs6; nothing committed, no expect: line of a HEAD file changed
**Runs.** t-files-x (25 files, frozen/x6 and xs6, prover): default 45 passed, 0 failed; libc++ 16 passed, 0 failed, 14 skipped (tied).
--check-headers ok. Mutants on x6 (program_names, everyday, everyday_libcxx, using_std, names): 166, 125 killed, 41 stillborn, 0 survivors.
**1.** `remove_const_t<add_const_t<int>>` as accepted is now `remove_const_t<vector<int>::value_type>` (everyday, _libcxx, using_std, two _wrong);
the old form is a new must-fail line in template_list_computed, _libcxx, _using.
**2.** New in t-files-x: negative/template_list_computed_types (6 lines: common_type of a trait, a typedef of a trait, a trait as argument,
conjunction<..>::value_type, numeric_limits<..>::infinity() as a function type, `bool(a && x)`); template_list_program_names + _wrong
(struct K, app::value, time_point, map::value_type, numeric_limits<int>, a listed member type).
New in **t-files (part S)**: negative/reject_library_pair_computed_types (ct_min, n_epsilon, conj m1 inside std::pair). Its refusal is C9 on
xs6; on x6 and base the older library-size rule refuses the same lines with the same category, so it discriminates only with part S.
(run_tests: x6 default PASS; libc++ and xs6 checked by hook runs, the runner lock being busy: same three lines, same category.)
**3. T3's files did not hold on x6** (4 failures: they took sizeof of a std::pair or std::vector, which part S alone accepts). Changed:
value_of_types (two pair forms are now vector<..>::value_type), opened_std (remove_const_t form, `r == 1`, L11), names + _wrong
(`sizeof(add_pointer_t<vector<data>>)`, 8 / claimed 4).
**4. frozen/base with the prover verifies all 10 rejected files of t-files-x** (every line an older hole or a form C9 newly refuses; rc 0),
so each discriminates. reject_library_pair_computed_types: base refuses (size of a library class).
Wrong values confirmed with g++-16 / clang++-21: computed_types (e.g. 4 vs 1, conjunction 1 vs 8), value_of_types 4 vs 1, pair file 8 vs 4, 4 vs 16.
`bool(a && x)` and `add_pointer_t<is_trivial<S>>` give the same value on every compiler: refusals by rule.
**Note for the record.** A program's own struct with a member type or static member is refused by older rules, so the trait-member case
uses `std::vector<long>` as the picked class. Counsel calls: 0. Probes in S/test-mutator-T4/; state S/test-mutator-T4-state.md.
