# mutator-land, report 3 (M4.5e3 session 4): Commit 6's tests (F2), in X = S/f2-wt

Final pass `S/mutator-land/runx1/final.log` on X's binary at LOWERING F2 READY (frozen copy `S/mutator-land/frozen-x`), both modes, -j 3: **66 passed, 0 failed, 0 skipped**,
native-ok clang 12 GCC 12. `--check-headers` in X 15719 ok. `check_doc_examples.py` in X: 3 orphans (forall_global_error.c, forall_member.c, forall_member_error.c),
the includes are yours (S/orch/doc-f2.py). No must-fail verified. Counsel: 0 calls. X's tests = W's (checked with diff -r at the end) plus the files below.
edg-backend's split of the refusal text (text only) is after this binary.

## Files (X)
- Positives: tests/memory/forall_member_code.c, forall_member_contract.c, pure_member_contract.c, pure_member_global.c, pure_member_quantified.c;
  doc/modules/ROOT/examples/memory/forall_member.c (tags `source`, `check`), forall_member_error.c (tag `bad`, invariant-preserved L22).
- **Must-fail `error` files for the mutation lane**, tests/memory/negative/: forall_member_code_wrong.c, forall_member_contract_wrong.c, forall_member_facts_wrong.c,
  forall_member_range_limit.c, forall_member_heap_loop.c, pure_member_contract_wrong.c, pure_member_global_wrong.c, pure_member_quantified_wrong.c.
- Reject pins (no Viper): forall_member_reject.c, forall_member_reject_forms.c, forall_member_reject_old.c.
- F-3: forall_reject_member_array_code.c deleted (X only); struct_array_reject_annotations.c loses L62 only (L75 stays: your ruling), comment in its place.

## mutator-ts's faults as programs
x_formal `formal_beside_member`; x_twostruct `two_pointers`; x_p1a `second_element`; x_celld `len_keeps_no_value`; x_c_mm `next_element`; x_appkeep
`application_keeps_nothing` (all in forall_member_facts_wrong.c, each `division-by-zero`); x_appqrow `no_fact_ensures`, `no_fact_requires` (pure_member_quantified_wrong.c).
**Not written, because I found no source form that reaches them:** x_range_d (a range over structures frames no quantified member array, and the cell atom that does
cannot stand beside a range of the same pointer; forall_member_range_limit.c pins that the range gives nothing) and x_c_mf (a contract cannot say that a formal `int *`
lies in the structure's block; `formal_beside_member` covers only the unconditional form). If the mutation lane finds those rows dropped without notice, this is why.

## Item 10, limits, the rest
`smallest` (a callee clause with a[0] and a[n - 1] at a member, verified) and `unsorted` (precondition). The limit pin (`p->val` under reads_range), the heap loop pin,
`static` local structure in code (accepted, `of_static_local`), by-value parameter (in forall_member_reject.c), getter, KEEPS, do-once, fnptr contract type, `(int *)`,
`const` member, `cerastes_old(a[k])` in a loop invariant: pinned. KEEPS at a member is refused by the member gate, not by 0077's text (at a global it is 0077's).

## Corrections after a first run, each with its reason
1. three positives (and two twins): `[[maybe_unused]]` on `first`'s unused `n` (native-ok).
2. forall_member_code_wrong.c: the predicted `permission @ L89` retired: over a named array the loop's framing row stands behind the bound row, so past the end only `out-of-bounds`.
3. forall_member_contract_wrong.c, pure_member_contract_wrong.c: `(void)t;` blanked in four functions with no atom on `*t` (each drew `lifetime`: a fault of the draft).
4. forall_member_reject_forms.c: the `const` member row is `unsupported_declaration` at the member (0063 item 2 comes first); the do-once function reads `s` (a warning).
5. forall_member_reject_old.c: `unsupported_expression @ L16` (the entry-value rule, at the read), not an annotation refusal at the invariant.
6. pure_member_quantified_wrong.c `unsorted` and reject_forms `at_check` (before a run, on a lowering probe): a callee clause reading `a[0]` is refused in a `check`
   (an unindexed read in a check, question 259), so `unsorted` is a contract and the check form is a pin.
Reworked before any run: `second_element` (a range frames nothing for `p->val`: now `reads(*p)`, `q == p`, `reads_range(q + 1, 1)`); `any_at`'s self-comparison.

## Times
In the final pass (load 50 to 75) at most 54 s; forall_member_code.c alone at load 43: 17 s. At load ~100 one run took 66 s. Nothing for tests/long/.

## Older, fail closed (il-analyst-v2's report, not pinned by me)
A pure callee with a quantified `requires` reading a[0] or *a applied in a `check`: exit 3 on the base for a named local array. At a member argument it is refused (above).
