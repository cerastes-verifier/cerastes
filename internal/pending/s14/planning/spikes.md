# The planning of S14: spikes (2026-12-24)

Run by the planning session itself (the owner's answer 1400: at most three Silicon runs at once on this workstation), on
the Viper that the frozen build of `joined` at `2f6e4825` emits (`cerastes verify <program> --keep-vpr`; M4.7's
`build/m4.7/s7/frozen/joined`, which that session removes: any build of `s14`'s base emits the same text, and `base/` keeps
it), rewritten by `tools/kw.py` (structures owned through members) and `tools/kw2.py` (a user's predicate with a kept
clause) into the form of the plan's §2, and run in the pinned Silicon with cerastes's command line (`--exhaleMode=2`, one
verifier). **To run it all again:** `. <a worktree>/build/env.sh; tools/make.sh /tmp/out` (43 files, about two minutes);
`vpr/results.txt` is this planning's last run, and every number below is from it.

## What verifies (13 programs)

| Program (`programs/`) | What it is | Time |
|---|---|---|
| `a1_last.c` | the pin's program with an `ensures` of the list: `while (n != NULL) { last = n->value; n = n->next; }` | 3.8 s |
| `a2_holder.c` | the cursor loaded from `s->head`, the holder handed back | 4.4 s |
| `a3_tree.c` | a tree descent, `return true;` inside the loop | 14.0 s |
| `a4_break.c` | a search with `break` | 4.0 s |
| `a5_return.c` | a search with `return` inside the loop | 4.2 s |
| `a6_append.c` | `for (;;) { next = c->next; if (next == NULL) break; c = next; }` then `c->next = m;` (the give-back after the write) | 3.8 s |
| `a7_write.c` | `n->value = 0;` in each node | 3.6 s |
| `c2_headread.c` | `h->value` read through the head after the walk | 4.6 s |
| `c3_dispose_after.c` | the list disposed after the walk (the consuming loop beside it is untouched) | 5.1 s |
| `c4_two_walks.c` | two walks in a row over one list | 7.4 s |
| `n1_rounds.c` | a walk inside a loop whose invariant holds the list (integer measure) | 4.2 s |
| `b1_count.c` | `push_all.c`'s `stack_get_count` over `nodes(n)`, `nodes_count`: the count on the wand, the `ensures` proved | 3.6 s |
| `b2_push_all.c` | `push_all.c`'s `stack_push_all`: the walk to the last node, `n->next = s->head`, the written fold, `s->head = head0` | 4.7 s |

For `b1` and `b2` the clause is, in the plan's syntax, `CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n))
== i + nodes_count(n))` (`k` for `i` in `b2`); the programs in `programs/` do not hold it (today's front end cannot read
it): `tools/b1.spec.py` and `b2.spec.py` give it to `kw2.py`.

## What must fail, and where it fails (30 variants)

| Variant (`vpr/`) | What is wrong | The failing row |
|---|---|---|
| `c1_dropfree.fail_leak_at_loop` | the pin as it stands: the list is walked and dropped | **one** error: the K1 row of item 6 (the loop's line) |
| `c1_dropfree.fail_leak_at_end` | the same without that row | one error: the ordinary list row at the function's end |
| `a1_last.fail_no_step`, `b1_count.fail_no_step` | no back-edge step | today's token row at the back edge |
| `a1_last.fail_script_no_fold`, `a3_tree.…`, `b1_count.…` | the step's script without `fold acc(P(w_p))` | "Folding PW(w_p) might fail", and the token row |
| `a1_last.fail_no_giveback`, `n1_rounds.…`, `b1_count.…`, `b2_push_all.…` | no give-back | the hand-over's own rows, and the wand row at the end |
| `a5_return.fail_no_exit_step` | no step before the `return` inside the loop | the return's rows, the token row, the wand row |
| `c2_headread.fail_head_read_while_lent` | the give-back after the head is read (item 8's limit) | the liveness row of `if (h != NULL)`: `lifetime` |
| `n2_pairs.fail_termination` | a walk inside a walk of the same list | "Loop might not terminate" at the OUTER loop's instance measure (1410) |
| `r1_spin.fail_termination` | an outer loop over `h` that never advances, with a kept walk from `h` inside (the cold read's R1) | "Loop might not terminate" at the outer loop: the give-back does not feed the outer measure |
| `r4_append_early.fail_tail_lost` | the append with `if (next == NULL || c->value == 0) break;` (R4): the old tail is overwritten | the ordinary list row at the function's end |
| `b1_count.fail_no_when` | the wand without its condition | "Folding P_nodes(w_p) might fail. Assertion pg_nodes_count(…) < 2147483647" in the script |
| `b1_count.fail_when_weak` | the condition `count <= INT_MAX - 1` for every `i` | "Applying wand might fail. Assertion pgw_nodes_count(w_p) <= w_g0" in the script |
| `b1_count.fail_then_wrong` | the fact with `i + 1` | "Packaging wand might fail. Assertion …" at the entry `package`, and the postcondition |
| `b2x_post.fail_postcondition` | `stack_push_all`'s `ensures` with `+ 1` | the postcondition, alone |
| `b2y_nobound.fail_when_row` | `stack_push_all` without the bound in its `requires` | the written fold's value clause, and the give-back's condition row |
| `b3_dropfree.fail_clause_needed` | a forgotten `free` over `nodes(n)` treated as a kept walk without a clause | two errors (the script's fold, the wand row): why 1408 makes the clause the opt-in |
| `….fail_vacuity_end`, `….fail_vacuity_back_edge` (8 files) | `assert false` at the function's end or after the back-edge rows | that assertion: no state is vacuous |

## What changed the design (the reasons behind 1407 to 1410)

- **Give-back on demand was built first and dropped (1407).** Its block stood before every hand-over, guarded by `a == w_h`
  over the demanded pointer `a`. In `stack_push_all`, the written fold `CERASTES_FOLD(nodes(n))` demands `nodes(n->next)`, the
  other stack's list; Silicon cannot refute that it is the walked list's head, so on that path the block ran while the
  cursor's node was open and its rows failed: a false `permission` on a correct program. Tightening the guard with
  `perm(PL(a)) < write` broke three programs that had verified (`a3`, `a4`, `a5`): a path where the head is null and the
  cursor is not (Silicon knows no relation between `w_h` and the cursor inside the loop's body) holds an empty instance
  `PL(null)` from an earlier fold, so the guard is false, the wand stays, and the end rows fail. A guard over the cursor's
  own state passed, but the fixed places need no pointer comparison at all, and every program of the first table verifies
  with them.
- **Silicon assumes a failed assertion and goes on.** That is why the K1 row of item 6, placed before the ordinary list row,
  gives one error and not two (`c1_dropfree`), so the seven files that expect `leak` at a loop keep their lines (1406).
- **A bound variable of a wand's leak row may stand only as a whole argument (1409).** `forperm … e1: Int [… == (e1 + 1) +
  old[lhs](…)]` is refused ("Quantified arguments can only be used directly"), and a bound variable that no resource uses is
  a type error. Hence one ghost per getter-free subexpression.
- **`perm(<wand>)` works** as a guard and in `assert perm(…) == none`; **`package` scripts accept `unfold`, `fold` and `apply`**
  and report each line's own failure at that line (the three rows of the plan's item 12).
- **A walk inside a walk of one list (1410):** the inner give-back makes the instance over the outer cursor's link anew, and
  the termination plugin's nested fact is per snapshot (the limit of question 574).
- A `break` before the cursor advances needs no step (the wand of the invariant is the one held); after an advance it does
  (`a5_return.fail_no_exit_step` is the `return` form of the same).

## Where the tools' Viper differs from the plan's §2 (the lowering follows §2)

The plan's §2 was corrected after the cold read (`cold-read.md`; the sentences marked **(C)**); none of those corrections
was run. Differences 7 to 10 below come from it.

1. **K1's end rows.** `kw.py` writes `assert perm(W(w_c, w_h)) == none` and a `forperm` that exempts `(a == w_c) && (b ==
   w_h)`; §2 item 6 has neither for K1: the `forperm` there reads `:: false`.
2. **The ghosts are not initialized** at the function's start (item 2 sets them to `null` or zero).
3. **Places.** `kw.py` writes a give-back before every method-level fold on demand after the loop (each `return`'s rows, a
   later loop's entry, a call) and, with `eager-apply`, right after the loop. §2 item 7 has it at the walk's place and
   before the jumps that pass it; the others are no-ops once the place's has run.
4. **Nested walks:** the K1 row of item 6 at an enclosing loop's back edge is not written.
5. **K2:** item 11's range conjuncts are not written (table T-O); `kw2.py` takes the clause, its ghosts and the place from
   a spec file; a `for (;;)` loop needs `NO_EXIT_TEST` there (the first `goto` of its body is a `break`, not the loop's test).
6. Two kept loops in one method are made by two passes with the first pass's ghosts renamed (`make.sh`, `two`).
7. **`a6_append`'s `break`** has no fold on demand, step or `w_c := v` before it: `kw.py` takes the first `goto` of a body
   as the loop's own test, and a `for (;;)` has none. (It verifies because the cursor has not moved there; §2 item 5 writes
   the step at every jump.)
8. **Item 5's blocks and rows before a K1 step** (the nested blocks over the links of `w_p`, the rows of its fold) are not
   written: table T-P runs them.
9. **A `return` after the walk's place** has a give-back in the tools (a no-op there); §2 item 7 writes one only for a
   `return` between the loop and its place. The backstop rows of item 6 at an enclosing loop's back edge are not written
   either, so a wand lost by an outer loop was never run: Part K has that twin.
10. **The ghosts at the top of an enclosing loop's body** are not reset, and the K1 row is written at the function's end
    for a nested walk too (`n1_rounds`); §2 items 2 and 6 have it at the innermost enclosing back edge.

## The survey of existing tests

A text search (files that expect `leak`, hold an invariant and a loop whose body assigns a pointer from a link and neither
frees, calls a disposer, folds nor stores a link) found seven loops; the plan's Context names them. It is a search, not a
proof: table T-K repeats it on the VIR. The three refusal pins of a dereference in a loop's condition or step
(`own_list_reject_loop_cond_deref.c`, `…_step_deref.c`, `own_via_reject_loop_cond_chain.c`) hold no instance in their
invariants, so item 10 does not reach them.
