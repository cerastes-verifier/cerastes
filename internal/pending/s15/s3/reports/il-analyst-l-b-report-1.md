# il-analyst-l-b, report 1: point 6, the freeze of arrays of rows and of structures (S15 session 3, 2026-12-27)

## Outcome
Point 6 is built [R]. The base is unchanged [R]: self-test files 11382/11382 identical; regeneration 35768 files identical, plus the 25 `tests/vlibc/negative` fixtures (374 files compared from `W`), 0 differ.
`cerastes-vir-selftest`: **5815 lowering, 1826 rejection cases, 0 problems** (was 5787 / 1826): `check.sh`'s floors and `test_run_tests.py` need the new count (not my files).

## Built (`src/vir/lower.cpp`; no function of M4.5e3's list)
`agg_freeze_method` (`fz_sarr_<E>`, E the allocation's tag), `freeze_method_name`, `freezable_element` (positive: a cell, a row, a structure without a matrix member; a cube and an element with a matrix member keep the internal error),
`freeze_rows` (marked rows per leaf, `count == allocated` for arrays and members), exits (`array_scope_exit`, `scope_exit`'s structure branch: rows and `exhale`s at `write / 2`, then `exit_leaf_share_row` per family of the EXIT's own list, then liveness), `ap_perm` at the share. `fz_arr_T` text unchanged.
Method and exit row text: `il-analyst-l-b-state.md`. It differs from the hand text R1q: a member's share row names `block_of(t__n)` as its marked rows do, not `member(v, 1)`; `(write / 2)` is parenthesised.
The capped `reads` amount is unchanged: it caps cell places only, as with `fz_arr_T`; no array place is capped [I: a `reads(*c)` moved onto a frozen element fails closed].

## Self-test (`selftest_cases107.inc`)
`fz7_*` (25): four element shapes (cell, nested, array member, row) x (top array, member) x (verifies, store fails); kept share (2), vacuity (2), parameter copy (2), two exits (2), loop store (1); il-analyst-v's `rosaf_*` accepted (3).
Silicon: 28/28 pass with their expect lines (`fz7run.log`), 5.9 to 12 s each (`fz7_times.log`; `fz7_member_row*` re-timed after my case's address was fixed: 6 to 7 s).

## Drafts `const_arr_local_*` (`sil.log`, `sil2.log`)
Pass: before, jumps, rows, scalars, struct; ptr in c++20; all twins but one. FAIL:
- `_loop` (both modes): see 1. With `&& t[0].y == 2 && t[1].y == 4 && t[1].x == 3` in its invariant it verifies (`p/loop_inv.c`).
- `_ptr` c23: the encoder refuses `q[0] == &x` (folded comparison); `_ptr_wrong` c23: fails at its rows but has a front-end warning #550 (test-mutator's forms).

## For the orchestrator
1. **A frozen array's values are lost across a loop that writes a cell of the same type through a pointer** (fail closed). Same for a `const int a[2]` on the base binary (`p/k1.c`: same 4 errors), so it is session 1's behaviour; the record says nothing of values. Keeping them would be sound (a frozen cell has no writer), but it changes the Viper of base programs unless limited to the new shapes. **Not built.** My recommendation: pin it (M8 / M4.8 list) and give the draft the invariant.
2. **Cost:** `p/l1.c` (a frozen structure with two aggregate members, an array of structures, a matrix, one loop) does not end in 870 s; without the loop 29 s. Its mutable twin ends in 144 s (Silicon direct, with errors). With the share rows deleted by hand it still does not end in 600 s, so they are not the cause. Which part is, is not determined.

## Not run
`run_tests.py` over `tests/`, `check.sh`, the lint, `viper_mutate.py`. No counsel call. No process of mine is left.
