# test-mutator-v2, report 2 (phase 2, on frozen/v2d; 2026-12-17)

**Outcome.** No STOP. `string_src.c` verified in 42.97 s clean and alone (stays in `tests/vlibc/`). Both soundness-gate macro tests are refused as their `expect:` lines say. All 56 V2 test files pass after four question-160 corrections (listed). `scripts/test_run_tests.py` full: OK (1431 tests, skipped 1, 762 s). `--check-headers`: 9965 of 9965 ok. `viper_mutate.py` on the 17 V2 must-fail tests that fail in Silicon: 616 mutants, 612 valid, **10 NEW unkilled (class, row shape) groups** owed a twin or a stated reason (table below). No process of mine is running. [R: logs under `build/m4.6/s4/test-mutator-v2/`]

## 1. string_src.c, timed (the advisor's rule)
`build/cerastes` was `cmp`-equal to `frozen/v2d/cerastes`. Clean and alone (`java` count 0 before and after): `build/cerastes verify tests/vlibc/string_src.c --std=c23` = "verified (8 functions ...)", **wall 42.97 s**, max RSS 4.4 GB; `uptime` before 08:29:14 load 2.58, after 08:29:57 load 3.16 [R: `build/m4.6/s4/test-mutator-v2-string_src-time.txt`, `string_src.out`]. 42.97 x 6.7 = 288 s < 300 s: it stays in `tests/vlibc/` (no move to `tests/long/`); under 120 s: no STOP. The margin to 300 s is 4%: a slower machine or a heavier V2 check would push it over.

## 2. run_tests.py over V2 (`-j 4`, 56 files: `string_src_*`, `string_macro_while_src.c`, `user_tree`, `string_src.c` with its two native-ok runs) [R: run1.log]
First run (about 5 minutes wall): 56 passed, 4 failed. **Soundness gate:** `string_src_macro_glue_inject_wrong_memcmp_helpers_true.c` and `string_src_macro_glue_inject_right_strlen.c` PASS (refused at L10 and L13 / L10); so do `string_src_macro_return_twin.c`, `string_macro_while_src.c`, `..._user_expands_definition.c`. Every seeded-fault twin that reaches Silicon (the 7 original, 5 `forms_*`, `must_init_*`) ended in its designed error; `string_src_memcmp_measure_increases.c` (termination) and the `strcmp` fault finished, no timeout.

The 4 failures, corrected under question 160 (each file's header says why; the line counts of the files are unchanged so every other expect holds), then re-run: **4 of 4 pass**.
| file | was | now | reason |
|---|---|---|---|
| string_src_memset_local_array_bound.c | rejected byte_range @ L15 | rejected unsupported_expression @ L15 | refused before the byte-parameter search (`enk_sizeof` of the bound), as the coordinator decided and the builder's v2c output showed; the #177-D warning line stays |
| string_src_memset_typeof_local.c | rejected byte_range @ L15 | rejected unsupported_type @ L15 | refused before the byte-parameter search (a `void *` local); the declaration call site is pinned by `string_src_memset_typeof_cast_local.c` (passes: byte_range @ L15 + warning) |
| string_src_forms_const_conversion.c (mine, session 4) | invariant-preserved @ L20 + postcondition @ L29 | invariant-preserved @ L20 + **uninitialized @ L20** | one cause (nothing is copied), shown by Silicon as two errors at the invariant: the invariant reads `dest[k]` in `__vlibc_byte_same` before any store gave it a value; no postcondition error |
| string_src_strcpy_terminator_first.c (session 3's, never run) | one postcondition @ L25 | two postcondition @ L25 | the marker's promise ("returns without initializing every element of `__dest[0..strlen+1)`") and the contract's own postcondition, as the audit saw for a missing store; same fault, line and category. **Decision for you:** this is a session-3 file, never committed, never run: I applied 160 to it; revert (`// expect:` line 2) if you read it as an existing test |
My other pre-registered guesses held on first run: `forms_loop_conversion` (two postcondition @ L26), `forms_call_argument` (one postcondition @ L15), `must_init_return_before_last_store` (two postcondition @ L28), `sizeof_function_type`, `sizeof_array_bound`, `typeof_cast_local`.
Per-file times: not measured (the batch of 56 took about 5 minutes at `-j 4`); the one clean timing is `string_src.c`'s.

## 3. Harness
`python3 scripts/test_run_tests.py`: "Ran 1431 tests in 762.174s OK (skipped=1)" (alone, no other run of mine; the load was 3 to 6 from other agents) [R: selftest.log]. `run_tests.py --check-headers`: 9965 of 9965 headers ok, 0 orphan golden files, 1 skipped. No harness or script edited.

## 4. viper_mutate.py (`--jobs 3`, `--vpr-dir build/m4.6/s4/test-mutator-v2/vpr` from `regen_vpr.py --only` the 17 `expect: error` files; 13:50Z to 15:46Z) [R: mutate.jsonl, mutate.log]
17 base runs: all `same` (the unmutated Viper's errors equal the expected). 616 mutants: 612 valid, **4 invalid, all "timed out after 300s", reported as such**: `string_src_forms_call_defined.c` Viper lines 266 (two bound mutants) and 270 (guard-true), and `string_src_strcmp_no_terminator_test.c` line 271 (the `invariant` row dropped). `string_src_memcmp_measure_increases.c` has 0 mutants (its error is a termination row at no mutable check row). One mutant verified (`must_init_read_before_store.c`, line 208, `assert` dropped: killed).
| class | mutants | survivors | killed | invalid |
|---|---|---|---|---|
| assert-dropped | 123 | 114 | 9 | 0 |
| clause-dropped | 30 | 9 | 20 | 1 |
| conjunct-dropped | 32 | 32 | 0 | 0 |
| bound-widened | 315 | 145 | 168 | 2 |
| amount-raised | 10 | 0 | 10 | 0 |
| guard-true | 106 | 66 | 39 | 1 |
Raw survivors are high because the twins are about one fault each. The newness rule (record 0067 item 10) applied with `--new-vs build/m4.6/s4/base/vpr` (the orchestrator's regeneration from before the part; no Silicon): 116 (class, row shape) groups, 61 unkilled, **51 old (M4.8's list) and 10 NEW** (`owed.md`, `owed.log`). Survivor means Silicon reported exactly the base's errors with the row dropped or weakened.

The 10 new unkilled groups (all rows of the V2 twins' own Viper, so owed a twin or a stated reason):
| class / row | survived | tests | where |
|---|---|---|---|
| bound-widened assert (memcpy's `forall` postcondition row over `dest`/`src` with 18446744073709551615 bounds) | 6 | 3 | `forms_call_argument.c` V224 (C L15), `forms_call_defined.c`, one more |
| bound-widened assert (same, `call_defined`) | 4 | 2 | `forms_call_defined.c` V270 (C L15) |
| bound-widened invariant (memset's `forall` invariant over `s`) | 3 | 1 | `memset_store_first_zero.c` V231 (C L35) |
| guard-true assert (the same memcpy postcondition row) | 3 | 3 | `forms_call_argument.c` V224 |
| assert-dropped assert (`forall k` over `dest` with `sl___src__1 + 1`) | 2 | 2 | `forms_call_defined.c` V267 (C L15) |
| bound-widened assert (memset postcondition over `s`) | 2 | 1 | `forms_loop_conversion.c` V234 (C L26) |
| clause-dropped invariant (memset invariant over `s`) | 1 | 1 | `memset_store_first_zero.c` V231 |
| guard-true assert | 1 | 1 | `forms_loop_conversion.c` V234 |
| guard-true assert | 1 | 1 | `strcpy_terminator_first.c` V279 (C L25) |
| guard-true invariant | 1 | 1 | `memset_store_first_zero.c` V231 |
[I] These are rows of the postconditions and the `forall` invariants of the six bodies' contracts, whose bound or guard a single seeded fault does not reach; the old-shape survivors (51 groups) are the same rows of the twins whose shape occurs in the base. Per 0067 each new group needs a twin that kills it or a stated reason. **Proposal for the orchestrator** (not written; they need Silicon runs to confirm): (a) the memset invariant groups (3 rows, one test): a twin whose fault is the invariant's upper bound (`i <= __n` widened to `i <= __n + 1`: the loop stores past the range: a `permission` error at the store) would kill the bound-widened and guard rows; (b) the memcpy postcondition rows (6 groups, 4 tests): the contract's `forall` bound over `dest[0..n)` is exercised only by faults that write the wrong byte, not by one that copies `n + 1` bytes or `n - 1`: `string_src_must_init_return_before_last_store.c` is the n - 1 case but kills different rows; a twin copying `n + 1` bytes (`permission` at the store) is the missing one. They are one decision: write the two twins in the next round, or record them as redundant with the old-shape rows' reason. I have not changed anything for them.

## 5. Changes and processes
New/changed this phase (tests only): the four corrected tests above; earlier phase files unchanged. Scratch and logs: `build/m4.6/s4/test-mutator-v2/` (run1.log, selftest.log, mutate.jsonl, mutate.log, owed.md, owed.log, vpr/). `/tmp/viper_mutate.*` directories seen are other runs' (not mine). Processes of mine: none (checked with `ps`).
