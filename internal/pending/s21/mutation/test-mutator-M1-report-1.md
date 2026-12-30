# test-mutator-M1 report 1: mutation lane over Part 1's new must-fail tests

**Outcome:** every row of record 0087 item 5 is killed or has a reason, but **one gap needed a twin** (now added): the joined liveness row at the END of a loop body was killed by no other test. No wrong "verified" seen. 860 mutants: 89 killed, 771 survived, 0 invalid, 0 not measured.

## The twin (taken; added to tests/, not committed)
`tests/memory/negative/heldgroup_loop_two_literals_equal_live_keep_inside.c` (`expect: error permission @ L27`, c23+c++20, twin `tests/memory/heldgroup_loop_literal_without_keep.c`): `..two_literals_equal_after_live_keep.c` with `watch_char(a);` moved into the loop body, after `t = b[0];`.

| run | result |
|---|---|
| b1, c23 and c++20 | one line, `27: permission` (the closing brace) |
| b1, `run_tests.py` on clang4 (`lane_tests.sh`, run `b1-m1`), both modes | 2 passed, 0 failed |
| `run_tests.py --check-headers` in W | 16628 of 16628 ok, 0 orphan goldens, 1 skipped |
| base, c23 | internal error at L23, exit 3 |
| b1, c23, `watch_char(a)` removed (probe) | verified |
| b1 .vpr with the joined liveness row of the body's end dropped | invariant `lvloc(LIT_2)` "might not be preserved" (internal): killed |

## Item 5's rows (drop or conjunct drop; found by the map text, both places)
| row | at the `while` | at the body's end |
|---|---|---|
| liveness, `const` object | after_live_keep (const_stat_scalar) | const_stat_scalar_loop_live_keep_inside |
| liveness, literal | heldgroup_loop_literal_after_live_keep | heldgroup_loop_literal_live_keep_inside |
| joined liveness | two_literals_equal_ and _predicate_after_live_keep | the new twin |
| values `v_`, `d_` (group and joined) | reason R; v+d together: literal_pointer_after_keep changes its output | reason R |

- **R, shadowed by the liveness row.** `v_` and `d_` are always taken and given together. Dropping all value rows of a place leaves the output as it was (one exception above); dropping them with the liveness rows loses the `permission` line in every test that expects it there. So they are a redundant pair: same category, line and text, with the invariant behind them (internal error, fail closed). By argument, not proof: `reads`/`reads_range` takes the same amount of v, d and `lvloc`, `live` takes `lvloc` only, so I know no C program where a value row fails and the liveness row holds.
- Rows of a place a test does not fail at survive trivially (they pass).
- **Heap place's snapshot** (no mutant class; by hand on b1 .vpr): each of `kl_`, `kv_`, `kd_` made plain alone on literal_pointer_write: entry invariant fails (internal), killed. All three plain: the same on const_array_pointer_write and literal_or_heap_write; right programs literal_pointer_read and const_array_pointer_read turn into errors; must-fail literal_pointer_after_keep does NOT notice. The cell guard removed (too much subtracted) is seen only by right programs (literal_beside_heap_write, owns_cell); it only refuses more, so no must-fail twin can exist.

## The tool's --owed (test-mutator-M1/owed.md)
92 groups, 57 unkilled: 26 new, 31 old. New: 4 are the joined `v_`/`d_` rows (R); 22 are must_init_loop_apply_whole's (item 6 emits no new row: passing conjuncts of that program's own invariant). `--new-vs` calls the single group rows "old" (their shape is in the base), so the table above is by map text instead. 6 exhale-dropped survivors are a local array's old scope-end exhales.

## Ran, and not run
- `--count-only`: 478 (`--rows expected`), 860 run (`mut.py`: those plus every item-5 loop row, so the body's end is mutated too), 1885 (`--rows all`, not run). About 25 min on clang4, 4 jobs, c23 Viper of b1, `--new-vs` base.
- Group drops (`groups.py`): 207 over the 23 tests, 6 rerun after a place-detection fix, 66 over 10 older must-fail tests that emit these rows (none kills any: all "same").
- Not run: c++20 Viper mutants; the twin through run_tests.py and --check-headers; nothing verified on this workstation. No counsel call. Nothing changed in src/, tests/, scripts/.
- Box: `~/cerastes-lanes/s21/mut-M1` left; no process of mine runs.

Saved here: this report, `owed.md`, `groups.res` (the 207), `mut.py`, `groups.py`; the rest is in `build/s21/s2/test-mutator-M1/`. `groups.res` files the 6 rows of const_arr_loop_other_array_after_keep under one place; the rerun (not saved) drops all three rows of a place: `lost` at the `while`, `same` at the body's end. `groups.py` is the version of that rerun.
