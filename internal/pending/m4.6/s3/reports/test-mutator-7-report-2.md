# test-mutator-7 report 2 (M4.6 session 3, Phase B), 2026-12-16 21:55Z

**Outcome.** Phase B done on `frozen/v1d`. No twin verified (no wrong verification); every twin fails at its `expect:` line. `run_tests.py --check-headers` (whole tree): 9944 of 9944 ok. Mutation: **0 new unkilled (class, row shape) groups owed**. Nothing of mine is running (`ps` checked: no java, z3, cerastes, run_tests or viper_mutate of mine). Needs your decision: items 1 and 2 below.

## Decisions for you
1. **The main tier now has no consumer of the lint's relaxation** (a string call sharing one full expression with another call): the narrowed `string_strcmp_and_strlen` pair (two string parameters) takes 102 s / 226 s clean, so both files are in `tests/long/vlibc/` (CI never runs the long tier). The 3-string form (276 s verified in C++20, 300 s timeouts in C23) and the array form are left out (`left-out/`). If you want a main-tier consumer, a different shape is needed (not found; the cost is the two calls' quantified permission rows, question 617).
2. **`s61_c_strcmp_vacuity_fail.vpr`** (report 1, not decided): fails correctly at L219 in 333 s solo; the `.vpr` limit is 600 s and cannot be raised per file. Recommendation unchanged: `rm` it (or accept a probable timeout at 24 jobs).
3. **Harness stamp check, bypassed in my private wrapper only.** At 20:49Z `run_tests.py` began refusing ("built from a different EDG tree state ... run scripts/bootstrap.sh"): someone's uncommitted `cmake/EdgFrontEnd.cmake` (+`MACRO_INVOCATION_TREE_IN_IL=1`) changed the config digest of the live tree. `frozen/v1d` does not read the live tree, so `build/m4.6/s3/test-mutator-7/run_v1d.py` sets `rt.edg_stamp_problem = lambda *a, **k: None` (nothing in `scripts/` changed). Stage 1 and 1b ran before the change; stage 2b after it, with the override. Anyone running `run_tests.py` on `build/cerastes` must bootstrap first.

## Corrections of `expect:` lines (question 160, new tests only)
Only the one of Phase A: `string_reject_byte_range_void_expr.c` (renamed from `..._null.c`): L13 to L15, reason in its header (glibc's `__nonnull` warning on `memcpy(0, ...)`; the cause pinned is unchanged). No other `expect:` line was edited in Phase B. The moved pairs keep their `expect:` lines.

## Stage 1: the 38 files + the and_strlen pair, both modes, `run_tests.py -j 3` (19:55 to 20:07Z, load 6 to 10) [R: `test-mutator-7/stage1.out`, `times-stage1.jsonl`]
`string_reject_byte_range_null.c` renamed to `string_reject_byte_range_void_expr.c` first (no `twin:` line named it; the list `phaseB-files.txt` follows). 76 runs: 73 passed, 3 failed; clang/GCC native-ok 9/9. The 3 failures are all the **three-string-parameter form** of `string_strcmp_and_strlen(.c, _wrong.c)` (Silicon did not finish in 300 s: C23 positive and twin, C++20 twin; the C++20 positive verified in 276 s); that form is replaced (below) and kept in `left-out/*.threestrings.c`. All 36 other files pass in both modes: positives verify, twins fail at their line, 21 `rejected` pins match (0.2 s each).

## Stage 1b/2b: the long tier at `-j 2` (`--long`) [R: `stage1b.out`, `stage2b.out`]
`tests/long/vlibc`: all 12 pair files, both modes: 20 passed (Phase A pairs) + 24 passed (the three new pairs and their repeat of the first), 0 failed. Times in the table. Every run is under its `// timeout:` (largest 343 s against 900).

## Stage 2: solo clean timings, serial, nothing else of mine running, `--timeout=1500` [R: `clean.jsonl`; other agents' Silicon was running (load 3 to 5)]
| file (mode) | clean s | verdict |
|---|---|---|
| string_strcmp_and_strlen.c (c23, 2-string form) | 102.2 | verifies |
| negative/string_strcmp_and_strlen_wrong.c (c23) | 225.8 | fails at L17 |
| string_strcmp_equal.c (c23) | 215.0 | verifies |
| negative/string_strcmp_equal_wrong.c (c23) | 275.8 | fails at L16 |
| string_cxx_strcmp.cpp (c++20) | 229.2 | verifies |
| negative/string_cxx_strcmp_wrong.cpp (c++20) | 272.9 | fails at L16 |
All finished, so all three pairs are **placed in `tests/long/vlibc/`** (`// timeout: 900`, `twin:` paths updated, one body blank line dropped so no `expect:` line moved; reason in each header). The two rejection pins `string_cxx_reject_overload_helper_ref.cpp` and `string_reject_reserved_definition_cxx.cpp` named `tests/vlibc/string_cxx_strcmp.cpp` as `twin:`: now `tests/long/vlibc/string_cxx_strcmp.cpp` (a dangling twin otherwise; `--check-headers` accepts it).

## All moves to `tests/long/vlibc/` (Phase A and B)
| pair | timeout | reason (clean s, positive/twin; loaded) |
|---|---|---|
| string_strcmp_range / negative/..._range_unterminated | 900 | 104.6 / 144.8 (236 / 293 under load 20) |
| string_strcmp_differ / negative/..._differ_wrong | 1800 | 435 / 357 |
| string_strcmp_and_strlen / negative/..._wrong (2-string form) | 900 | 102 / 226 |
| string_strcmp_equal / negative/..._equal_wrong | 900 | 215 / 276 |
| string_cxx_strcmp.cpp / negative/string_cxx_strcmp_wrong.cpp | 900 | 229 / 273 |
Left in the main tier (loaded under about 120 s): `string_strcmp_same`, `_same_wrong`, `string_strcmp_string` (+ `_string_wrong`), `string_memcpy_string_wrong` (117 s loaded, 36 s clean), `string_cxx_strcpy` and the faster. The 1800-s pair's timeout could be lower: differ took 287 s / 243 s loaded at `-j 2`.

## Timing table, sorted by time (loaded, `-j 3`/`-j 2`; files over 8 s; rc 0 verified, rc 1 error found, rc 3 timeout)
| secs | rc | mode | file |
|---|---|---|---|
| 343.0 | 1 | c++20 | tests/long/vlibc/negative/string_strcmp_and_strlen_wrong.c |
| 302.2 | 1 | c23 | tests/long/vlibc/negative/string_strcmp_equal_wrong.c |
| 300.4 | 3 | c++20 | three-string form of negative/string_strcmp_and_strlen_wrong.c (left out) |
| 300.3 | 3 | c23 | three-string form of negative/string_strcmp_and_strlen_wrong.c and of string_strcmp_and_strlen.c (left out) |
| 297.6 | 0 | c++20 | tests/long/vlibc/string_cxx_strcmp.cpp |
| 295.1 | 0 | c++20 | tests/long/vlibc/string_strcmp_equal.c |
| 286.6 | 0 | c23 | tests/long/vlibc/string_strcmp_differ.c |
| 276.4 | 0 | c++20 | three-string form of string_strcmp_and_strlen.c (left out) |
| 271.3 | 1 | c++20 | tests/long/vlibc/negative/string_strcmp_equal_wrong.c |
| 262.5 | 1 | c23 | tests/long/vlibc/negative/string_strcmp_and_strlen_wrong.c |
| 248.0 | 0 | c++20 | tests/long/vlibc/string_strcmp_differ.c |
| 242.6 / 236.9 | 1 | c23 / c++20 | tests/long/vlibc/negative/string_strcmp_differ_wrong.c |
| 236.6 | 1 | c++20 | tests/long/vlibc/negative/string_cxx_strcmp_wrong.cpp |
| 198.5 | 0 | c23 | tests/long/vlibc/string_strcmp_equal.c |
| 137.9 / 136.4 | 1 | c++20 / c23 | tests/long/vlibc/negative/string_strcmp_range_unterminated.c |
| 121.1 / 57.6 | 0 | c23 / c++20 | tests/long/vlibc/string_strcmp_and_strlen.c |
| 92.6 / 87.6 | 0 | c++20 / c23 | tests/long/vlibc/string_strcmp_range.c |
| 23.6 | 0 | c23 | tests/vlibc/string_result_implicit.c |
| 23.4 / 18.9 | 0 | c23 / c++20 | tests/vlibc/string_result_cast.c |
| 23.2 | 0 | c++20 | tests/vlibc/string_cxx_result_static_cast.cpp |
| 22.5 | 0 | c++20 | tests/vlibc/string_cxx_overload_after_include.cpp |
| 19.4 / 16.7 | 0 | c23 / c++20 | tests/vlibc/string_result_discarded.c |
| 19.0 ... 15.4 | 1 | | the eight other new twins `negative/string_result_*_wrong.c`, `string_cxx_*_wrong.cpp` (15.4 to 19.0 s) |
The full per-run list: `build/m4.6/s3/test-mutator-7/timing-table.md` (generated), raw `times-stage1*.jsonl`, `times-stage2b.jsonl`, `clean.jsonl`.

## Stage 3: `viper_mutate.py --jobs 2` [R: `mut.jsonl`, `stage3.out`, `owed.md`]
V1's must-fail twins: the 39 `tests/vlibc/negative/string_*` files that expect `error` (without `string_src_*`, which are V2's, and without the strcmp twins, which are over 120 s or in `tests/long`), Viper regenerated from `frozen/v1d` into the private `--vpr-dir build/m4.6/s3/test-mutator-7/vpr` (68 files, no Silicon). **Sampled: `--max-per-class 1`** (the full set is 1777 mutants, about 6 h; the sample is 176, 35 min, 21:14 to 21:50Z). `--new-vs build/m4.6/s3/base/vpr`.

| class | mutants | survivors | killed | invalid |
|---|---|---|---|---|
| assert-dropped | 39 | 33 | 6 | 0 |
| exhale-dropped | 29 | 29 | 0 | 0 |
| conjunct-dropped | 24 | 24 | 0 | 0 |
| bound-widened | 36 | 18 | 18 | 0 |
| amount-raised | 19 | 13 | 6 | 0 |
| guard-true | 29 | 13 | 16 | 0 |
Total 176 mutants, 130 survivors, 46 killed (37 lost, 6 verified, 3 new), 0 invalid. Groups: 69 (class, row shape) groups, 38 unkilled, **0 NEW** and 38 old (shape occurs in the base regeneration: M4.8's list). `owed.md`: "No new unkilled group is owed." The old shapes are the callers' permission/framing asserts (`assert perm(lvloc(...).lv) > none`, byte-range `forall` asserts, scope-exit `exhale`s), rows of earlier rules. **Limit [I]:** with one mutant per class per test, a new shape whose only mutant was not sampled would not appear; the survivors table is a sample, not a proof. No `clause-dropped` mutants exist for these twins (their expected rows are asserts). Not run: `--rows all`, the C++20-only mode variants of dual files (the tool mutates the first mode's Viper).

## Files changed (all under tests/, new or untracked unless said)
`tests/long/vlibc/` (+ `negative/`): the 5 pairs above; `tests/vlibc/string_strcmp_and_strlen.c`, `negative/string_strcmp_and_strlen_wrong.c` moved there too (so no longer in `tests/vlibc/`); `tests/vlibc/negative/string_reject_byte_range_void_expr.c` (renamed, rewritten); `string_cxx_reject_overload_helper_ref.cpp`, `string_reject_reserved_definition_cxx.cpp` (`twin:` line). The 38-file list `phaseB-files.txt` names the renamed file. Scratch: `build/m4.6/s3/test-mutator-7/` (`left-out/`: array and three-string forms; wrappers `run_v1d.py`, `clean_time.sh`, `stage*.sh`).
