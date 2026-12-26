# edg-backend-4, report 2: audit F3 (F3-1, F3-2, S1)

Binary `build/cerastes` sha 11c04f34 (cerastes-fe 088d4ab3). 5eef1beb is superseded. [R]. No counsel call. Nothing committed.

## Changed
- `pp_scan.cpp`: `raw_condition_end` follows every `/*` before the end (the audit's form). `raw_string_opens` and
  `PpRawLines::raw_strings`. `pp_may_hold_constant` also says yes for a raw string's prefix before a `"` (without it a file with
  one and nothing else would not be read, and the record says it is refused); it already said yes for a null character.
- `annotation_checks.cpp`, system-file loop: a null character anywhere refuses the file first ("the system header F, which holds
  a null character (first on line N; ...)"); in C++, a raw string's prefix on a condition refuses it where nothing else was
  reported ("the condition on line N of the system header F, which holds a raw string's prefix before a quote: ...").
- `selftest.cpp`: 6 rows (`*/*`, `/*/`, `'/*'`, raw string, not a raw prefix, file is read). `encoding.md`: the (c), (d) bullet.

## One consequence
N1 and N2 (and any NUL shape) are now refused by the null rule, not by the raw reading. So `pp_system_raw_null_condition.c` and
`_define.c` no longer exercise the raw reading; the unit rows still do.

## Proof
- Build no warning; format.sh --check 167 conform; --selftest 1210 passed.
- Audit F3's k1, k2, k6 (`f3/probes.log`), every mode they name: k1, k3, k4, k5, s1-s4, s7-s10, k2a-k2d and n6 (S1) refused; no
  HOLE line. s6 accepted, where all three read alike. N1, N2, H1, H2, B2: refused, c23 and c++20. No probe header left.
- Differentials: refusals 6,380 common, 8 differ, 42 new; Viper and maps 33,624 identical, 0 differ, 0 missing, 24 new.
  **Existing tests that differ: none.**
- `run_tests.py -v -j 1` (41 files: tests/scalar of git status with the two new ones, pp_value_wraps*, libcxx_nested_ok.cpp):
  **114 passed, 0 failed, 0 skipped**. `tests/edg-smoke/libcxx_headers_cerastes_fe.cpp` (29 headers): passed.
- Headers (8,393 files; glibc, libc++ v1 and llvm-21's, libstdc++ 15 and 16, clang 21, GCC 15 and 16, include/, vlibc): 0 hold a
  null character; 0 of 20,023 condition lines hold a raw string's prefix; 0 lines read differently under the new end (names and
  constants identical to the old form's). Programs including all C and libc++ headers: accepted before (3dfdf21c) and after.

## Not run
check.sh, run_selftests.py, test_run_tests.py, lint_viper, macOS, timing (not asked this round). A preinclude is untested.
