# Audit BL, third pass (M4.5f5 session 2): the literal-`null` fold on demand inside a loop (snapshot B4 71acb3e8)
(saved by the orchestrator from the auditor's hand-back, in substance; auditor a2cd45709ce9035d1, Fable)

Round 05:27-05:33 UTC; read-only; three Silicon runs, gated; no advisor call; no process left.

## Outcome
Sound as far as tested (one case argued). The admission (scripts/lint_viper.py:7202, `ok = a == "null" or (...)`) is
exactly the operand `null` by whole text (`a` is `_LIST_IF_FOLD_RE`'s capture, :5555: an identifier or a depth-1
link; `null` is a Viper keyword). 27 one-edit mutants of the real tree_loop_call_null.vpr on B4, B3 and the base: B4
refuses 26 (the one it passes edits the call's argument, note 1): names like null (`nullx`, `null_`, `NULL`, `zz`),
`null` inside something larger, a null guard over a fold of a variable, another predicate's null (undeclared PL_, a
user's P_), other shapes (`<= write`, `< none`, `if (true)`, `unfold` of null, a bare fold, the fold twice, at 1/2):
all refused. Not tested: the null block of a second declared node predicate (would be admitted, holds nothing). The
new test pins four near-names on both fixtures; five weakenings each fail a test.
Silicon (`--exhaleMode=2`): tree_loop_call_null.vpr (real) refused: termination at the call (84) only, the test's
expected error; list_loop_call_null.vpr (no recursion) verifies; n9_call_over_var.vpr (null block kept, call over
`v_t__0` the loop neither holds nor declares; lint clean in B4) refused (no permission to PL(v_t__0), termination).
Argued, not run: a stray null block in a predicate loop under `decreases PL(v)`.
Regression: 116 earlier mutants, B4 vs B3: no verdict difference; in b3/vpr 12 files hold a fold on demand over null,
two inside a loop (own_tree_rec_loop_call.c both modes): B4 passes them, B3 refused each once at line 54; the base
lint refuses the list fixture with the same rule (old gap confirmed); fixture identity with b2, b3, mut-b/vpr2;
TreeRecursion* on B4: 40 OK.

## Notes (none blocking)
1. The call-over-variable mutant is lint clean in B4: the lint never tied a call's argument to its fold on demand
   (presence is viper_mutate.py's); before the fix the null guard's refusal happened to cover that file; Silicon
   refuses it. Pre-existing, for S9.
2. list_loop_call_null.vpr has no source in the repo; if no repo test verifies a call with a literal NULL inside a
   loop, the probe is the natural must-verify twin of own_tree_rec_loop_call.c.
3. S9: add the null fold on demand in a loop to the Part B admissions (check: Silicon's termination at the call).
4. tree_rec.vpr's header residual closed.
Not run: the token-level check and the full test_lint_viper.py on B4; a Silicon run of a loop-measure mutant.
