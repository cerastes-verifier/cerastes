# Re-read B-2 report (M4.5f5 session 2): Audit B's fixes on SNAP de82c6a9
(saved by the orchestrator from the auditor's hand-back, in substance; auditor a0bc3f62aa87e6aa7, Fable; prepared,
unrun probes in /tmp/claude-1000/s/480463328446/scratchpad/rereadb with run.sh new|old)

## Verdict
**No blocking finding, but NO PROBE RAN**: the session's `viper_mutate.py` lane (mut-b/lane.sh, from 04:00:06 UTC)
held the machine for the whole window, and the auditor kept the rule. Everything rests on reading the diff, the
frozen binaries' strings and the b2 artifacts. By that evidence the fix closes issue 1 and note 5 fail closed and no
test correction weakens an expectation. Two should-fix items, five notes.

## Issues
1. **Should fix: record 0073 does not state D-2** (invariant 6): item 11 and "Not built" read as if every
   `v->m = f(...)` is accepted; built: a store whose call comes from a macro expansion (`t->left = ID(t->left);`) is
   refused (encode.cpp:30600-30617, `c != x`), pinned by `negative/own_tree_reject_store_from_macro.c`. By reading,
   the store is the only item-11 position that refuses a macro-expanded call (check.cpp:2101-2110 `mark_alone` peels
   `ReportAt` for an expression statement, a `return`, a declaration, an assignment to a local; check.cpp:4701-4705);
   not reproduced. A wrapper macro is ordinary C: a user will meet it.
2. **Should fix (test strength): `negative/own_tree_rec_other_tree.c` is weaker than probe q1d**: q1d unfolds `u`
   and calls `g(u->left, t)` (nested in an instance the function holds, not in the measure's); the committed twin
   calls `tree_swap_call(u, t)` with nothing unfolded, so no nested fact exists. An encoding that let any nested fact
   discharge the measure would still fail this twin. Candidate: `if (u == NULL) { tree_dispose(t); return; }
   tree_other(u->left, t); /* here */ tree_dispose(u->right); free(u);`.
3. Note: the split texts made one self-test needle ambiguous: `selftest_cases57.inc:464`
   `partb_lower_measure_of_a_user_predicate`, needle "is an instance of something that is no node predicate's", is
   contained in the new at-call text (lower.cpp:18058); the case's program has a self-call, so it passes on the
   at-call arm alone and no longer pins lower.cpp:31310. The same overlap predates the fix for
   `partb_lower_measure_beside_an_integer` (line 446; lower.cpp:31303 and 18051). Fix: needles ending in " (record",
   or programs with no call.
4. Note: issue 1's own shape has no VIR-level case: every self-test case puts the instance first; with the integer
   first, lower.cpp:18046 and 18514 read only `front()` (the at-call arms treat the measure as an integer tuple); only
   lower.cpp:31293-31305 and check.cpp:2622-2632 stand behind the reader for that order; the C pin covers the reader
   alone (verify_encode returns before check_program). One `rc` and one `ru` case with `[3, Instance]`.
5. Note: bookkeeping of expect-line edits: (a) two files gained a `lifetime` row (`own_tree_callarg_clear_unowned.c`,
   `own_tree_callarg_store_loop_unowned.c`): question 160 covers a corrected line or neighbouring category, not added
   rows; list them under question 498's precedent; (b) eight headers say "no expect line changed" while the line
   number moved with the edited program (own_list_rec_dispose_self L20->L19, own_list_rec_dispose_written_self
   L21->L20, own_tree_rec_dispose_self L22->L21, own_tree_rec_dispose_written_self L23->L22,
   own_tree_callarg_assign_local_leaks L56->L58, own_tree_callarg_assign_local_loop_leaks L58->L61,
   own_tree_rec_mutual_mixed_no_descend L34->L35, own_tree_reject_callarg_address_taken L30->L33); (c) the four
   `_self` headers say "uses the variable by another statement" while the read became a write (`t->value = 0;`).
6. Note: the macro pin may not distinguish the fix from the old backstop (same tag; the old position L29 or L23 not
   determined); the reversed-order pin does distinguish (the tag changes).
7. Note: the reader's rules short-circuit: a written measure with several faults gets the first rule's refusal only.
   Fail closed; diagnostics only.

## Answers (by reading)
1. Issue 1 closed in every order and count: an Instance in `decreases_` implies `written` (encode.cpp:9113-9117); the
   new lambda (36683-36698) selects the function wherever the clause stands; size != 1 refused at 36734; no previously
   accepted program changes (the newly selected lists all have two or more clauses); no path to lowering without a
   reader verdict found (pure, bodiless, marker, `old` refused at the clause, 9037-9049; an implied measure is alone,
   held, in a cycle by construction and gets the mixed-cycle check).
2. Note 5 refuses exactly the wrapped forms and accepts nothing new (the accepting path needs `c == x`; a wrapped
   call used to go on to check.cpp, which refused it; `ReportAt` is made for an operation node from a macro body used
   on another line than its `#define`, 16839-16856, 16881-16904).
3. The 11 new tests pass in both modes (partB-run-4.log, 30 passed, 0 failed, on a binary cmp-identical to b2); the
   pins are correct (the reversed one sensitive to the fix); `own_tree_rec_both_trees.c` a real positive, no inhale or
   assume; `own_tree_rec_other_tree.c` weak (issue 2); the four non-descending twins match probes q1b, q1a, q1c2,
   q1f; the borrowed-subtree pin correct (fail closed, M4.5f3).
4. The corrections weaken nothing; no expect line became `verified`; diff b1/b2 rejections shows only edited and new
   files.
5. The record matches what is built, except D-2.

## Checked statically
The whole diff 598acc65..de82c6a9 -- src tests; the audit binaries cmp-identical to b2/bin and to build/; the frozen
binaries hold the three new lowering texts and neither old one (b1 the reverse); the 28 fix files byte-identical to
SNAP; no inhale/assume in the seven new verifier tests' Viper.

## Not determined (the prepared probes settle each)
a1-a13 (orders and counts of clauses, expect the reader's `unsupported_annotation`), m1-m13 (old vs new on the store
forms; the macro pin's pre-fix line; whether a macro-expanded call verifies in the other item-11 positions), the
frozen self-test re-run, issue 2's candidate twin.
