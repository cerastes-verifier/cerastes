# Advisor report 1 (M4.7 session 7): record 0076 item 23 before its code

**Verdict: proceed after the changes.** All five questions are settled. One further question, which the brief does not raise, is the owner's (finding 1). I found no way for a wrong program to verify under the rule. As worded, though, the draft accepts forms that committed pins refuse.

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7. N = W/tests/memory/negative.

## Findings

1. **Blocking, the owner's: a getter over `x` in a `check` flips a pin outside the Flips.** `N/pred_addr_reject_getter_check.c` L71 pins exactly this refusal (`CERASTES_CHECK(nodes_count(head) == 1)`). The plan's §1 table and §2 item 23 name the form, but the Flips of B1 do not list the file (invariant 1; plan §7).
   - The same reader serves ghost initializers and ghost assignments (`encode.cpp` 15015, 15258), so opening `check` opens those too unless it is stopped.
   - Text for the owner is at the end. It blocks only the `check` half of B1.
2. **Blocking: B2's condition is too wide.** "Holds, as its only permission atoms, item 13's `cerastes_owns(*n)`" can be read to admit a function with a lone `owns(*p)` whose loop does not name `p`. That is `N/pred_loop_reject_carrier_atom_place.c` L26 and `N/pred_loop_reject_requires_atoms_a.c` L32, which stay (question 811). The plan says that the `requires` holds the atom and an instance over `*n`.
3. **Blocking: `g(*n)` in an invariant must follow the loop's own instance.** "May stand in the invariant of a loop that names `n`" would admit `N/pred_place_reject_getter_invariant.c` L52. That loop holds no instance, so it is no predicate loop, and the file is not in the Flips.
4. **Blocking: the framing row of the instance's own argument is missing.**
   - In an invariant, `inv_cell` (`lower.cpp` 6580) lowers a cell read to `kv > none ? x.v : null`, and `loop()` clears `inv_reads_` after the unit (about 30528). Reused as it is, the unit would speak of `P(null)` when a callee kept the cell, and no row would say so.
   - S63 used the bare read. 0038 item 3 has no entry row on the cell ("on entry nothing can fail"), so the separation row would be the first to read a cell that may not be held.
5. **Should fix: an outward `goto` beside an unnamed `x`.** S12 moved only a `return`'s rows out of the loop. A `goto`'s scope exit still stands in the body, where a framed cell has no permission, so a correct program would fail `lifetime`. Record 0056 item 11 met the same case and excluded it. Refuse it.
6. **Should fix: order of the written atom's rows (B2).** `loop()` writes `written_checks` after the leak rows. In a predicate loop nothing but leak rows may follow the first leak row (0070, "The lint"). S63 had these rows before the separation row.
7. **Should fix: the measure would open by itself.** Once `x` is an instance's argument, `invariant_holds_instance` (`encode.cpp` 15433) accepts `CERASTES_DECREASES(nodes_count(head))`. The refusal needs code in the reader and in `check.cpp`, and a pin.
8. **Should fix, before Commit 16: S63 never ran B2's frame case.** Its (c) is B1's local only (`c_pos`); its B2 runs are all `fill`. The pin that flips, `pred_place_reject_predicate_loop.c`, is the frame case.
9. **Note:** the self-test case `pl_carrier_address_taken_local` has an `int` cell (`selftest_cases52.inc`, mode 20). It is not item 17's local and must not change. Mode 4 (`pl_inst_arg_address_taken`) is a pointer cell.

## Questions

**1. Is the rule sound and complete?**
- **Soundness:** fails closed. **Ruling: settled:** sound; complete enough once findings 2 to 6 are in the text.
- **Why:**
  - *The loop does not name the cell.* Soundness does not rest on the word "names". The cell's permission is not in the loop's state, so a kept `&x`, an alias or a callee fails at its own permission row. A local `struct node **q` is refused earlier, as a pointer that is no holder.
  - *B2's frame.* The lent share of the liveness cell stays in the frame, and a `free` in the loop needs `write` from the unit. The join at the loop's exits adds amounts only (0038 item 7a). Record 0071 item 11 already frames block sites this way.
  - *A stale value.* The one real way in is `address_local_copy`: in an invariant its declaration would stand before the loop. `check.cpp` could not tell, because the copy looks like a plain holder. The text must forbid it, and the twin `t_null_nofold` must fail at the back edge's line.
  - *A condition that reads `x`* is tested at the top of the body (0038 item 2), after the unit is known. S63 did not run one.
- **Alternative:** carry the unnamed cell as ordinary loops do. Also sound, but it adds rows for nothing.
- **Agrees with the caller:** in substance, with the changes above.

**2. One instance over a cell plus one over a plain holder.**
- **Soundness:** no soundness content in the choice. The rows are asserts, Viper's own exhale stands behind them, and the counted leak bound is exact for two units.
- **Ruling: settled: (a), for two instances of one predicate.** Two different predicates with one over a cell are refused (M8): the plan's "Not built" names "two different predicates in a loop invariant", and item 22 refuses them over places because no spike ran them.
- **Condition:** before the commit, on the real output: both null verifies; an equal non-null pair fails; a third null unit is `leak`; a dropped node is `leak`; `assert false` probes fail. If the right program does not verify, fall back to (b) and tell the owner.
- **Note:** S63's "Not run" list reads the plan's "filter in a loop" as `filter(&head, f)` called in the loop. Test both readings.
- **Alternative:** (b) refuses "walk one list, push to `&out`", which users will write; (c) repeats what the build will show.
- **Agrees with the caller:** yes, except for two predicates.

**3. Two cells, a getter as the measure, `g(*n)` in a `check`.**
- **Soundness:** no reason of soundness to refuse the first two. Item 22 has the cross rows, and a loop measure that reads memory is already sound (0038 item 6).
- **Ruling: settled:** refuse all three, each with a pin, home M8, listed as deviations (plan §7, last sentence), and name them to the owner at the close, the measure first. `g(*n)` in a `check` must stay refused in any case: `N/pred_place_reject_check.c` L42 pins it.
- **Alternative:** build the measure now. It is cheap in code, but no spike ran it and the plan does not name it.
- **Agrees with the caller:** yes.

**4. The separation row in B1.**
- **Soundness:** none; an extra assert can only reject more.
- **Ruling: settled:** keep it in both. Besides the `.vpr` and the lint class, C twins can pin that it is written: list both lines, separation and held, as `N/pred_place_return_separation.c` does.
- **Correction:** the reason in the draft holds for a full share (B1). With B2's lent share the liveness row already fails with `permission` (S63, "isolated").
- **Agrees with the caller:** yes.

**5. `n` assigned nowhere.**
- **Soundness:** fails closed.
- **Ruling: settled:** nowhere in the function, for a loop that names `n`. A loop that does not name `n` asks nothing of it.
- **Why:** `loop_places` skips a parameter that is assigned anywhere (`fn_.assigned_params`), so the entry value is not enough even when the assignment comes after the loop. An assignment after the loop is seen only when the body is complete, so judge it in the settle step.
- **Agrees with the caller:** yes.

## Sentences to change in the draft

- **Head:** "amends 0038 item 3, 0070 items 10 and 11 as amended by its audit D, 0071 item 11, 0074 item 10, and items 13, 17 and 'Not built' here" (add 0074 item 17 if the owner approves finding 1). Replace "every other pointer variable is a holder" with "every pointer variable the loop uses, other than `x` and `n` themselves, is a holder".
- **B1, "does not name":** "…: the loop does not carry the cell (0038 item 3 is amended for it): its permission, its value and its instance stay in the frame, and no row is written. What a loop names is what `collect_local_uses` returns, for the reader, `check.cpp` and the lowering alike. That the cell keeps its value does not rest on this look: a store or a call that reaches the cell another way finds no permission in the loop and fails at its own row. Such a loop with a `goto` to a label outside it is refused (M8: the scope exit of a `goto` stands in the loop, record 0056 item 11). Which locals are address-taken is judged when the whole body is read."
- **B2, first sentence:** "In a function whose `requires` holds `cerastes_owns(*n)` and `P(*n)` (item 13; for item 22's two places, both pairs) and no other permission atom, a predicate loop may stand. A lone `cerastes_owns(*p)`, also one whose instance stands only in the `ensures`, refuses the loop as before (M8; question 811)."
- **B2, the assignment:** "For a loop that names `n`, the function assigns `n` nowhere and takes `&n` nowhere, before the loop, in it or after it (judged when the whole body is read; `check.cpp` repeats it). A loop that does not name `n` asks nothing of it."
- **The pair:** replace "of two predicates, the strict row" with "a predicate that does not hold for null keeps the strict row; two different predicates with one over a cell are refused (M8)".
- **The value, add:** "The argument of the unit is the bare read of the cell, one text in the unit, the rows and the exemption, never the guarded chain of 0038 item 6. The reader never uses item 17's copy (`address_local_copy`) in a loop's clause: its declaration would stand before the loop."
- **Rows, "before the loop":** "the cell's snapshots; **the framing row of the instance's argument (`kv > none`, `permission`: 'this loop invariant reads `x`, which this loop does not hold')**, before any row that reads the cell; in B2 the rows of the written `cerastes_owns(*n)`; then the separation row, …". At the back edge the written atom's rows stand there too, never after the leak rows. The cell's flag obligation (`uninitialized`) stays.
- **Rows, the reason:** "without it Viper's own exhale fails where the cell's whole liveness is held (B1, `internal`); with a lent share (B2) the liveness row fails. C twins list its line beside the held row's."
- **A getter:** "`g(x)` and `g(*n)` may stand in a predicate loop's invariant after that loop's own instance over the same cell; `cerastes_old_value(g(*n))` likewise, since the `requires` holds `P(*n)`. `cerastes_old_value` of a getter over `x`, and a getter over `x` in a ghost initializer or assignment, are refused (M8)." Keep the `check` sentence out until the owner answers.
- **Leaving:** add "an outward `goto` beside a cell that the loop names is 0038 item 7's".
- **Add a line of tests:** S63's twins; for each of B1 and B2 a loop that does not name the cell, with and without a `return` in it (twin: the framed list lost at the `return`, `leak`); a cell that a callee kept before the loop (the framing row); a condition that reads `x`; the pair; pins for finding 5, finding 7, two cells, two predicates, the lone atom, a ghost statement, and `n` assigned after the loop.

## For the owner (finding 1; fails closed; blocks only the `check` half of B1)

"May `tests/memory/negative/pred_addr_reject_getter_check.c` change from `rejected` to what its program does (expected: `verified`)? It pins that `CERASTES_CHECK(nodes_count(head) == 1)` is refused when `head`'s address is passed to `push(&head, 1)`. The approved plan builds this form (its §1 table, B1), but its list of changing tests leaves the file out. (a) Yes: the pin becomes a must-verify test with a failing twin. (b) No: the form stays refused, and a user copies `head` into a plain local first."

Recommended answer: (a). Default if he does not answer: (b), with the rest of B1 built and the `check` half kept for a commit of its own in session 8.

## Checked

- **Read:** the draft; plan §1, §2, §4, §7; record 0076 items 13 to 17, 20, 22 and "Not built"; 0070 items 10 to 13 and "As built"; 0071 item 11; 0074 items 10 and 17; 0038 items 2 to 7 and 7a; 0056 item 11; S63's report and its generators; Audit L's report from item 7 on.
- **Read in code:** `predicate_loop_ok`, both settle steps, `predicate_loop_rules`, `loop_places`, the invariants and back edge of `loop()`, `inv_cell`, `address_local_copy`, `scan_address_arguments`.
- **Scanned:** every rejected predicate test and doc example with a by-reference list and a loop or a getter in a `check`. The only extra flip I found is finding 1's; findings 2 and 3 are pins the wording would have flipped.
- **Unverified:** S63's run results (I read the report and the generators, not the logs). I ran nothing.

## Needs (runs for the orchestrator to assign, on the real build)

1. Before Commit 16: the program of `pred_place_reject_predicate_loop.c` with `assert false` probes in the body, after the loop and at the end, and its twin without `*n = NULL`.
2. Before Commit 15: the pair of question 2, and a predicate loop whose condition reads `x`.
