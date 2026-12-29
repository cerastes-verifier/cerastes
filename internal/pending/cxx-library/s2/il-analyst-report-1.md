# il-analyst, briefing 1 (session 2). Outcome first.

## Job 1: the comparison before the switch. NO STOP.
No test outside the approved ties fails its `expect:` lines under libstdc++ 16, and none verifies there that is expected not to
(the two that verify, `macro_channel_libcxx_code` and `_nested`, are approved ties: they define `_LIBCPP_*` names that libstdc++
never reads).
Table: il-analyst/outcome.tsv (55 rows: 42 differing verify tests, 10 goldens, 3 rows of session 1 that no longer differ).
- 8892 verify tests (C++ mode, an include, not tied; tests/ and doc examples, long tier included), default against
  `--stdlib=libstdc++`, no prover: 42 differ. With the prover: all 42 hold under libc++; 18 FAIL under libstdc++, 24 hold.
- The 18, all approved: row 2: config_read_cpp_isascii, config_read_cpp_libcpp_clang_ver, macro_channel_libcxx_code, _nested,
  pp_lone_quote_relex, pp_system_macro_libcxx, reject_mode_query_names (7); 2128: null_computed_{value,static,global},
  const_arr_ptr_null_library_{leaf,local,static}, reject_system_index_{bound,walk}, reject_constant_dropped_capacity_bound,
  reject_mode_query_names_static_assert (10); reject_library_class_sizeof (until session 3).
- Approved but they HOLD (they then pin another rule, or the same): const_arr_ptr_null_callback (L25, L27: the function
  pointer initializer rule, not the computed null), reject_system_index_{folded,member} (the non-literal index rule, not the
  computed constant rule); macro_channel_feature_libcxx, its twin, macro_channel_libcxx_nested_ok (same diagnostics).
- The other 18 that differ and hold carry no tie and need none: same lines and categories (Viper/map, namespace in a type
  name; template_argument L15 prints std::array<char, 13UL> for 5UL).
- Front end, 487 golden/frontend-* tests: exactly the ten goldens change, 45 lines, `std::__1::` to `std::`, residual diff 0.
  Two more rows are an artefact of my script (`--stdlib=` added to C refused tests).
- Against session 1: no row new, no row with another outcome. Gone: reject_guard_defined_before_stdlib.c (C only now),
  reject_constant_dropped_bound and _sizeof (identical output under both, as session 1 found).
- Where: clang4, container cxxlib-s2 (lane ~/cerastes-cxxlib-s2/base at 9a8af61c23, vlibc 8034236, `--version` lists libstdc++ 16);
  the known row (isascii holds under libc++, fails under libstdc++) confirmed on both machines; peak load 145.
- Not run: tests without an include (session 1: 0 of 4210 differed), libstdc++ 15, C-mode tests (no library), macOS-only
  tests. No self-test run. Container kept.

## Job 2: the counterparts and the mode-query helpers (il-analyst/counterparts.md)
- Counterparts exist, measured, for: the feature macros, the two macro-channel rejections, the tainted read (_GLIBCXX_CLANG),
  isascii (with <ctype.h>), the lone quote, the mode names, all `- 32` null tests (the original's lines exactly), capacity
  `== 15` (the original's lines), 2032's `#ifdef LC_ALL` pair, catalog/streamoff. The four system_index tests' counterparts
  with `std::round_to_nearest` hold under both libraries and need no tie.
- None possible: a must-verify that reads _GLIBCXX_RELEASE (refused, config_macro_read); a libstdc++ `_Pragma` push macro
  (glibc's __glibc_macro_warning1 pins the widening instead, no tie); libstdc++ `__is_valid_range`;
  `sizeof(XS(LC_ALL))` (refused); openmode (refused: unsupported_type).
- Mode-query helpers: NOT none. `__gnu_debug::__valid_range` and `__check_singular` (refused in code, as a constant and in a
  bound; `static_assert(true ? true : ...)` verifies, value unused, though the same form with libc++'s `__is_valid_range`
  is refused by name); `_M_is_constprop` of <experimental/simd> (the header does not parse under cerastes: front-end
  internal error #2656, rc 3); `__is_const_known` (C++26 only). No wrong verification found.
- New finding outside the job: under libstdc++ `<experimental/simd>` is an internal error of the front end (also
  `__FLT_EVAL_METHOD__` undefined there). Fail closed; both compilers accept the header. EDG bug not examined or reduced.
- Counsel: not called. No repository file edited. Job 3 not written (il-analyst-state.md). Container cxxlib-s2 left running.
