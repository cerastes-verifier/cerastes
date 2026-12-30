# Audit C (S19 session 2, Part C, snapshot refs/tmp/s19-s2-c2): report

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = W/build/s19/s2, A = S/audit-c. L = src/vir/lower.cpp of the snapshot (copy: A/lower.cpp).
Lane binary `il8c3`: its lower.cpp patch is byte for byte the audited one. "a2" = Commit 1's build, "base" = 6a648313a2.

## Verdict
**No wrong program was reported verified. Everything found fails closed. Part C is not ready to commit: B1 and B2 change verdicts that a2 had (the plan's stop rule).**

**E6, the asked verdict: the binding is right as built. Keep the form; do not refuse it by name.** The callee gets the value C gives it. The operands of the bound value are locals or snapshots that nothing assigns between the binding and the call, also with a comma write, a store, a loop, a loop condition, a guarded call and nested calls. What is wrong is which ROWS were moved to the local (B1) and how wide the fallback is (S1).

## Blocking
**B1. Rows of the call read the bound local before it is assigned. Right programs that verified are refused.** L:25103 `rows_read_bound_values`, used at L:25506 and L:25515; the rows are the clause rows (L:25665, dependency `v.dep`) and the pair rows of the call's accesses (`ca.dep`, L:25867).
The binding is an item with the set PRE(c) (exact) or all arguments' sets (base). A row that reads only one argument has a smaller set, so `emit_full` may place it in an earlier slot. Before the diff it held the expression and was right there. The replacement also covers range bases and COUNTS (`bound_args`, L:23675), which item 10 (b) does not name and which needed no repair.
| program (A/) | a2 | c2 |
|---|---|---|
| p8/m1_min.c, C23, and p8/m1_min_cxx.cpp, C++20: `gr(&a[c ? 1 : 0], h1()) + gr(&b[0], (h2(), 1))`, `requires(owns_range(p, 2) && p[0] == 0)` | verified (its longer form p2/m1 also on the base) | exit 3, insufficient permission |
| p10/u1_R: `(h1(), gr(&a[c ? 1 : 0], 1)) + (b[2] = 1)` | verified | false `unsequenced` |
| p10/u3_R: `(h1(), gr(&a[c ? 1 : 0], 1)) + gr(&b[0], 1)` | verified | false `unsequenced` |
| p9/t2: `gn(&a[0], c ? 2 : 1, h1()) + gn(&b[0], 1, (h2(), 1))`, `requires(1 <= n && n <= 2)` | verified | false `precondition` |
| p10/u8_R: `gr(&a[h1() ? 1 : 0], 1) + gr(&b[0], (h2(), 1))` | verified | exit 3 |
| p4/o7: m1's operands exchanged | verified | exit 3 |
| p2/m5 (wrong program) | `precondition` | exit 3 |
| p10/u1_S, u1_W, u3_S (E6's own forms, right) | exit 3 | false `unsequenced` |
| p2/m3 (E6's own form, right) | exit 3 | exit 3, now for this reason |
Fails closed: an unassigned local is arbitrary, so a row holds only if it holds for every value (in a loop Silicon havocs it at the head); clause rows also have Silicon's own check behind them. Pair rows have no such check, so the order matters. Six wrong programs over pair rows (p12, two in a loop) all gave `unsequenced`.
The regeneration could not show it: A/order.py (a local read before its first assignment) finds 0 in the 19,975 files of S/c2/vpr; the tree has no such form.
Proposed repair (not tried): (1) drop the `bound_args` branch, so ranges and counts keep a2's text (the quantifier path at L:25578 binds its own bases); (2) where a formal was replaced, join the binding's set into the clause row's set; that set is already in the family, so by reading no chain breaks; (3) build the call's accesses over the values not replaced (pair rows carry no quantifier over them). Then add the programs above as tests and run A/order.py over the regeneration.

**B2. E5 replaces the right error of a structure pointer by a wrong one.** L:29568 and L:29547 (return), L:25447 (literal argument). A structure pointer already has its own row, `permission` "returns `q`, which may point outside the structures this function holds" (record 0065 item 11), so it never ended in exit 3 here. With an invariant that only orders the pointer (`p <= q && q <= p + n - 1`; the block is live):
- p8/s1 `return q;`, p8/s3 `return (struct K){q};`, p8/s4 `sinkk((struct K){q});`: a2 `permission`; c2 `lifetime` "uses `q` after the object it points to may have ended", which is false, and the `permission` error is gone.
- p/k2_n (no tie, returned): a2 gives both errors, c2 only `lifetime`. A plain pass (p8/s2, p/k1_n) is unchanged.
Fails closed; not in a2. An `expect: error permission` on such a line would flip; no tree test does (74 + 12 units, their report).
Repair: no `WF` where the pointee is a structure (per leaf for a literal). 86 of the 96 changed lines, in 76 of the 86 files, are over structure pointers, so the differential should shrink to about 10 files. If the orchestrator keeps it, item 10 (c) must say so.

## Should fix
**S1. The fallback `unbind_gapped_values` (L:25152) is reached by ordinary programs and leaves right ones in exit 3.** The report's "no program reaches that path" is only true of the tree and their probes. `int r = one() + gi(&v[c ? 1 : 0]);` reaches it (p/a1; p8/a1_cxx in C++20; p/a2 for an array of integers; p/a4 with two calls; p/a5 for a by-value structure leaf): the call takes the expression and ends in exit 3, "'not' cannot be used in patterns", as on a2. Safe: rows and call hold the same value. But item 10 (b) reads as if the form were repaired. `breaks_lend` was written for amounts, which read permissions; this value is a `Ref`. If it reads no field or permission, only an assignment to a variable it reads (a call's targets included) can change it. With that test these programs should verify. Otherwise state the limit in the record and pin it.

**S2. A structure with a function-pointer member is refused, and the record does not name it.** A/e2/257_member_fn.c: `struct K { int (*f)(struct B); int z; };`, `f` never used: verified on a2, now `unsupported_declaration` "a member that is of the type struct B (a structure of 257 scalar cells ...". The member is a function pointer, not of type `struct B`, and the record promises `unsupported_type` at a function's declaration. Fails closed. Name it in item 10 (a) and correct the text, or do not apply the limit there.

## Notes
- **N1 (E2, coverage).** Every by-value position that is supported goes through `signature_vtype`: parameter, result, `const` parameter, operator function, default argument, function type with and without a contract, table of functions, wrapped structure. Methods, constructors, conversions, lambdas, templates and base classes are refused earlier; a `pure` function's by-value structure too. None crashes at 257 or 3,000 cells.
- **N2.** At 3,000 cells a local's copy, assignment or zero literal still crashes (signal 11), on a2 too. Fails closed; not a by-value position.
- **N3.** The old quantifier binding (L:25578) has B1's defect on a2 as well: p6/q1 (`cerastes_forall` clause) reads its local early there (seen in the text; run on c2 only: exit 3). a2 also places p10/u8's clause row before the call whose result it reads. Both fail closed. B1's repair (2) could cover the first.
- **N4 (self-test).** `--help` and `-` are refused with status 2; nothing else to say.
- **N5.** The diff adds no inhale, assume or axiom. The must-verify and must-fail programs of E5 and E6 are still only in S/tests-c; invariant 2 needs them in tests/ with the commit.

## The five questions
1. E6: above. Also right: `ensures` over the parameter, `old`, a returned parameter, two conditionals, the same place twice (`permission` or `unsequenced`), out of range (`permission`). A condition that reads memory a sibling call changes is `unsequenced`.
2. E5: the operand is the value passed, and `WF` is what the callee's `requires` (L:41640) or the result (L:41705) demands, so no right program can be refused by it (by reading, and 8 right programs). `agg_wf_` cannot leak: it is set only where the expression itself is the literal. The error can be replaced: B2. Twelve more wrong forms (parameter, `const` copy, conditional copy, `r = q` as an argument, structure copies and members) give `lifetime`, none exit 3.
3. E2: N1, S2.
4. N4.
5. The 86 files: 96 changed lines, each `(v != null) ==> (LIVE)` to the form with `WF(v)` over the same `v` (own classifier, A/cls.py, 0 exceptions). All are of E5's kind; B2 is about 86 of these lines.

## Ran
Emission without Silicon here, on c2 and mostly a2 too. Silicon on the lane at 4 jobs: `audc-1`, `-3a2`, `-3c2`, `-4a2`, `-5a2`, `-5c2`, `-7c2`, `-8a2`, `-8c2`, `-9a2`, `-9c2`, `-10a2`, `-10c2`, `-11c2`, `-12c2` (S/lane-runs); three single runs here, one at a time. No run was killed by a limit.
Some probes were refused by the front end for my own errors in them (goto and `for` without a measure, two C++20 forms, later replaced).

## Not run, not determined
- The 86 units through Silicon, the self-test's cases and the native runs: taken from the reports, not repeated.
- C++20 only for m1 and a1; the other probes in C23. The base itself only for p2/m1; every other comparison is with a2.
- The merge with Part B, the lint (3L), mutants. The proposed repairs were not built.
