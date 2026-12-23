# test-mutator-d report 1 (M4.7 session 4): the mutation lane of Part C's new must-fail tests

Times 2026-12-23. Build: `frozen/c2` (its `src` equals W's: `diff -rq $W/src $S/c2-wt/src` empty at the start) [R].

## Outcome
- **No wrong program found.** 58 NEW unkilled (class, row shape) groups at first; 9 closed by new twins; **49 left, each with a reason below** (34 of them are rows the pre-Part-C binary emits identically).
- **A row nothing tested, now tested (say first):** no Part C must-fail test exercised the scope-exit `exhale` of a function-pointer cell: with it dropped, a call through
  the address of an inner-block local (a use after scope) **verified** [R: `tw2.jsonl`, `exhale-dropped` `verified` on `fnptr_cell_address_taken_scope.c` and `fnptr_cell_member_scope.c`].
  The encoder emits the row and `frozen/c2` refuses all three new programs, so this was a hole in the tests, not in the verifier.
- No dispatcher row is left without a twin or reason. The one conversion-row family left (`function-type:precondition`, groups 47-49) is emitted identically by `frozen/base1`.

## Counts [R]
| | tests | valid mutants | invalid |
|---|---|---|---|
| the lane (all `expect: error` files of `git status` in tests/ and doc/; **no sampling**) | 88 | 1015 | 0 |
| the 9 new twins | 9 | 119 | 0 |
- Together: 290 groups, 201 unkilled: **49 NEW**, 152 old (M4.8's list). Survivors by class: `test-mutator-d/owed.log`; table: `test-mutator-d/owed.md`; rows with test, V line and C line: `test-mutator-d/new-final.json` (script `triage.py`).
- One slice hit its 300 s `timeout` (rc=124, not a memory kill); its one unfinished test was rerun alone (`slices/03b.jsonl`). No data missing.

## The 49 groups left (indices are those of `new-before.json`)
Groups on function-pointer cells, the dispatcher or a call through one first.

| groups | rows | reason |
|---|---|---|
| 2, 9, 21, 22 (4) | the value cell's permission at a return or scope exit: `fnptr_block_extern_no_null.c` V75, `fnptr_cell_freed_maker.c` V68, `fnptr_cell_struct_nested_no_null.c` V54, `fnptr_cell_zero_fill_nested_call.c` V73 | A cell's value, flag and liveness permissions are granted and taken together [I], so where this row fails the next rows of the same return fail with the same category and line. Checked with lending programs (the mutants are `same`), and with all those rows removed by hand Silicon still refuses at the Viper postcondition or the liveness row [R: `probe/*.drop.vpr`; three programs]. |
| 15, 16, 17 (3) | loop invariant over `s->cb`: `fnptr_cell_loop_nulled.c` V134, V158, V159 | The same loop with an `int` member, on `frozen/base1`, gives V134 identically and V158, V159 with only the field name changed [R: `probe/loop_int.vpr`]. |
| 13 (1) | `fnptr_cell_global_tentative_external.c` V47, the flag of `gs.cb` | A global always holds a value, so the flag is true wherever the permission is held, and without the permission V46 fails first at the same line [I]. |
| 12, 14 (2) | the same test, V46 and V47, `guard-true` | The mutant makes the row stronger: no wrong program can pass through it. |
| 3, 4, 5 (3) | `fnptr_cell_contract_state_no_null.c` V88, the pointer-validity row of the argument `&w->state` | `frozen/base1` emits the identical row for the call through a parameter [R: `probe/contract_param.vpr`]; not a Part C row. |
| 19, 20 (2) | `fnptr_cell_static_addr_claim.c` V166, the liveness row of a loaded pointer | `frozen/base1` emits the identical row for the same program with `int` cells [R: `probe/static_int.vpr`]; not a Part C row. |
| 24-57 (34) | lending, return and arithmetic rows of the Audit M join tests (`fnptr_join_element_lend_wrong.c`, `_returned_cell_wrong_more.c`, `_loop_implementer_wrong.c`) | `frozen/base1` accepts all three tests and emits every one of these rows identically [R: `vpr-b1/`]: they are Part A/B rows that no earlier test happened to spell, not Part C rows. |

## New files (all `tests/memory/negative/`, both modes)
Each was run singly on `frozen/c2` in c23 and c++20: exactly the expected error [R: `tw/*.out`].

| file | expect | closes groups |
|---|---|---|
| `fnptr_cell_member_requires_max.c` | `precondition` L24 | 0, 1 |
| `fnptr_cell_contract_state_state_max.c` | `precondition` L28 | 6, 7, 8 |
| `fnptr_cell_freed_maker_unset.c` | `uninitialized` L22 | 10 |
| `fnptr_cell_global_tentative_no_atom.c` | `permission` L23 | 11 |
| `fnptr_cell_address_taken_scope.c` | `permission` L23 | 18 (scope-exit exhale) |
| `fnptr_cell_member_scope.c` | `permission` L27 | 18 |
| `fnptr_cell_nested_scope.c` | `permission` L32 | 23 |
| `fnptr_cell_global_lent_reads.c` | `permission` L29 | none: kept as the only must-fail I wrote for "a borrowed `reads` of a cell not given back at return" |
| `fnptr_cell_scope_lent.c` | `lifetime` L35 | none: kept as the only Part C must-fail of the scope-exit check itself on a cell (a lent share still out) |

- Delete the last two if you want only killing twins; nothing in the counts changes but the test total.
- **For lint-owner-b:** Viper of these 9 is in `test-mutator-d/vpr-tw/` (18 files).

## Your message: `fnptr_cell_reject_recursion_bodiless_nested.c`
Replaced by `edg-backend-c/g/nested_granted.c`'s program, header kept, `@ L33` (the conversion site `struct ops a = {handler};`). No-Silicon hook: refused with `cerastes-function_pointer_recursion` at line 33, c23 and c++20,
on `frozen/c2` and on a copy of `side722/build/cerastes` (with its `cerastes-fe`) [R].

## Checks [R]
- `run_tests.py --check-headers`: 12062 of 12062 ok, 0 orphan goldens (after the last new file).
- No-Silicon hook: the 88 lane tests 170 of 170 written; the 9 new files 18 of 18.
- `lint_viper.py` (CERASTES_JOBS=1, the script as it stood): the lane's and the positives' Viper, 289 files clean; the new files', 18 clean.
- gcc 15.2 `-fsyntax-only -Wall -Wextra`, C23 and C++20, on the 9 new files: silent. Clang not run.
- Not run: `run_tests.py` on any test, `test_run_tests.py`, `build_docs.sh`, `check.sh`.
- No process of mine is left (the `java` running at 05:22Z is s16's, by its path). I removed one `/tmp/viper_mutate.<pid>` directory that my timed-out slice had left, and my copy of the side722 binaries.

## After the hand-back: Audit 747 S1
- `tests/memory/negative/call_no_contract_decreases.c` (L17) and `fnptr_call_no_contract_converted.c` (L34, 45, 55, 65, 74), both modes: no-Silicon hook on `frozen/c0` and on a copy of `$W/build/cerastes`: exactly those lines, no warning; `--check-headers` 12067 of 12067 [R]. `run_tests.py` not run on them.

## Advisor checkpoint sets (5b fences, 5c)
- g5 probes corrected: Viper and map byte-identical, W/build/cerastes against side722, 6 probes, 2 modes (copies in test-mutator-d/g5/{w,side}).
- W/tests/memory/negative/fnptr_fence_node_bodiless.c (L36), fnptr_fence_node_type.c (L38): refused on W/build, encoded on side722.
- grants set: fnptr_grant_reject_no_contract.c (L22), fnptr_grant_static_{caller,implementer}.c and _claims twins (L37, L24); full runs on both binaries, both modes, as expected; FLIPS.txt updated.
