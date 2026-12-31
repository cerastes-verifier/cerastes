# test-mutator-8, report 3: point 3, the mutation run and its analysis

**Outcome: every kind of row that Part B adds now has a test that fails without it, or a reason below. It needed 5 new must-fail tests (both modes, pass on d1, uncommitted). No row was found missing from the encoder, nothing new verifies.** `--check-headers` 16762 of 16762.

## Counts
- Lane: 38 tests, 1473 valid mutants, 0 invalid, 0 failed tests: 291 killed, 1182 survivors. 503 (class, row shape) groups, 375 unkilled, 168 new against s1/a2/vpr.
- With the drop mutants of the 5 new tests (local, d1): 1564 mutants, 309 killed; 176 new unkilled groups: 66 of row drops, 110 of the other classes.
- The 66 drop groups: 55 have a test that kills the same drop on the same row kind at the same site; 11 have a reason (last table).
- The 110 others: `guard-true` and `amount-raised` make a row stricter, so they cannot show a missing check. `bound-widened` (lane's survivors, checked by a polarity script, tm8/mut/polarity.py): 217 of 234 are in a premise or under a negation (stricter); 13 stand in the guard of a read inside a row (`c ? read : fallback`; the row's bound row reports that index first); 4 are `2 <= 3`, `2 <= 2` (a constant count) and `0 <= offset_of(member)` twice (true by construction).

## By kind of row (a test named = dropping the row changes its errors; "new" = written now)
| row under the quantifier | `check` under `\|\|`, `?:` | `do ... while (0)` | loop invariant | call / contract |
|---|---|---|---|---|
| index in the block | forall_arm_check_past | forall_do_while_past_local (new) | forall_arm_invariant_past | forall_call_argument_negative_element |
| value and flag permission | forall_opened_null (new) | forall_opened_null | (lines carry location-in-range: forall_arm_invariant_past) | none emitted |
| element initialized | forall_or_right_check_uninit | forall_opened_uninit (new) | forall_opened_uninit | none emitted |
| block alive | forall_or_right_check_dangling | do_while_pure_read_dangling | none emitted | none emitted |
| base not null | forall_opened_null | forall_opened_null | none emitted | none emitted |
| the property | forall_arm_check_false | forall_do_while_false | forall_or_right_invariant_missed | forall_left_of_or_caller, _pure_wrong |
| the conjunct beside it (question 2229) | forall_and_under_or_conjunct_false (new) | same | same | - |
| item 9, a `pure` application | - | do_while_pure_read_pointer (new: null, one past), do_while_pure_read_dangling | - | - |

Before the new tests nothing failed without: the permission, not-null and do-once bound rows, the initialized rows of loops and do-once, the conjunct's value row at all three sites, and item 9's argument rows.

**Value and flag permission** are a redundancy with each other (the same wildcard permission of the same places, same category and line): on forall_do_while_past, dropping V69 moves the error to V70 and the reverse; dropping both, V72 (the flag's own read) reports it; dropping 69, 70, 72, 73 verifies. With a null base (the new test) each single drop also changes the errors.

## The 11 drop groups with a reason
| rows | class | reason |
|---|---|---|
| plain amount, at a call (2; forall_pointer_loads_positions_wrong V243, V244) | not Part B | Part A's lent amounts; the caller holds the cell whole: true by construction here |
| location validity and lent permission of a whole local range or member at a call (5; forall_call_member_argument_negative V193, forall_pointer_elements_positions_null_caller V125 to V128) | true by construction | a local array's own elements, older call rows |
| `a[i] % 1`: divisor not zero, no overflow (3; forall_opened_uninit) | true by construction | constant divisor 1 (the new test's own body) |
| initialized flag over a parameter's range in a loop (1; forall_or_right_invariant_missed V177) | true by construction | the `requires` range is initialized |
Also never noticed, old shapes: forall_pure_first_loop_wrong V128 (flag of a local array initialized whole).

## New tests (tests/memory/negative/; 2 to 6 s a mode)
| file | expected (c23, c++20) | twin |
|---|---|---|
| forall_and_under_or_conjunct_false.c | check @ L19, invariant-entry @ L28, L40 | forall_and_under_or.c |
| forall_opened_uninit.c | uninitialized @ L23, L38, L51 | forall_or_right_invariant.c |
| forall_opened_null.c | lifetime and null-dereference @ L20 and L28 (a null base is both) | forall_or_right_check.c |
| forall_do_while_past_local.c | out-of-bounds @ L17 | forall_do_while.c |
| do_while_pure_read_pointer.c | precondition @ L19, L29 | do_while_pure_read.c |
Their categories are the record's; the lines and `lifetime` beside the null error were read from the first run on d1.

## Commands (S = build/s19/s2)
- `bash S/tm8/mut/read.sh` (counts, owed.md); `python3 S/tm8/mut/matrix.py`, `left.py`, `polarity.py`; `hand.py <test> <lines>...` for the hand drops.
- New tests: `tools/memrun python3 S/tm7/rtt.py S/d1-wt/build/env.sh S/tm8/times_new.tsv -j 2 --vpr-dir build/s19/s2/tm8/new/vpr <files>`.
- Not run: the non-drop mutant classes on the 5 new tests; the lint over them.

The lane's job directory `s19-jobs/tm8-mut` is removed (results are in S/tm8/mut/out). No counsel call, no commit, nothing of mine running.
