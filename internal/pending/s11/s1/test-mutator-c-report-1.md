# test-mutator-c, report 1 (S11 session 1): triage of the mutation lane's 29 new groups

**Outcome.** 4 twins added; with them 9 of the 29 groups are killed (G1, G4, G10, G11, G12, G13, G14, G23 by mutant runs; G1
and G4 by one test). The other 20 have a stated reason below (G3, G9, G15 an earlier row; G2, G5 to G8 rows that cannot fail [I];
G16 to G22 older read rows; G24 to G29 stronger rows). No existing test, golden or `expect:` line was touched. Time 05:21 to 05:43 UTC.

**One decision for you:** whether "the row cannot fail" (G2, G5 to G8) is an accepted reason under record 0067 item 10. I would
accept it: the same condition stands in the loop's `invariant` list, so soundness does not rest on the `assert` row.

## Files added (untracked, to commit), all under tests/memory/negative/
| file | expect | kills |
|---|---|---|
| heap_array_loop_cell_invariant_past_end.c | permission @ L21 | G1, G4 |
| heap_array_loop_cell_invariant_unwritten.c | uninitialized @ L21 | G14 |
| heap_array_loop_cell_invariant_guard_false.c | invariant-entry @ L21 | G10 |
| heap_loop_null_root_second_leak.c | leak @ L28 | G11, G12, G13, G23 |

[R] All four pass in both modes on frozen/b1 (run1.log for second_leak, run2.log past_end, run3.log the other two);
`--check-headers` 11004 of 11004 ok; `-fsyntax-only -Wall -Wextra` clean with clang-21 and gcc-16, both languages.

## Changes to my own new tests after their first run (question 160; test-mutator-c/prereg.md)
- past_end: warning #550-D (`r` used by the annotation alone): `return r == NULL ? -1 : 0;` added. Expect unchanged.
- unwritten: clause `*r == 0` gave `uninitialized` and `invariant-entry` on one line; `*r == *r` then had two definedness rows
  covering each other; now `*r <= 2147483647`. The expect line moved L20 -> L21 with one header line.
- guard_false: the second clause's framing row mapped to another line than the expected one, so `--rows expected` never mutated
  it; both clauses now share a line. Expect unchanged.
- A fifth file, heap_loop_null_root_member_unset.c (for G6), VERIFIED (predicted as UNSURE) and is deleted.

## The 29 groups (numbers: test-mutator-c/groups.py over lane/all.jsonl; runs: test-mutator-c/mut.jsonl, 28 of 40)
| group | row | twin or reason | evidence |
|---|---|---|---|
| G1 | framing assert, bound widened | past_end | [R] V109 `offset_of < len` widened: lost permission@L21 |
| G4 | framing assert dropped | past_end | [R] V109 dropped: lost |
| G10 | framing assert, guard true | guard_false | [R] V92: lost invariant-entry@L21 |
| G14 | definedness invariant row dropped | unwritten | [R] V115: lost uninitialized@L21 |
| G23 | back-edge leak row (two roots) dropped | second_leak | [R] V217: the mutant verifies |
| G11, G12, G13 | back-edge range, flag, value rows of the null root, guard true | second_leak | [R] V210, V208, V209: new permission@L28 |
| G3, G9 | invariant rows' read chain, bound widened | Behind the framing assert of the same read: the widened arm is reached only where that assert, with the same bound, has failed | [R] past_end V126, V127 widened: survivors, the assert V109 reports |
| G15 | definedness invariant row, guard true | The guard is the preceding clause, whose own invariant row is checked first at the same point: equivalent | [R] guard_false V109: survivor |
| G2, G5, G8 | back-edge range row (conjunct, row, bound) | Cannot fail [I]: a held cell's value changes only by a store (range-checked) or a call's inhale (carries the range) | [R] same condition as an `invariant` row (assigned_freed V154, V157, V160, V163), category internal |
| G6 | back-edge flag row | Cannot fail [I]: stores set the flag; every contract that gives a cell back keeps it | [R] `ref_to_uninit` ensures `old(d_int) ==> d_int` (member_unset verified); an `ensures` owns without `requires` is refused by the front end (probe/gift.c) |
| G7 | back-edge value row (`0 < k < write`) | Cannot fail [I]: with a fraction there is no store, and a callee takes half, never all, so the value is framed | [R] same condition as an `invariant` row (V153, V159) |
| G17, G22 | `check` read, null row | Older row, new guard text: lemma_local_pointer_deref_unheld.c | [R] its V40 dropped: killed |
| G16, G18, G20 | `check` read, permission row | Older row: heap_consume_use_after.c | [R] its V87 dropped: killed |
| G19, G21 | `check` read, definedness row | Older row: heap_ref_to_uninit_read.c | [R] its V76 dropped: killed |
| G24 to G29 | `check` read rows, guard true | A stronger row: it cannot make a wrong program verify; only a verified program (left operand false, read not allowed) can reject it | [I] not run |

Notes.
- [I] The permission and definedness tests named for G16 to G21 are statement reads, not `check` reads; I found no older `check`
  read of a structure member that fails on those rows. In unwritten_wrong the rows of G17 to G19 are vacuous (`*r == 5` is false).
- [R] If the lane is run again with these four: the only mutants of a shape neither in the lane nor in base/vpr are 3 on
  unwritten's own clause `*r <= 2147483647` (V116: dropped, widened). It holds of every `int` by design; it is the test's text,
  not an encoder rule.
- heap_loop_null_root_two_nulls_dropped.c has no results in lane/all.jsonl; I did not mutate it (not mine to run).
- No process of mine is left running.

## Addendum: the unrun mutants of negative/heap_loop_null_root_two_nulls_dropped.c (06:18 UTC)

[R] **The count is 67 mutants, not 33.** `394 - 361 = 33` counts the 34 base lines among the 361; `394 - 327 valid = 67`, and
`viper_mutate.generate` on lane/vpr (c23, rows of the expected line, all classes) gives 67 (test-mutator-c/two_nulls.py).

| set | groups | mutants |
|---|---|---|
| in the lane's 119: among my 29 (G2, G5 to G8, G11 to G13) | 8 | 18 |
| in the lane's 119: old, unkilled there | 9 | 30 |
| in the lane's 119: killed there | 0 | 0 |
| not in the 119, old by --new-vs base/vpr | 0 | 0 |
| **new** | **9** | **19** |
| total | 26 | 67 |

The 9 new groups are all rows of the third root `q` (four apart conjuncts; the leak row with three roots). No twin added.

| new group (Viper line) | twin or reason | evidence |
|---|---|---|
| leak row dropped (V339) | killed by this test | [R] the mutant verifies |
| value row, guard true (V331) | killed by this test | [R] new permission@L40 |
| flag row, guard true (V330) | stronger row (G24 to G29's reason): true here, `bump`'s `ensures` carries the flag | [R] survivor |
| range row, guard true (V332) | stronger row: true here, the `ensures` carries the range | [R] survivor |
| flag row dropped (V330) | cannot fail (G6's reason) [I] | not run |
| value row dropped (V331) | cannot fail (G7) [I] | not run |
| range row: dropped, conjunct dropped, bound widened (V332) | cannot fail (G5, G2, G8) [I] | not run |

[R] 5 Silicon runs (base, the four mutants above), one at a time under `timeout -k 10 600`, none timed out; predictions written
first (prereg.md), all five as predicted; results two.jsonl. Wall time 242 to 395 s a run (base 395 s) at a load average of 32
from other work on the machine, against the 85 s a mode measured earlier. No process of mine is left.
