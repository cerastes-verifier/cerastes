# test-mutator-p report 2 (M4.6 session 6, Part P: harness run, long moves, check-headers, mutation lane)

Binary: frozen/c2 (`rt.py` of test-mutator-s6 with its env.sh). Load average on the machine was 8 to 39 (other agents).

## 1. Twin links
`run_tests.py --check-headers` over the whole tree: `10517 of 10517 headers ok, 0 orphan` (after all of this report's changes); over my 24 files: `24 of 24 ok`.
The earlier "no twin" report came from a run made before my 16 twins existed [I]: every port is named by `// twin:` lines in its twins (`tests/memory/negative/`), as `sum_full.c` is; no header line needed changing. [R]

## 2. Timed run (run/run1.out: 19 files, -j 4, 10 min wall)
`53 passed, 1 failed`; the failure: `memcmp_invariant_no_result.c [c23]`: "Silicon did not finish within 300 seconds" (c++20 passed). Ports and all other twins PASS in both modes, native-ok clang and GCC PASS for the three ports.

## 3. Moves (3): over-60-s memcmp tests
Single-file times (frozen/c2, one run each at 2 at a time, load 11 to 20; run/times.txt): memcmp.c 42 s (c23) / 31 s; memcmp_ensures_not_one 53 / 36 s; memcmp_equal_no_compare 32 / 30 s; memcmp_vacuity 22 / 18 s. All under 60 s: they stay.
`memcmp_invariant_no_result.c` (over 300 s in c23): `mv` to `tests/long/memory/negative/`, the `// timeout: 900` line taking the place of the `Pre-registered` line (its text joined to `Pins:`), so the `expect:` line (L43) is valid unchanged. `run_tests.py --long` on it: 2 passed, 215 s for both modes at -j 2.

## 4. Mutation lane (`viper_mutate.py --rows expected`, private --vpr-dir `test-mutator-p/vprm`, --jobs 4)
Kept Viper from `regen_vpr.py` on frozen/c2. 469 mutants counted for the 16 twins at `--rows expected` (5049 at `--rows all`: not run, far beyond the budget). Run in three parts, honest about coverage:
- lane.jsonl: full (no sampling) for memcmp_ensures_not_one (62 mutants), memcmp_equal_no_compare (61), memcmp_vacuity (1), memcpy1_body_wrong_value (37); `memcmp_invariant_no_result`'s base run timed out at the lane's 300 s, so **it is not in the lane** ("base differs"). The lane was then stopped (process group killed, its /tmp work dir removed) because of time.
- lane2.jsonl: the other 11 twins with `--max-per-class 4` (sampled, 122 mutants).
- lane3.jsonl: `memcmp_equal_wider_call` (added after, 77 results), full.
- **Not in any lane:** memcpy_test_null_zero_count, strlen_ensures_no_sign, memcmp_callers_swapped (added later) [not run].
Totals over all three (359 valid mutants, 16 tests): assert-dropped 77 (10 killed), exhale-dropped 20 (0), clause-dropped 14 (11), conjunct-dropped 20 (1), bound-widened 148 (50), amount-raised 13 (8), guard-true 67 (31); survivors 248, killed 111, invalid 0.
Per test (survivors/killed, lane+lane2): ensures_not_one 24/38, equal_no_compare 49/12, vacuity 0/1, memcpy1_body 26/11, memcpy_body 11/5, ensures_no_forall 9/1, test_short_dest 21/1, test_vacuity 4/1, test_wrong_value 9/1, strlen_bound_dropped 3/8, ensures_off_by_one 7/11, invariant_strict 4/3, main_no_terminator 21/0, main_vacuity 0/1, main_wrong_length 0/1.
Most survivors are the "merged return-line" kind (rows at the designed error's C line: dropping any other conjunct leaves the same errors). `viper_mutate --from-results ... --new-vs build/m4.6/s6/base/vpr --owed owed-final.md`: 136 (class, row shape) groups, 85 unkilled, **43 NEW** (the rest old: M4.8's list). The NEW groups, by cause:
1. **The helper's recursive-call rows** (`vf_equal(a, b, i + 1, n)`: the call's precondition, `reads` rows of `a`, `b`, the bound rows and the ensures of the helper), 36 groups in memcmp_equal_no_compare and memcmp_equal_wider_call. They are new by text only: the same rows with `int` indices, where vlibc's `__vlibc_bytes_equal` (shim, size_t) and `forall_not_memcmp_like` give the `size_t` forms, which sit in the old list unkilled too. A row is killed only by a twin whose designed error is that row: `memcmp_equal_wider_call` kills the failing `permission` row of `a` and the `overflow` row; the others are passing rows of the correct call (the recursion `i + 1`), at the same C line as the designed error, so no mutant of them can lose the error. A twin for each (the attempt `memcmp_equal_skips_one`, `i + 2`: overflow, two identical `postcondition` errors, `precondition` at the call) was written and **refused by the harness**: "an error is printed twice (decision 0011 item 9)"; I deleted it. Stated reason, not closed by a twin. [R]
2. **strlen_invariant_strict, invariant row `(0 <= i) ==> !(i < 0 || 2^64-1 < i)`** (3 groups: clause-dropped, bound-widened, guard-true): the cast `(size_t)i`'s conversion obligation under its own guard; it cannot fail for any `int` i, so no mutant of it is observable. Explained (the unguarded form is pinned by strlen_ensures_no_sign, `conversion`, an `ensures` row, a different keyword) [R: owed-final.md; I: "cannot fail"].
3. **memcmp_ensures_not_one, V208 bound-widened `(-2147483648) <= 0`**: a constant range fact inside a conjunction; widening a constant that holds cannot change a verdict. Explained.
Files: `test-mutator-p/{lane,lane2,lane3}.jsonl`, `owed-final.md`, `lane*.out`.
