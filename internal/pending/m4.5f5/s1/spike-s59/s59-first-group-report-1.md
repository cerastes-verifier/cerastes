# il-analyst report 1: S59 first group, stopped at the first deviation (19:16 to 19:25 UTC)

OUTCOME: (r) verifies as designed (no import) and the two `termination` twins fail for their one reason. But the table's
"the unheld argument reports the `permission` row alone" is FALSE: an unheld argument at a recursive call reports the
permission row AND `termination.failed` at the same call (two errors). Per the briefing I stopped: (t) and (c) are NOT RUN.

Files (all under build/m4.5f5/s1/s59/; generator lib.py, gen_r.py; run1.sh runs one file, check.py compares header and output):
| Fixture | Expected | Actual | Time |
|---|---|---|---|
| s59_r_recursion.vpr | verified | PASS [R] "Silicon finished verification successfully in 10.82s." | 11.2 s |
| s59_r_self_call_fail.vpr (call on t itself, after the unfold) | termination:tuple.false @ L232 | PASS [R] one error "Method might not terminate. ... (s59_r_self_call_fail.vpr@232.5--232.24)" | 9-12 s |
| s59_r_fresh_call_fail.vpr (call on a fresh node, no unfold) | termination:tuple.false @ L258 | PASS [R] one error @258.3--258.23 | 8-11 s |
| s59_r_unheld_fail.vpr (recursive call on parameter q that holds no unit; t disposed after) | assert:assertion.false @ L197 alone | FAIL [R] 3 errors: L197 permission (tok row), L225 termination:tuple.false (the call), L229 permission (the later dispose(t) call's tok row: state after the failed row is not trustworthy) | 7.6 s |
| s59_r_twice_fail.vpr (`l = t->left; f(l); f(l);`, rest of the function correct) | assert:assertion.false @ L241 alone | FAIL [R] 2 errors: L241 "Assertion v_l != null ==> !(perm(loc(block_of(v_l), -1).tok) != write || ...) might not hold" and L269 "Method might not terminate" (the same call `f_tree_twice__6(v_l)`) | 7.7 s |
Both FAIL fixtures carry the table's expectation in their header (one permission error), so they mismatch on purpose: do not file them with those headers. Cleanest evidence: s59_r_twice_fail.vpr (nothing else wrong; the extra termination error is at the call line).

Why (my reading [I]): (1) Silicon goes on after a failed `assert` in the same path (it did not stop at L241), so the call's termination check is reached. (2) The check fails because the first call consumed PL(l); the fold on demand then makes a new instance, and the termination plugin's nested fact (inhaled at the unfold of t) is about the old one (the per-snapshot limit silicon.md Part 1 a named INFERRED; now seen). For the unrelated q it fails for the plain reason that q is not a subtree of t. So no rule can make an unheld recursive argument "permission alone" with Silicon's plugin as is.

Rule-text change I would make (item 10, "such a call stands alone"): say that an unheld argument at a recursive call may report `permission` and `termination` at the one C line (two errors, two categories), and pin it so; or have the driver drop the `termination` error of a call whose own rows already failed (the owner's choice, a driver change). The (r) tests' must-fail twin for a missing held row must then expect both (or use a non-recursive callee for the permission-alone twin).

What passed supports the design: the method form `decreases PL_tree__0(p_t)` with the plugin's automatic import (no `import` in any file), recursive calls on locals (`l := t.left`), the guarded inserted unfold, two-nested-instance predicate, fold on demand with sibling row, a loop (`tree_descend`: descends left, disposes each right subtree by a call to tree_dispose, `decreases PL_tree__0(v_t)`) all verify. Not run: sibling-row twin and fold.failed twin, pair row, null fold of a second instance, two empty trees, (c) feasibility markers. (r)'s self/fresh twins show the termination check is not vacuous.

Viper as written (for the record's text; line numbers in s59_r_recursion.vpr):
- Tree predicate: line 34, `predicate PL_tree__0(p: Ref) { (p != null) ==> (<block atom: wf, offset 0, acc+tok, lvloc == loc(block,-2), len(block)==1 && len(member k)==1 for k=0..2, acc v/d of members 0,1,2 with d ==> wf-and-size / range, d of 0,1,2> && acc(PL_tree__0(left), write) && (left != null ==> acc(lvloc(block_of(left)).lv, write)) && acc(PL_tree__0(right), write) && (right != null ==> acc(lvloc(block_of(right)).lv, write))) }`. The nested units are plain conjuncts of the body (I wrote them as one flat `&&` chain; the baseline's own list predicate uses nested parentheses: same meaning).
- Method measure: line 67 `decreases PL_tree__0(p_t)` after the `ensures`; same at 339, 604. Loop: line 770 `decreases PL_tree__0(v_t)`.
- Fold on demand over a tree node (lines 122 to 150 for `res`): `if (perm(PL_tree__0(a)) < write) { <block rows under (a != null) ==>>; if ((a != null) && (perm(cell0.v) > none) && (cell0.v == null)) { fold acc(PL_tree__0(null), write) }; assert (a != null) ==> (perm(PL_tree__0(cell0.v)) >= write); assert (a != null) ==> ((cell0.v != null) ==> (perm(lvloc(block_of(cell0.v)).lv) == write)); <the same for link 1>; assert (a != null) ==> ((cell0.v == null) || (cell0.v != cell1.v)); fold acc(PL_tree__0(a), write) }; assert perm(PL_tree__0(a)) >= write; assert (a != null) ==> (perm(lvloc(block_of(a)).lv) == write)`. Sibling row verified as holding at tree_insert's `return t` after `t->left = tree_insert(...)` (Silicon proves it from the two liveness cells).
- Guarded pair row with the null fold: not written (the (t) group did not run).

Shape differences from the baseline's emitted list Viper (build/m4.5f5/s1/base/vpr/tests/memory/own_list_stack.c.c++20.vpr): the baseline's fold on demand has no unguarded first wf row (I dropped mine to match); its loop invariant is `wfp && size` in one line, mine is `wfs` as two clauses (same); the null-fold guard matches (`a != null`, `perm(cell) > none`, `cell == null`); mine keeps `//` comments, extra parentheses, no `__wf` methods, malloc/abort/free as hand-written trusted methods, every `d` assert in the baseline lacks the parentheses mine have.

Machine: no Silicon or z3 process left running. Not committed. Next step if continued: (t) fixtures (sibling, fold.failed without the row, site at call and return, pair row, two empty trees at call/return/loop), then (c).
