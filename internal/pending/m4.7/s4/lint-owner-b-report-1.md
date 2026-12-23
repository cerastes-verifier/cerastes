# lint-owner-b report 1 (M4.7 s4): the lint for a user predicate's clause over a function-pointer member (722 (b))

**Outcome: built in `s4/side722/scripts`, nothing of it in `$W`.** [R] The new lint is clean on 23596 emitted files (`base1/st` + `base1/vpr` + `il-analyst-b/st-7`, the 27 new `fnptr_pred_*` among them; `lint-owner-b/oracle.log`), so no file the base
accepts is refused there. `test_lint_viper.py` 2732 tests in 6 shards, all OK; `test_lint_mutate.py` 118 OK; `test_viper_tokens.py` 121 OK (1 skipped). No Silicon, no build. No process of mine left.
**No decision is needed from you.**

## What to carry into `$W` after Commit 5
- `s4/lint-owner-b/lint722.diff` (4 files: `lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`). [R] `git -C $W apply --check` passes as of 03:17Z, and `$W`'s four files equalled my starting copies then.
- `s4/side722/scripts/testdata/q722_preds/` (new, 10 files, 192K: the lowering's text of 5 VIR cases from `st-7`). It is not in the diff: copy the directory.
- If Audit C changes the lint in `$W` first, the diff needs re-applying; send it to me or to the agent that holds the fix.

## Rules (`lint_viper.py`) [R]
1. **Body** (`pred_body_problem`): a user predicate takes a `fn_` leaf of a member `loc(member(p, k), 0)` (`acc(v)`, `acc(d)`, flag, no range), never the leaf `p` (a `K *` cell). Member clauses `loc(member(p, k), 0).v_fn_.. != 0` are the LAST conjuncts
   (after the nested unit and its getter clauses, under the guard), over a leaf of the block, one per member; any order among members. No node predicate and no payload has one.
2. **Cell reads** (`lint_fn_cells`): a function or domain holds no cell; a user predicate names only cells of `loc(member(p, k), 0)` and reads a value only in those clauses.
3. **`fold` rows, required** (`lint_member_clause_rows`): the non-blank lines right before `fold acc(P(a), write)` are one row per clause, in the body's order, `assert [(a != null) ==> ](loc(member(a, k), 0).v_fn_.. != 0)`, guarded exactly when `P` is nullable
   (a `fold` of `null` too, as the lowering writes it), map `assert.failed`, category `fold`. This is stricter than the value-clause rows, whose presence no rule requires.
4. **Getters:** no `pg_` body reads a `fn_` leaf; a getter's `__wf` method has no ghost formal for one.

## Tests and mutants [R]
- `MemberClauseBodyTests`, `MemberClauseUnitTests` (passing and failing per rule). `lint_mutate.py`: `fn-clause-row-dropped/-weakened/-cell/-moved/-category`, `fn-clause-body` (`CLAUSE_CLASSES`); `ClauseClassTests`, with an ablation showing that rule 3 alone
  refuses a dropped, weakened or re-categorized row.
- On all 27 `fnptr_pred_*` files of `st-7`: 789 clause mutants and 1188 cell mutants, all refused.
- **Two tests of Part C changed** (they pinned "a user's predicate over a cell is not built"; no `expect:` line): `test_a_users_predicate_holds_no_cell` is removed; `test_the_body_rule_takes_a_cells_leaf_in_a_node_predicate_alone` is now
  `..._of_a_member_in_every_predicate` (accepts a member's leaf in `P_`, still refuses the leaf `p` and a body with no predicate name). Please check.

## What the lint cannot see
- A clause that the body does not state (the source had it, the text lost it): accepted. It fails closed (`unfold` gives less).
- A clause added to a body of a unit that never folds the predicate: no row is owed there, and the lint has no C source to compare.
- The rows' message and note are not read (only id and category), as for the value-clause rows.

## Not done
- D5 (a list node or `owning` payload with the member): not built, nothing changed for it; node predicates keep Part C's rule.
- Waiting for your word: strings in a contract type.
