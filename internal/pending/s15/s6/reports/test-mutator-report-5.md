# test-mutator, report 5: the mutation lane of Part E

## Outcome
- No unkilled group is a gap through which a wrong program verifies. I added no lane test.
- One row is held by nothing (no test, no lint rule): the caller's separation row for two range atoms over a C heap block of an all-`const` structure. It is not unsound. Your call below.
- The two `*_gap.c` tests have twins; all four files pass on e2 in both modes.

## Counts (`survivors.py`, after DONE, 49 files)
1,748 mutants: 383 killed, 1,361 survivors, 4 invalid. 228 groups, 155 unkilled.

| class | killed | survivor | unkilled groups | (a) redundant | (b) lint | (d) older |
|---|---|---|---|---|---|---|
| amount-raised | 12 | 38 | 6 | 4 | 0 | 2 |
| assert-dropped | 47 | 332 | 75 | 47 | 0 | 28 |
| bound-widened | 163 | 435 | 28 | 25 | 0 | 3 |
| clause-dropped | 1 | 3 | 3 | 0 | 0 | 3 |
| conjunct-dropped | 0 | 92 | 7 | 6 | 0 | 1 |
| exhale-dropped | 0 | 304 | 12 | 0 | 11 | 1 |
| freeze-doubled | 38 | 3 | 1 | 1 | 0 | 0 |
| freeze-dropped (2 invalid) | 25 | 14 | 1 | 0 | 1 | 0 |
| freeze-exit-write (2 invalid) | 17 | 26 | 2 | 0 | 2 | 0 |
| freeze-moved | 41 | 0 | 0 | 0 | 0 | 0 |
| guard-true | 39 | 114 | 20 | 19 | 0 | 1 |
| total | 383 | 1,361 | 155 | 102 | 14 | 39 |

(c) 0, (e) 0. The sorting is by row kind (`m5/classify.py`), checked by the hand mutants below, not row by row.

## What holds what
- **(a)** Marked rows of a call or a `return`, value and flag rows, shape lines, range separation rows and `perm >=` rows: the callee's `requires`, the method's `ensures` or the exit's `exhale` states the same. Measured with every marked or `assert` row of the failing site dropped at once: still refused at the same C lines in `const_local_lend`, `range_meet`, `two_wrong` (3 calls), `forall_wrong` (call precondition) and `local_keep`, `member_keep` (exit `exhale`). bound-widened, guard-true and amount-raised there change a duplicated row. A doubled freeze leaves less held (fail closed).
- **(b) exhale-dropped** (survives in any must-fail test): held by the lint's scope-exit and freeze rules. Each `exhale` of the 45 first files dropped alone and linted: 296 of 300 refused; the 4 that pass are exits of plain scalar locals in `ptr_member_store` (older: lifetime and leak tests).
- **conjunct-dropped** (survives in any must-fail test): 6 groups are (a), the clause in the callee's contract states the conjunct; 1, a pointer well-formedness row, is (d).
- **(d)** Bounds, non-null, liveness, uninitialized reads, `forall` rows over a global, the user's loop invariants: the same rows as for an array of structures without a `const` member. **No mutation lane judged them** that I know of (record 0064's arrays predate the script, `5d5cf9f283`); older tests hold them (e.g. `array_struct_access_unwritten.c`).

## Part E's own rows (the lane mutates only rows on an expected line; these were mutated by hand, `m5/hand.py`)
All refused by `lint_viper.py`: `program_start` raised to `write` (both paths); the exit's all-cells row dropped or `== write`; exit marked amounts raised; `fz_carr` call dropped or with count 1; a callee's `ensures` raised to `write`, its `requires`/`ensures` lowered to `write / 4`; a global's and a member array's atoms raised; loop invariant amounts `write` or `wildcard`.
Silicon: `program_start` raised alone verifies the wrong program in `program_start_global_member` (the test holds it). In the static-member test a `program_start`-only mutant is still refused (`f`'s own `requires` states the half); with every half raised it verifies, so the test holds a lowering that states `write`.
Value rows of a loop: dropping one only removes knowledge (a must-verify test's job); a wrong kept value fails preservation.

## The four timeouts (`loop_forgets_wrong`, 300 s)
- freeze-dropped L1224, L1252 (`fz_carr_struct_0_item` calls): the same class and shape is killed 25 times (`by_value_wrong`, `const_local_lend`, `decl_local_wrong`, ...), twice in this test.
- freeze-exit-write L1338, L1350 (exit all-cells rows `== (write / 2)`): killed 17 times (`by_value_wrong`, `forall_old_wrong`, `loop_member_store`, ...), twice in this test.
- All four exact mutants are also refused by the lint.

## The row nothing holds (your decision)
`m5/heapsep.c` (C): `p = malloc(sizeof(struct key))` with `struct key {const int a; const int b;}`, then `ranges(p, p)` with `owns_range(p, 1) && owns_range(q, 1)`. e2 refuses it (`permission`, "may be one object"). With the two separation rows dropped it **verifies** and the lint says clean: the two halves add up to the `write` a heap block holds (1507). With any non-`const` leaf, or a local or global array, the call's precondition refuses anyway.
Not a wrong program: nothing gives the callee a distinctness fact, and a store through a cast to a heap `const` member at `write` is allowed. Record 0078 item 10 ("Two atoms of one contract") does not clearly say this refusal is meant, so I did not pin it. If it is meant: one c-only must-fail test from `heapsep.c` plus a twin with two blocks.

## The two `*_gap.c` tests
- New twins `tests/memory/const_mem_caller_share.c` and `const_mem_return_row.c`: the same programs, `keep` gives its share back (`CERASTES_ENSURES(cerastes_reads(*p))`). No existing positive test had that shape.
- Each `_gap.c` got a `// twin:` line on line 3, so its `expect:` moved down one: `caller_share_gap` L24 to **L25**, `return_row_gap` L20 to **L21**.
- `rt.py env-e2.sh`, both modes: 20 passed, 0 failed (both `_gap` refused `permission` at those lines; both twins verified and native-ok with clang and GCC). `--check-headers`: 16591 ok, 0 orphans. Viper of the four: 8 files lint clean.

## Notes
- The verdicts of the four tests run in both places are identical (yours; not re-checked).
- Before your message I had started a side run of `range_meet` and `forall_wrong`, and briefly of `two_wrong` (another runner had it, so I stopped that at once). I stopped the side run with `stopours.sh` and removed its `.side` files; it wrote no `.jsonl` into `mut-e/out/`.
- Changed in W: the four test files only (uncommitted). Scratch: `S/test-mutator/m5/`. `counsel`: not called.

Files (W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15`): `W/tests/memory/const_mem_caller_share.c`, `W/tests/memory/const_mem_return_row.c`, `W/tests/memory/negative/const_mem_caller_share_gap.c`, `W/tests/memory/negative/const_mem_return_row_gap.c`, `W/build/s15/s6/test-mutator/m5/{heapsep.c,classify.py,hand.py}`, `W/build/s15/s6/test-mutator/mut-e/unkilled.txt`.
