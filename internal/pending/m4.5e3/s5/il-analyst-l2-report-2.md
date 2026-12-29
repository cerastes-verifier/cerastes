# il-analyst-l2 report 2 (final): Part A1 in the lowering, L1 to L4
Code: src/vir/lower.cpp only, in A = S/a1-wt; diff S/il-analyst-l2/part.diff (current; +191 -11). Report 1 lists L1 to L3.
Since report 1: the 1987 backstop now mirrors check.cpp's own_address (default deny).

## Self-test and regeneration
- Self-test with checker and final lowering: 6089 lowering, 1962 rejection cases, 0 problems; 6,050 files and maps identical to s4/m3-v0.
- Regeneration (lowering L1-L3, before the gate): 901 .vpr and maps over the 667 quantifier test files, all identical to HEAD.
  NOT repeated after the backstop change or with encode.cpp's gate (the whole proof is edg-backend's).

## L4: real programs, gate open (probes in S/il-analyst-l2/probes)
- order.c: two memory arguments, `c ? s->top : 0`, a guarded bool argument, two read classes, two checks in a loop, requires/ensures with two counts: 8 functions verify, c23 and c++20.
  Text: each `t__N :=` stands after its own argument's rows and before every class row.
- order_fail.c (c23): each planted error fails: check, precondition; an unheld `*n` gives null-dereference, permission, out-of-bounds; a count changed between two checks fails only the second.
- stack.c: push/pop (post-state count), calls, two loops, `b->t.n`, `*n`: 7 functions verify, c23 and c++20.
- stack_fail.c (c23): postcondition (bad value; count grown with no write; count bound too wide; post-state `*n`), precondition at a call, invariant-preserved, invariant-entry, permission for an unheld `*n` and `s->top`.
- Lint (A's scripts/lint_viper.py): stack.c clean; order.c has 1 refusal in each mode (finding 1).
- A `check`'s quantifier under `||`/`?:` or `g ||` is refused (question 262), so the `guard ? R : dummy` arm of L2 has no source program today.
- Not done: a line-by-line comparison with S/mutator-ts/fx (texts were compared with rows.md, by eye); no mutation; no run on the joined tree.

## Findings
1. lint-owner2 (rule R3, A/scripts/lint_viper.py): refuses legal text, probes/order.c23.vpr:307. A check's argument `(bool)(s != NULL && s->top > 0)`: the argument's own rows are guarded by its left conjunct
   `(((v_s__0 != null) ? 1 : 0) != 0) ==> ...` and the value is `((L && R) ? 1 : 0) != 0`, not `G ? R : d`.
2. Pre-existing, not A1: `internal check: well-formedness of the contract ... (cerastes bug: ... insufficient permission to access p_n__1.v_int)`, exit 3, beside the right `permission` error, for an unheld `*n` read in a
   `requires` after `cerastes_reads_range`. HEAD's frozen m3 does it with no quantifier (probes/plain.c, plain_after_range; plain.log). Fails closed. With A1: probes/stack_fail.c unframed_deref.
3. il-analyst-v's five self-test problems of report 1 are gone.
counsel calls: 0.
