# lint-owner-b report 1 (S15 session 4): Part S needs no lint change; Audit L1's S1 and S2 are closed; `final-l/` is ready for the lint's own commit (06:50Z 2026-12-28)

Marks: [R] = read in code or in output produced this session; [I] = inferred. No Silicon run. Counsel calls: none.

## The four files (`lint-owner-b/final-l/`, equal to the worktree's) [R]
`lint_viper.py` 991be76b6a28, `lint_mutate.py` c6373a58cb83, `test_lint_viper.py` 91283dddaee2, `test_lint_mutate.py` b0e98926ab82; `final-l/testdata/` = `scripts/testdata/part_sp/` (still untracked: `git add` the whole directory; 4 files are new since lint-owner's report). No Part P rule is in them.
Whole suites on exactly these files (`lint-owner-b/suites/r1`, hashes unchanged over the run): `test_lint_viper` 3440 of 3440, `test_lint_mutate` 220 of 220, 0 failures, 0 errors. `run_tests.py --check-headers` 15564 ok. Not run: `check.sh`, `test_run_tests.py` (the harness is untouched).

## Which hunks are which
- **Part S: none.** Part P: none yet.
- **F1 to F3 (Audit AL2):** everything in the diff that is not named below (lint-owner's report 1).
- **S2:** `lint_viper.py`, `ro_kept_member`'s `core` pattern takes exactly `block_of(loc(member(loc(GB_x(), 0), k), 0))` besides the two it took (and its comment); `test_lint_viper.py` `test_the_block_of_a_member_of_a_const_structure` and two names in `KeepRowOwnerTests.NAMES`; fixtures `ro_keep_matrix`, `ro_keep_member_array` (the auditor's d7 and g6, the map's path made `t.c`). The auditor's d7, g3, g6, g8 are clean [R].
- **S1:** `lint_viper.py`, the last block of `ro_element_ghost_problems` (8 lines and a comment): in a check where a tied ghost has a keep row or a quantified tie, the tied ghosts' numbers follow the order in which their places first stand in the body. `lint_mutate.py`: class `ro-arr-ghost-exchange` (`ro_arr_exchange_mutants`, its call, `CLASSES`, docstring). Tests: `test_two_tied_ghosts_do_not_exchange_their_places`, `test_two_ghosts_exchanged_in_every_row_are_refused_by_their_order`, `RO_ARR_CLASSES` 19 to 20.
 - Taken because it meets the bar [R]: 0 order reports over `base/vpr` and `base/st` (24,709 files, 2,453 with an element ghost), the fixtures and the auditor's programs; all 7 exchanged texts (`audit-l1/e/x1 x2 h1 h2 r4 r5 s2x`) are refused; 19 class mutants over the 149 tagged files and the fixtures, all refused.
 - It is a heuristic (the auditor's word), for a note: it anchors the order, not each place; a place that does not stand in the body is skipped; N1 (an untied ghost is held to its cell by its range row alone) stays.

## Part S (step 1)
- **0 reports** [R] over the Part S drafts (58 files, frozen `s1`; `c6a` gives the same Viper byte for byte) and over the worktree's `str_result_*` and `forall_const_table*` tests (66 files, frozen `p1`). The only line each time is "no MANIFEST" (hand-made directory). Nothing to widen.
- **Hand mutants of the tied calls** (`bin/attack_s.py`, `attack-s.log`) [R]:
 - Refused, every one: the binding's permission row, the ghost's bound, terminator and nonzero rows, the within-own-string row (dropped or weakened), another cell or pointer, `g + 1`, another call's ghost or pointer as the actual, `sl_` or `0` as the ghost, a store between binding and call.
 - **Lint clean:** at the call, the range atom's own rows (range, permission, amount, liveness: dropped or weakened); the `str_fz` end taken from another object or moved by one (both rows); ghost and within-string row both taken from another own string parameter. None is a row the B rules demand. [I] None is unsound: the callee's `requires` are exhaled at the call, and a search that ends elsewhere still has to meet the terminator and nonzero rows over the same pointer (record 0075 item 18; not run in Silicon).
- **`lint_mutate.py`, all classes, over the drafts** (`mut-s.log`): survivors `ensures-false` 44, `row-dropped` 84, `row-doubled` 56, `tg-trusted-other` 4, all in the **bodyless** `find` (4 files). A bodyless `find` without the result atom has the same 11 / 21 / 14 per file (`cmp/`), so none is Part S's.
 - **One for the notes, older than this session** [R clean, I consequence]: in a bodyless string method the atom's `d_` permission rows, flag and range rows and the liveness row can each be dropped from `requires` or `ensures` and lint clean (the value-permission, terminator, nonzero and bound rows are held). A dropped `requires` share beside a kept `ensures` share would hand a caller permission it did not lend; it takes a fault of the lowering. M8 unless you want it now.

## Step 2 (Part P): not started in the files; measured, and I recommend a fresh instance
I am past 300k tokens (rule 7): spawn a fresh `lint-owner` from `lint-owner-b-state.md` (or resume me and accept the risk of a compaction).
[R] Today's lint on Part P's right texts: 681 problems over the drafts (`vpr-p`, 49 files), 579 over il-analyst-l-b's probes (`vpr-pp`), 512 over the 33 `const_ptr_init_*` self-test cases (`st-p-new`). The causes are in the state file.

No process of mine is running.
