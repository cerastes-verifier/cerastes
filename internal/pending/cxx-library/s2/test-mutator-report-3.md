# test-mutator (third instance), report 3
W = .claude/worktrees/cxx-library (nothing committed). Logs: S/test-mutator3/.
## Outcome
- Every new and changed test of the session has run through the harness with the prover, then the libc++ second pass; all green after the
  corrections below (all in files new this session; no `expect:` line of an existing test changed).
- Hand-ins done: check.sh line (+ test_check_parts command list); SuccessLineTests, OtherCxxLibraryReadTests, tag reason entry
  (RealTagCoverageTests OK); 2152 edit (test renamed: test_the_platforms_skipped_names_are_cerastes_alone_...); IncludeEvidenceTests.
  Ran: those classes 12 OK (with the two guard cases), test_check_parts 83 OK, test_stdlib_macros 24 OK, check_parts verify,
  --check-headers 15778/15778; stdlib_macros.py default run 903 runs, 0 unlisted. VIR floors untouched.
- Not mine, left red: the three UserHeaderPassedByTests rows (2153). Not rerun by me: the other classes of test_run_tests.py.
- Not done: 2040's lists and tests (no il-analyst-2 report, no rule text).
## Added
- tests: vlibc header_name_pop_macro (negative), header_name_push_macro_after_include (+_wrong), header_name_labs_after_guard;
  annotations config_read_cpp_wide_overloads, _wide_overload_pick, _wide_overload_define, config_read_c_wide_overloads (+_wrong, C
  unaffected), config_read_cpp_libstdcxx_assertions, config_define_libstdcxx_assertions (+_wrong).
- IncludeEvidenceTests: 16 accepted and 4 refused include shapes, silicon_timeout (no prover), success-line note. Non-vacuity, by a
  mutant binary that takes every include line for processed: 6 failures.
- stdlib_macros.py: `--language c23`, `--own-headers` (not in the default run, no list entries, no stale report). 5 self-tests,
  12 new mutants killed, the 20 old still killed. C23 over stddef/stdatomic/limits.h: 155 unlisted differences (for 2040).
- pop_macro wrong program: gcc-16, clang-21, g++-16, clang++-21 all return arm 2; cerastes's claim without the rule is arm 1.
## Expectations or programs corrected after a run (files new this session)
- config_define_libstdcxx_assertions_wrong L11->L13, config_read_c_wide_overloads_wrong L11->L14: postcondition is at the return.
- config_read_cpp_libstdcxx_assertions L11->L10, L17->L16: my miscount. wide_overloads: a function added ("nothing to verify").
- header_name_namespace_command_line L11->`@ none`: a command-line body has no place (the record says so).
- header_name_namespace_splice L8->L7: reported where the spliced token starts.
- header_name_decltype L8->L10: the template and variadic forms are refused first; now a plain `decltype(vlibc_abs(1))`.
- header_name_undef: `#undef cerastes_old` is `annotation_macro_changed`; now `#undef VLIBC_STDLIB_H`, L6->L7.
- push_macro pair: `#undef CERASTES_H` between push and pop is `annotation_macro_changed`; removed.
- exception_spec_same: `throw()` line removed (its warning 3182 is not allowed in a verified test).
- header_name_vlibc_cstdlib_own_guard: tied to libstdc++ (`VLIBC_CSTDLIB` is not defined over libc++; the second pass showed it).
- labs: a definition is `annotation_reserved_library`; now a declaration and a call, C only (C++: front-end errors behind the guard).
## For you
- Record 0083 "Tests": `decltype(vlibc_abs(t))` in a template cannot be reached (templates are refused first).
- `throw()` accepted beside `noexcept` is pinned by no test; it needs the warning tag in VERIFY_WARNING_TAGS (a decision).
- include_evidence compares file and line, not the reading: the mutant accepted "live only after the read" with no mismatch (the
  outcome assertion caught it). Today's one shortcut (outside every group) is true of every reading; a second one would need more.
- The first harness run lost 24 results to a relink (Permission denied); rerun green.
Counsel: 0 calls. Mutant binary and archive deleted; no process of mine runs.
