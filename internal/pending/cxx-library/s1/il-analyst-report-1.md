# il-analyst, briefing 1: Step 0's comparison. Outcome first.

**OUTCOME: the approved table of section 1 is not complete on today's base. 13 tests outside it need a tie (10 fail their `expect:`
lines under libstdc++, 3 hold but are refused by another rule), one section 1 file also fails between sessions 2 and 3, and two
section 1 ties are no longer needed. For 2106's one question.** All 20 rows that are new against the plan are tests added since
9ee8ac2ba2. Nothing new under libc++: only the guard test (2120).
**Stop as briefed, but inside section 1:** `macro_channel_libcxx_code.cpp` and `macro_channel_libcxx_nested.cpp` (must-fail) verify
under libstdc++ 16 and 15; they define `_LIBCPP_*` macros that libstdc++ never reads, so the ties cover them. No NEW row verifies:
every unit of each failing file, run alone under libstdc++ 16, is refused (the front end's errors had hidden some units).

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1 ; A = S/il-analyst
**Table:** A/outcome.tsv (55 rows: 43 differing tests, 10 goldens, 2 section 1 rows gone; outcome under libc++, libstdc++ 16 and 15, section 1 row, cause, proposal).
## NEW rows (proposal for each: `// verify-options: --stdlib=libc++`, no `expect:` line changed)
All under tests/memory/negative/ unless said. Causes are values or names of one library:
1. FAIL: `null_computed_{value,static,global}_wrong`, `const_arr_ptr_null_library_{leaf,local,static}` (6). `(int*)(sizeof(std::string) - 24)`
   (<string>) is null under libc++, `(int*)8` under libstdc++: other tag, a front-end error 28, or masked units.
2. FAIL: `reject_system_index_{bound,walk}_wrong` (2). `std::regex_constants::error_collate` (<regex>) is 1 under libc++, 0 under libstdc++.
3. FAIL: `tests/scalar/negative/reject_constant_dropped_capacity_bound_wrong` (1). `std::string("").capacity()` is 22 / 15; only error 175 @ L34.
4. FAIL: `tests/scalar/negative/reject_mode_query_names_static_assert` (1), split off a section 1 file. `std::__libcpp_is_constant_evaluated`,
   `std::__is_valid_range` do not exist in libstdc++ (error 135 @ L15, L16).
5. HOLD, pin lost: `const_arr_ptr_null_callback` (cause 1: function-pointer initializer rule), `reject_system_index_{folded,member}_wrong`
   (cause 2: non-literal-index rule instead of the computed-constant rule). A tie is proposed; without it they still pass.
6. DIFFER, HOLD, nothing proposed (7, tests/scalar/): `constant_written_library_filesystem` and its twin (Viper/map only);
   `reject_const_struct_copy_computed_member`, `reject_constant_conditional_type`, `reject_constant_miss_path`,
   `reject_constant_template_argument`, `reject_library_class_sizeof_offset` (namespace in the message; template_argument L15 also a size).
No libstdc++ counterpart is needed by the plan's rule; one is possible for causes 1 (`- 32`) and 3 (`== 15`): not written, not tried.
## Section 1, row by row
- Row 1, `reject_library_class_sizeof_wrong`: five `expect:` lines unchanged, hold under libc++. Under libstdc++: error 175 at L17 and L36,
  the rest masked (each refused alone). **The plan removes the file only in session 3, but session 2 switches the default: it needs a
  tie for the time between, or its new tests move to session 2.** Not in the approved changes.
- Row 2: 7 of 9 occur (the six in tests/annotations/negative and `reject_mode_query_names`), each fails under libstdc++, passes with libc++.
  **Gone:** `reject_constant_dropped_bound_wrong`, `reject_constant_dropped_sizeof_wrong`: output under x-s16 and x-v1 as under the base. No tie
  needed. These two and the other split-offs (`..._compare_bound_wrong`, `reject_mode_query_identifiers`) pass under x-v1, s16, s15 (4/4 each).
- Row 3 (guard): as planned: only its C++ run fails (warning at L10), under libc++ and libstdc++.
- Row 4 (goldens): exactly the ten; 45 lines; output = golden with `std::` for `std::__1::`, nothing else; 15 gives the bytes of 16.
- "Differ but hold": all 14 occur and hold. The `<cstdlib>` tests: none differs (forwarder works).
- `expect:` lines of section 1 files changed since the plan: `reject_mode_query_names` (two units moved out; now 8 rejected @ L24, 29, 34, 39,
  44, 49, 56, 63 + 4 warnings); `reject_constant_dropped_bound_wrong` (now one line, `subscript_out_of_range @ L36`);
  `reject_constant_dropped_sizeof_wrong` (+1: `unsupported_declaration @ L12`). The others are unchanged.
## What ran (drivers S/bin; harness is a copy of the frozen tree, A/tree, via A/harness4.py)
- Sanity: base-v1 against W/build/cerastes, 50 tests: 0 differ (A/sanity).
- No prover (A/diff_run4.py, `silicon_timeout`), C++-mode verify tests with an include: 8820 (planning 7942). x-v1: 1 differs. x-s16: 43
  differ (planning 25): A/cmp. Also the 4210 with NO include, base-v1 vs x-s16: 0 differ (A/cmp-none).
- Front end: 487 golden, frontend-diag/-ok/-refused tests (all C++-mode ones): base-v1 and x-v1 1201 passed 0 failed; x-s16 1191 / 10
  (the goldens); x-s15 output identical to x-s16 for all 487. The frontend-ok/-warning tests with a library header pass under both.
- Prover, the 43 differing tests (memrun, 4 workers): base-v1 60 passed 0 failed; x-v1 59 / 1; x-s16 41 / 19; x-s15 41 / 19, same files.
- Left out: 8 macOS-only verify tests, C-only tests, .vpr (no library header differs by construction, **not run**); the forwarder's effect on
  C mode (part P's net: **not run**). `run_tests.py` discovery: 15562 files, all accounted for.
## Self-tests (part 6, by reading)
- Both named rows exist: scripts/test_run_tests.py 19848 and 20249. Their programs under the drivers (A/selftest): guard_skipped is
  verified under libc++, rc 2 under libstdc++ 16/15 (`error #282: the global scope has no "abs"`), guard_not_skipped verified everywhere;
  `<vector>` gives 2466 `_Pragma` output lines under libc++, 0 under libstdc++. Both as the plan says.
- Pinned `ci-linux.sh` lines exist: test_run_tests.py 5915-5970 and mutation rows 7983-8019 (script lines 85, 89, 155, 157).
- No other self-test reads a libc++ name, path or guard that the default decides: the rest are doc-lint text samples (3553-3663, 9869,
  9953), comments (20256, 23782), test_object_identity.py's probe of the BUILD compiler (114-121), `__1` as a VIR name in the lint
  and mutate suites. For part P: test_vlibc_contracts.py 628-640 refuses `array`, not `cstdlib`, so it holds. run_tests.py,
  run_contracts.py, check_parts.py name no library (one comment). The suites were **not run** under a libstdc++ driver.
Counsel: not called. Proposals only, no repository file edited. Nothing of mine is running.
