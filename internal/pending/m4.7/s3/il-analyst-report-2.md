# il-analyst report 2 (M4.7 session 3, question 736, step A: the rule holds in C++ as in C)

## Outcome
Done as decided: `c_compatible` is gone; `untagged` is `originally_unnamed` in both languages; two structures of one
unqualified tag (or both without one) and corresponding members count as one, in C++ too. The `extern "C"` program and a
two-namespace one are refused. 0 differences on the existing tests. The final step A files are in `c3b/` (src/vir/vir.h,
src/vir/vir.cpp, src/backend/encode.cpp, src/viper/selftest_cases75.inc, internal/encoding.md; with their paths).

## Checks [R]
- `cerastes-vir-selftest`: "4867 lowering cases ..., 1492 rejection cases checked, 0 problems" (the C++ passing case is
  removed: 9 refused and 7 passing struct cases).
- `il-analyst/externc/this.cpp` and `two_ns.cpp` (`static a::P s`, `b::P *get()`): `unsupported_declaration`, exit 2.
- `for-tests/`: the C passing programs give identical Viper and maps to HEAD; the `r_*` are refused; **`p_cxx.cpp` is now
  refused** (it was a passing twin: drop it as one, or use it as a must-reject).
- Comparison HEAD vs step A, tracked tests only (`il-analyst/cmp2.out`): "files 100 runs 199 ... differences 0" (the
  `static_local_ext_*` / `fnptr_*` files with a structure, c23 and c++20 runs, plus the 8 tracked tests that declare one
  struct name twice and hold `static`).
- `scripts/format.sh --check` passed. The test-mutator's new untracked `static_local_ext_*tagless*` files: not run by me.
