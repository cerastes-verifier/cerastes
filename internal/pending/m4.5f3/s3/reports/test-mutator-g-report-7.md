# test-mutator-g report 7 (M4.5f3 s3, Part G): everything on g5, clean

**Outcome: clean.** On g5 (cerastes 92bae1daa11a, cerastes-fe 1c1e1452bc34, both checked against build/):
- `run_tests.py -j 5` over 119 files (files4.txt plus the three Audit G4 pins; list build/m4.5f3/s3/test-mutator-g/files5.txt): **621 passed, 0 failed, 0 skipped**, native-ok runs clang 197, GCC 197, 3m47s [R: run6.out, run6.time]. No verify test failed, no must-fail test verified, no expect line changed.
- The three Audit G4 pins passed with their pre-registered forms and lines: `pp_invalid_paste_pragma.c` (`concat_yields_invalid_token` @ L17, L20), `pp_invalid_paste_counter.c` (`concat_yields_invalid_token` @ L15), `pp_has_attr_pragma.cpp` (`preprocessor_state_change` @ L17, with `-D'X201907L(m)=_Pragma(#m)'`) [R].
- The full `python3 scripts/test_run_tests.py`, to the end: **Ran 1332 tests in 668 s, OK (skipped=1)**, 11m08s wall [R: selftest5.out, selftest5.time]. The one skip is the suite's own (the output does not print its reason; I did not look it up).
- `--check-headers`: 8982 of 8982 ok (last run before this one; no test file changed since).
No process of mine is running; nothing committed. Task 3 (the mutation lane) waits for your word.

Note: three of my `until` waiters were left behind during the self-test; all have ended (checked with ps).

---
# Addendum (after Audit G5): pins for its probes, pre-registered, NOT RUN (g6 does not exist)
The g5 results above are final (my g5 run and the full self-test had both FINISHED before this message arrived; nothing was running). Files in tests/annotations/ (generator test-mutator-g/gen8.py); `--check-headers` 8986 of 8986 ok; all compile clean natively (gcc-16, clang-21, g++-16, clang++-21):
- `negative/pp_vaopt_raw_pragma.cpp` (s02; c++20; native-ok; twin pp_raw_string_harmless.cpp): `X ## __VA_OPT__(R"x(")` with `_Pragma` inside the raw strings of `#define F` and `#define G`. Expect `rejected cerastes-preprocessor_state_change @ L9` (the `#define F` line, "the first own-file line the fix names"). UNSURE [I]: if the fix reads raw-string content as identifiers, the `#define G` line (L10) is reported too: one more expect line (a hand correction under question 160).
- `pp_raw_string_harmless.cpp` (c++20; native-ok; must-verify): raw string literals with harmless content in two unused macros (`R"x(a b "quoted" ) text)x"`, `R"(plain)"`) beside a ghost local and a `check`. **A raw string object in code is not possible:** I probed `const char* name = R"x(a b)x";` and the verifier refuses it (`unsupported_expression`, M4.6, same for any string literal), so the control keeps raw strings in macros, as the earlier comment/string twins do. 
- `pp_gnu_comma_paste.c` (r01; both modes; native-ok; must-verify, no such test existed [R: grep of tests and doc]): `#define ADD(a, ...) add2(a, ## __VA_ARGS__)`, `ADD(1, 2)` with `ensures r == 3`. Its twin `negative/pp_gnu_comma_paste_precondition.c`: `ADD(1, 200)` breaks `add2`'s `requires b <= 100`: `error precondition @ L21`.
Not pinned (you named only s02): e06 (walk mode, file scope) and e08 (`--diag_warning=1665`): the harness has no walk-mode must-fail test with that option and `// cerastes-fe-options:` only goes with `frontend-refused`. Say if you want them as `frontend-refused` tests. For g6: files5.txt plus these four, then the full `python3 scripts/test_run_tests.py`.
