# test-mutator, report 1 (part W: ties, goldens, harness, CI, self-test rows). DONE, uncommitted. FILES FREE.
W = .claude/worktrees/cxx-library; S = W/build/cxx-library/s2. No `expect:` line changed; check.sh's VIR floors left at 5938/1895.

## STOPS: four existing self-test rows fail on the new driver (built 12:52:55), not named in my briefing, not touched
All in test_run_tests.py, UserHeaderPassedByTests (41 tests, failures=4; frozen copy of the driver; log S/test-mutator/uhp.log):
1. test_a_copy_of_the_librarys_cstdlib_before_a_copy_of_the_shim_is_refused (macro='VLIBC_STDLIB_H'): the accepted twin (line 25085,
   c++20, --stdlib=libstdc++ -II2) expects exit 3; now exit 2, `verifier_header_name` at `#ifdef VLIBC_STDLIB_H` (item 10).
2,3. test_a_header_read_again_by_quotes_that_asks_it_is_refused_by_its_tokens (c23, c++20): the accepted twin without -Iinc (25333)
   expects exit 3; now exit 2, `ambiguous_source_text` for `#include_next` in the program's inc/limits.h (question 2142).
4. test_dash_I_of_another_librarys_directory_is_refused: expects one `error #` line; now exit 2 with `cerastes: error: -I... is not
   supported: it is ... a directory of the C++ library libstdc++ 15` and no `error #` line (item 5's command-line refusal).

## Tied to libc++ (24, `// verify-options: --stdlib=libc++`, reason at the end of the Pins comment; no line an expect names moved)
tests/annotations/: macro_channel_feature_libcxx, macro_channel_libcxx_nested_ok
tests/annotations/negative/: config_read_cpp_isascii, config_read_cpp_libcpp_clang_ver, macro_channel_feature_libcxx_wrong,
  macro_channel_libcxx_code, macro_channel_libcxx_nested, pp_lone_quote_relex, pp_system_macro_libcxx
tests/memory/negative/: const_arr_ptr_null_callback, const_arr_ptr_null_library_{leaf,local,static},
  null_computed_{global,static,value}_wrong, reject_system_index_{bound,folded,member,walk}_wrong
tests/scalar/negative/: reject_constant_dropped_capacity_bound_wrong, reject_library_class_sizeof_wrong (until session 3),
  reject_mode_query_names, reject_mode_query_names_static_assert
Goldens: ten <t>.cpp.golden -> .libc++.golden (content unchanged) + new .libstdc++.golden; 45 lines differ, all std::__1:: -> std::.

## What check.sh and CI gained
- check.sh: new step "second pass" (Linux only, `uname -s`): run_tests.py --stdlib=libc++ (--long when CERASTES_LONG=1); parts run
  `check_parts.py second-pass PART`. Keep-going: report build/check-time-limits-libcxx.txt, joined to the main one; its lost tests
  rerun alone with --stdlib=libc++; the NOT green line says "the second pass" / "the tests stage and the second pass".
- check_parts.py: stage `second pass`; subcommand second-pass (parts `libcxx` and `long`); run-tests refuses `libcxx`.
- ci_profile.py: part `libcxx` for Linux in both tiers (14 jobs a push, 42 a nightly); ci_toolchains.toml comment. ci.yml not
  changed (its head comment does not list `libcxx`).
- walker_oracle.py, check_doc_examples.py read goldens per library; regen_vpr.py, rejections.py, mutate.py skip a tie whose library
  is missing, by name. ci-linux pins and mutation rows follow edg-backend-A's lines. The two plan rows are tied to libc++, each
  with a libstdc++ counterpart.

## Ran
- 24 ties + 10 goldens, prover, frozen driver: 39 passed, 0 failed; goldens again with --stdlib=libc++: 10 passed.
- Self-tests: all of test_run_tests (179 classes) and walker_oracle in a first run (stopped on your word in lint_viper); rerun of
  the reds + check_parts, mutate, run_contracts, object_identity, shim_fingerprint: 93 classes, 2 red. FaultyShimTests was a relink
  (PermissionError/status 2): alone under build.lock 5 OK; shim_fingerprint.py --all 0 differences. The other is the stops above.
- RealTagCoverageTests was red for `verifier_header_name` (tests ahead of diagnostics.def); not rerun: your successor's.
- Harness mutants: 22 killed, 0 survived (3 rechecked: their first red in the copy tree was an artifact).
- --check-headers 15671/15671 before the successor's new files; its later reds are those files. tests/README.md not mine.
- NOT run: BootstrapGit/Hermetic/TreeScriptTwin (rewrite build/), lint and token suites, viper_mutate, vlibc_contracts, ci_rerun,
  run_selftests, check_paths suites; check.sh; macOS; --long.

## For tests/README.md
Tie line; goldens `<test>[.<mode>].<library>.golden`; second pass = check.sh step on Linux, CI parts `libcxx` and `long`.
Counsel: 0 calls. No process of mine runs; scratch copies and frozen drivers deleted.
