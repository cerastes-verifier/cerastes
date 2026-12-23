# test-mutator-c report 3: the NEW unkilled groups, each closed or given a reason

Outcome: every group is closed or has a reason. **No mutant showed a missing check.** One more pair of tests was needed. Time used: 16:00Z to 16:08Z.

## The new pair (tests/memory, both modes; frozen/c6 from c6-wt: pass; native-ok on the positive) [R]
| file | expect | kills |
|---|---|---|
| fnptr_forall_invariant_written.c | verified, native-ok | positive |
| negative/fnptr_forall_invariant_unwritten.c | uninitialized L26 | clause-dropped V80: the invariant row "the elements a quantifier reads have a value"; no test killed this row kind before |
My first prediction had a second line (`invariant-entry` at the same line); Silicon reports only the first failing row of the invariant, so I removed that line from my new, uncommitted test after the run. No existing test's line was touched.

## Counts [R: analyze.py over slices/ and tw/]
108 tests, 2191 mutants, 0 invalid. The count of NEW unkilled groups is 78 (the 69 of report 1, 4 from the rows of the copy twins, 5 from the new pair). All 78 are in test-mutator-c/groups-table.md, one line each, with its close:

| close | groups | reason |
|---|---|---|
| S | 37 | the mutant only makes the row STRONGER (amount-raised, guard-true, or a bound widened in an antecedent or under a negation: polarity checked by script for every bound-widened one): no wrong program passes through a stronger row [I] |
| R | 24 | the same row kind, differing in place or index, is killed by the named test and V line: element read permission / initialized, call not null, index in range, range initialized, value at a literal index, user quantifier |
| P | 9 | redundant sibling: the value row and the flag row of one permission are the same test, and at a call the callee's trusted `requires` states both again (accepted for ranges in report 2) [I] |
| F | 1 | a write permission on the cell of a compound literal just created: no program can fail it [I] |
| L | 4 | a literal index inside its bounds: widening the bounds condition changes nothing, or only adds the slot one past the end, whose value nothing states [I] |
| U | 2 | a row of the user's own integer expression (an `int` overflow check; a `0 <= x && x <= 0` contract), no Part R row |
| T | 1 | closed by the new pair |

Not mutated to a kill and worth knowing [I]: an element read whose guard is a short-circuit condition (`(c) ==> read`) has no killer of its own shape; its representative is the unguarded read.
The "old" unkilled groups (169, shapes that m1 already prints) are M4.8's list and are not looked at. All `exhale-dropped` mutants of flag fields and of block liveness survive for the reason in report 2; the scope exit of a table is killed by `fnptr_tab_scope_ended.c`.

No process of mine left.
