# mutator-land, report 1 (M4.5e3 session 4): Commit 5's tests (F3)

S = W/build/m4.5e3/s4. Final run `S/mutator-land/run6` on the build of snapshot f3 (frozen copy), -j 3, both modes: **56 passed, 0 failed, 0 skipped**, native-ok
clang 10 GCC 10. `--check-headers` 15700 ok; `check_doc_examples.py` 0 problems (the page includes forall_global_error.c). No count pin of test_run_tests.py
changes (no edit). No must-fail verified. Counsel: 0 calls.

## ACT ON THIS
**Snapshot f3 (a579ef1a23) holds an old `tests/memory/negative/forall_global_contract_arrow.c` that FAILS on f3's own build.** edg-backend's encoder gained the
`p->x` refusal after my first run: `unsupported_annotation` at L21 (the site, the `*a` text), no longer check.cpp's `unsupported_expression` at L15. The file in W is
corrected; at 15:07Z it is the only test that differs between f3 and W (the other differences: annotations.adoc, lint_viper.py, not mine). Commit 5 needs W's file.

## Files (all in W, `git add -N`)
- tests/memory/: forall_global_contract.c, forall_global_contract_struct.c, pure_global_contract.c, pure_global_quantified.c
- doc/modules/ROOT/examples/memory/: forall_global.c, forall_global_error.c (division-by-zero L13)
- **Must-fail `error` files (mutation lane), tests/memory/negative/:** forall_global_contract_facts_wrong.c, forall_global_contract_struct_wrong.c,
  forall_global_contract_wrong.c, forall_global_contract_main.c, pure_global_contract_wrong.c, pure_global_quantified_wrong.c. (Commit 4's owed
  forall_list_steps.c and negative/forall_list_steps_wrong.c are also new in the tree.)
- Reject pins: forall_global_contract_reject.c (7 rows), forall_global_contract_arrow.c (1), pure_global_quantified_reject.c (2)
- F-2: global_array_reject_expressions.c, rows of L52 and L57 replaced by comment lines; its Pins text says so.

## Gaps closed
Two globals of one type (division, quantified ensures, call); formal 0 beside a global; `main` over a global (permission, quantifier and application); a
function-pointer contract type; `p->x` over a global struct array (refused); `v[r].x` (positive, twin); the pointer's own value `a != nullptr` (positive) and
`a == nullptr || ..` (twin: the global is not read as null); item 10: callee reading `*a` and `pick(g, 0)` refused; x_appqrow is
pure_global_quantified_wrong.c (`no_fact_ensures`, `no_fact_requires`).

## Corrections after a first run (none weakens a claim)
1. pure_global_contract.c and twin: `[[maybe_unused]] int n` (native-ok failed on the unused parameter).
2. facts_wrong `other_global_ensures`: postcondition L61 -> L63 (reported at the closing brace; my mark was wrong).
3. arrow pin: unsupported_expression L15 -> unsupported_annotation L21 (above).
4. pure_global_quantified_reject.c: the `a[r]` pin (`at_callee`) taken out before any commit, because the ruling of 14:50Z lifts it at Commit 6 (it would have
   become a change of an `expect:` line). Commit 5 therefore has no pin of that refusal.

## For the record's wording
Item 10's "passes the parameter bare (no `a + 1`)": no `pure` function can write `a + 1` or `&a[1]` in its `requires` at all (0065 item 1 refuses it at the
callee), so that half of the refusal cannot be reached from source and has no pin.

## Times (wall, per run)
Unloaded at most 23 s; in run6 at most 30 s; at load ~100 at most 45 s. None over 60 s, nothing for tests/long/.

## A deviation
run5 (two rejected files, no prover, -j 2) started while the F2 worktree's run_tests.py was running: my check printed it and did not gate on it.

## Commit 6
Read only; notes for whoever lands it: S/mutator-land/f2-notes.md (second_element's framing, the `a[r]` pair, the missing pins, the stage rule).

---

# Report 2 (appended; audit G's should-fix 2): the forms no C test held

Run `S/mutator-land/run9` on `S/frozen/f3` (env `S/mutator-land/frozen-f3/env.sh`), both modes: **14 passed, 0 failed**, native-ok clang 2 GCC 2; at most 34 s per run.
`--check-headers` and `check_doc_examples.py` green (see state). No must-fail verified. Counsel: 0 calls.

- New `tests/memory/forall_global_contract_forms.c` (positive): a lemma over `g` (quantifier and application) and its caller; a function without a body over `g` and its
  caller; a function behind two weaker function-pointer types (l1.c, x1.c, r3.c's right halves).
- New `tests/memory/negative/forall_global_contract_forms_wrong.c` (**for the mutation lane**): 8 rows: the lemma's postcondition, the unproved lemma call, two bodiless
  functions (`precondition` and `permission` from f__wf), their two callers (`check`), `function-type:precondition`, `function-type:postcondition`. All 8 at the
  pre-registered lines.
- `forall_global_contract_reject.c` (pins, now 10 rows): added a parameter the callee uses as a value only (gt.c), a getter at `g`, and `CERASTES_KEEPS`.
- **What `CERASTES_KEEPS` with a global argument does:** refused, `unsupported_annotation` at the clause, "a call of a `pure` function that is no getter, or a
  `cerastes_forall`, in `CERASTES_KEEPS` (record 0077 item 11: M8)", in the `when` and in the `then` position (only `when` is pinned). The rule is 0077's and is about
  any quantifier there, not about the global: `CERASTES_KEEPS()` beside the same loop lowers. Record 0082 item 6's sentence holds; it is 0077 that enforces it.
  (A global atom cannot stand beside the walk's instance, 0069 item 4, and a loop invariant takes no atom on a global: so no `reads(g)` in the pin.)
- Audit G's finding 1 (the arrow pin) is as reported in report 1: take W's file.
- Changes after a first run: in the positive, `head_of(g, 4) <= 1000000 + g[0]` overflowed (my fault) and became `>= 0`; the two `function-type` rows took the
  `:<row category>` the header grammar requires. No expected category or line of a claim changed.
