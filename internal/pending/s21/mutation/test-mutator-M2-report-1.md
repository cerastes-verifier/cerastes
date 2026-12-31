# test-mutator-M2 report 1: mutants of record 0087 item 7's row and F5's ghosts

**Outcome:** one real gap, with a twin proposed. Item 7's row at the END of a body is killed only by a false-alarm test; a wrong program that needs it is below. No wrong "verified" on r5. Nothing in src/, tests/, scripts/ changed. No counsel call.

## Proposed twins (in S/test-mutator-M2/twin/)
| file | expect (both modes) | base | r5 | kills (c23 Viper) |
|---|---|---|---|---|
| `loop_atom_read_order_iteration_freed.c` (twin `loop_atom_read_order.c`): **take it** | `permission @ L22` | **verified (wrong)**, both modes | permission @ L22 | end-of-body row dropped: verified; both rows dropped: verified |
| `owning_field_loop_taken_entry_freed_data.c` (twin `..taken_data.c`): optional | `permission @ L29`, `leak @ L40` | rejected (c23) | as expected | entry ownership rows of `v->data` dropped: internal errors |

## Item 7's row (14 tests with the row; dropped, `true`, guard false: identical outcomes)
- One place only: 36 of 38 drops unchanged (the other place reports the same line and category; the lint refuses a one-place drop). Exceptions: entry row, `peek_owns_freed` (adds `invalid-free @ L30`); end row, `order_iteration_false_alarm` (verified).
- Both places: killed by `peek_owns_freed` (loses `permission @ L25`), and verified in five false-alarm tests (`live_after_block`, `order`, `order_iteration`, `owns_after_block`, `written_owns`). In the other 8 tests another row reports the same place.

## F5's ghosts (16 short must-fail tests)
| mutant | killed / run | note |
|---|---|---|
| `lpb_`, `lob_` assignment at the entry | 16/16 each | |
| at the end of the body | `lpb_` 13/16, `lob_` 10/16 | |
| conjunct `lob == (guard && p != null)` | 14/16 | |
| conjunct `lob ==> p == lpb` | **0/16**, and 0/6 right programs | reason: dropping it only assumes less, so no must-fail test can kill it; the lint requires it. I also wrote a right program that keeps the block across the back edge: it verifies with the conjunct dropped. Why, I did not find out |

## Rows of `v`'s site and the user's site
Only failing rows were run (dropping a passing assert changes nothing). Four row shapes fail in the F5 must-fail tests, all at the end of the body:
- leak row: killed (`for_leak`, `held_leak`, `leak_data`, `peer_leak` verify);
- pair `(*pv)->data` / `v->data`: killed (`held_twice`);
- "needs `*v->data` to have a value": killed only by `unwritten_false_alarm`;
- "needs to own the whole `v`": unchanged on `peer_dangling`; covered by the next row of the same text (run by hand: Viper line 418).

**Every other row of the two sites, both places, is unkilled by F5's tests.** Reason: they are the rows of records 0054 item 4 and 0056, from the same code (item 4: "unchanged"); I did not re-run older tests for them. Entry ownership rows, by hand on the data twin and on a `v`-freed variant (`..entry_freed_owner.c`): dropped, Silicon still errs (internal), so fail closed. The value rows were not shown by hand.

**Also:** record 0087 "Tests" lists "`v` freed before the loop, a mapped row" for item 4; I found no such must-fail test (no F5 test fails at a loop's entry). The data twin covers the `v->data` form. The `v` form reports at L31 in c23 and L28 in c++20, so it needs one mode per file.

## Run / not run
- Lane `cerastes-lanes/s21/mut-M2` (`mut2.py`, c23 Viper of r5): 41 unmutated runs (all as expected), 237 mutants: 150 unchanged, 72 new error, 12 verified, 3 lost; none not measured. 12 jobs until about 04:55 UTC, then 4. The first 38 guard-false mutants were invalid (my script's bug) and were run again.
- Not run: long-tier tests (`nested_dfree`, `second_leak`, `second_false_alarm`); c++20 mutants (except the two `.cpp` tests); `run_tests.py` and `--check-headers` on the proposed files. No verifier run on this workstation. No process of mine is left.
- Results: S/test-mutator-M2/results.jsonl, an.py, mut2.py.
