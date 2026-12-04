# Auditor report A2 — Flips X2 (snapshot refs/tmp/e2-s4-x2a, 6aca36f7), M4.5e2 session 4
(Saved by the orchestrator from the auditor's hand-back; probes and outputs in build/m4.5e2/s4/audit-A2/.)
VERDICT: no blocking finding. The new rows are asserts of exactly the callee's formula, Silicon's own checks stay
behind them, nothing is assumed. Four should-fix items, notes. ~17 of 45 minutes.

Check 1 (formula, coverage, no assumption): call row `wf_expr(leaf, ls[i].type)`, ls = checked_value_leaves of the
callee param's struct type (lower.cpp:16159-16190); the callee's requires built from the same list (param_vars,
28802-28812, 28976-28985); return row (18763-18778) uses result_vars/contract_env names (28821-28831, 18080-18085) as
the ensures (29003-29012). Checked on emitted Viper: 112 rows in 25 .vpr, both modes, equal the callee's requires /
function's ensures clause after substitution (formula_eq.py). No leaf skipped (nested, array-member elements, matrix
member of struct pointers, pointer leaf inside an array member of structures; scan_x2.py: 54 calls, none with fewer
rows than leaves). A missed or weaker row would not be a soundness gap: the diff removes nothing (288 added, 0
removed); the call.precondition backstop (16390-16392), postconditions' internal assert per pointer leaf
(20559-20569), Silicon's check of the ensures remain: fail closed (exit 3). int * leaves get no row (caught where
formed). No inhale/assume/axiom/exhale. call() is the only method-call emitter (16369); struct results return only
through ret().
Check 2 (binding): bl__ numbering separate (bl__0, bl__1, bl__2, b__0, bl__3...); each assigned on the line before its
row, used nowhere else; no map entry for the binding; no capture/shadowing; lint clean on 8 probe files. Not probed:
a call in a loop condition.
Check 3 (spelling, message): h.q; o.in.q; a.a[0], a.a[1]; v[1].q; ph->q; mm.m[0][0]..; b.hs[0].q; "a pointer" for
takes(mk())/return mk(); `(struct H){h.q, 0}` -> h.q; all true; line = the call's or return's.
Check 4 (additions only): by reading wf_expr/struct_lens side effect out_.memory read only at emission; obligations'
sets subsets of the call's pre. Corpus: 0 call rows, 2 return rows (agrees with edg-backend report 3).
Check 5 (self-test): six of 16 cases re-run under Silicon: failing ones one error at L121, L96, L113, L84; verifying
ones verify; array cases fail on the second element only.

ISSUES
1. Should fix — scripts/check.sh:106 VIR_CASES_MIN=4079; the self-test states 4,095: raise with Commit 2.
2. Should fix (wording) — record 0065 item 11 "As built (session 4, Commit 2)" and lower.cpp:16195-16196: as built,
   any leaf whose expression is a Deref is spelled by that expression whatever the aggregate (`(struct H){h.q, 0}` ->
   h.q); a plain variable leaf written in place (`p`) is "a pointer" though Part X spells such an argument.
3. Should fix (invariant 2) — the bound row has no failing case at any level (e2x2_pass_matrix_leaf_ok verifies;
   nothing makes a bl__ row fail). From C it cannot fail alone (owns_range over a pointee with a matrix member or an
   array member of structures rejected; p + 1, &p[n] over such a pointee rejected; &v[3] is EDG's subscript error;
   &v[2] verifies by design). Say so in the X2 paragraph and name the pin's home, or add a VIR-level failing case (not
   determined whether the Kit can build one).
4. Should fix (tests) — no test at any level: a matrix member of structure pointers (`struct M { struct P *m[2][2]; }`,
   probes a2_matrix.c verified / a2_matrix_past.c one permission at the call, both modes); a pointer leaf inside an array
   member of structures (`struct B { struct H hs[2]; }`, a2_arrstruct.c / a2_arrstruct_past.c: permission at the call
   L14 and at the return L21). The plain array-member element has self-test cases and a probe but no test.
5. Note — selftest_cases44.inc:134, :173 descriptions say "one permission row"; two rows, one fails (:137, :176 right).
6. Note — rows over leaves read from memory can never be the reported failure (checked at the store).
7. Note — the store's message "uses `&p[n]` after the object it points to may have ended" for one-past: older, wording
   doubtful.
8. Note — row order: all Part X argument rows first, then X2 leaf rows; `takes2(&p[n], (struct H){&p[n], 0})` reports
   the Part X row alone; true, fail closed.
9. Note — several pointer leaves written in place all say "passes a pointer"; usability only.
10. Note for Commit 2 — the worktree src no longer equals the snapshot (D3 edits); Commit 2's src must be the snapshot's.
11. Note (style) — lower.cpp:2575-2576 comment on the closing-brace line (copies nbind's at 2573-2574).
Reproduced: the il-analyst's probes (x2_pass_past, x2_return_past, x2_atom_callee_past, x2_named_past,
x2_named_return_past, x2_nested_past, x2_array_past, x2_pass_ok), six self-test cases, the corpus counts. Not
reproduced: the other ten cases, the regen/inverse/rejections, the full self-test, check.sh.
