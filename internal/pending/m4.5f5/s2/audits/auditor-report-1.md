# Audit B report (M4.5f5 session 2): recursion, Part B
(saved by the orchestrator from the auditor's hand-back, in substance; auditor a3c205f81a2b1ebe1, Fable; probes in
/tmp/claude-1000/s/480463328446/scratchpad/auditb: sources, out/*.txt verdicts, out/*.vpr, q2/ Silicon runs)

SNAP 598acc65, frozen binaries in `.claude/worktrees/m4.5f5-audit`. No advisor call; nothing written in either
worktree; no process left.

## Verdict
**No blocking finding.** No program verifies wrongly; every non-descending recursion tried fails; the result's
instance never meets a parameter's; every vacuity marker is reported. Three should-fix items, four notes.

## Issues
1. **Should fix: the reader's measure rules look only at the first `decreases` clause** (encode.cpp:36683-36687,
   the `instance_measure` lambda in `settle_instance_measures`). A written instance measure AFTER an integer one
   (`CERASTES_DECREASES(n)` then `CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))`, probe
   `q3l_two_decreases_reversed.c`) skips every reader rule (not alone 36727, no cycle 36737, not held 36757, mixed
   cycle 36788) and is refused only by the backstop check.cpp:8112-8117, VIR wording, tag
   `cerastes-unsupported_expression`, no M8 home. The other order (`q3b_two_decreases.c`) gets the reader's
   `unsupported_annotation` with M8. Fail closed. Fix: test for any Instance clause in `decreases_`; pin both orders.
2. **Should fix: pins and twins missing or not reaching their rule at the freeze.**
   a. `negative/own_tree_reject_cycle_mixed_measures.c` stops in the front end (#3607 at L31); no committed test
      reaches the reader's mixed-cycle refusal (encode.cpp:36788); probes `q3d_mixed_int_helper.c`,
      `q3m_mutual_written_first.c` do. [Corrected after the snapshot by the test-mutator: now
      `unsupported_annotation @ L20`.]
   b. `own_tree_rec_mutual_mixed_spelling.c`, `negative/own_tree_rec_mutual_mixed_no_descend.c`: the same #3607.
      With `decreases` on both declarations the feature works (`q6b_vacuity2.c`, `q1h_mutual_written_no_descend.c`).
      [Corrected after the snapshot.]
   c. No pin for a function's "measure beside another component" (encode.cpp:9152 and 36727; "Not built", M8):
      candidates `q3a_beside_component.c`, `q3b`, `q3l`.
   d. No test pair for a written measure beside a second `requires` instance (accepted; invariant 2): `q1d_other_tree.c`
      is the twin; a positive is needed.
   e. Non-descending shapes that fail today but have no committed twin: the parameter assigned before the call
      (`q1b_assign_param.c`, `q1b2_assign_param_first.c`); `f(NULL)` when `t` is NULL (`q1a_null_self.c`,
      `q1a2_null_self_t.c`); a subtree grown in place and folded back (`q1c2_written_back.c`: the one shape where a
      measure keyed on the address alone would verify a recursion that never ends); a recursive call inside a loop
      (`q1f_loop_call.c`, `q1g_loop_self.c`).
3. **Should fix: record 0073 not amended** (invariant 6). Item 11 still ends "Any other argument or position is
   refused as today" while the rewriting is built for an initializer, an assignment to a local and a returned value;
   the refusal of a written instance measure on a function in no cycle is absent from "Not built"; a new limit should
   be listed and pinned: a borrowing call on a subtree before the recursive call on it reports `termination`
   (`q1i_borrow_then_recurse.c`: `tree_peek(t->left); f(t->left);`); the record names only "wrote and folded back".
   Fail closed; a user will meet it.
4. Note: lowering backstops without a self-test case of their own: the at-call arm lower.cpp:18047-18055; the two arms
   at 18516-18524 and 18535-18545 share one case (selftest_cases57.inc:489) whose text "a cycle never mixes kinds"
   both print; lower.cpp:18073-18079 ("which has no termination measure, reached lowering") has no case (predates
   Part B, now a barrier named under question 2); the comment at 18075 credits `check_program` with the
   missing-measure rule, which is the reader's (encode.cpp:36821).
5. Note: `link_store_of_call` peels only `Convert` (encode.cpp:30600-30604), `mark_alone` (check.cpp:2103) peels
   `Convert` and `ReportAt`: a call value under `ReportAt` would be stored nested and refused by check.cpp (fail
   closed); no C input found (`q5j_converted_store.c` refused earlier for `void *`).
6. Note: the first run's 23 failures are all expectation errors; no must-fail twin verified.
7. Note: a self-call only in dead code now verifies (`if (0) { f(t); }` gets the implied measure; `q3o_dead_only.c`,
   `q3n_dead_call.c`), `missing_decreases` before; correct for C; no existing test flipped.

## Answers
1. **Non-descending calls fail (reproduced):** one `termination` at the call each: `f(NULL)`/`f(t)` with `t` NULL
   (q1a, q1a2; c23, q1a also c++20); the parameter reassigned to a fresh or unknown tree (q1b, q1b2); a subtree grown
   in place and folded back (q1c2, both modes); a new node over the same children (q1c3); a node of the other tree,
   written measure, two instances (q1d); a mutual cycle with the tree at parameter index 1 (q1e); mutual, written plus
   implied (q1h); a call inside a loop (q1f, q1g). The unheld and consumed-subtree twins read as PASS. The measure is
   over the entry value: `decreases PL_tree__0(p_t__0)` on the Viper formal; the body works on the copy
   `v_t__0 := p_t__0` (q1b's Viper; lower.cpp:31325).
2. **The clause cannot be dropped silently (reproduced; not blocking):** on `own_tree_rec_dispose_self.c.c23.vpr`:
   as emitted, 1 termination error, lint clean; `decreases` deleted: VERIFIES, the lint flags "has no `decreases`
   clause"; replaced by an empty `decreases`: consistency error (with an integer measure elsewhere,
   `termination.failed` at the call), lint clean. Barriers: lowering has no drop path (lower.cpp:31291-31328); the
   cycle rule in check.cpp (8097-8175; the frozen self-test 1000 rejection cases, 0 problems); the internal error at a
   call into a cycle whose callee has no measure (lower.cpp:18073, unpinned: issue 4); the emitter's fallback (an
   empty `decreases`, refused by Silicon at every recursive call); the lint's rule that every method has a
   `decreases` line (scripts/lint_viper.py:16355-16364); the nine termination twins (`measure-dropped` 9 of 9 killed;
   one reproduced by hand).
3. **One kind of measure per cycle (reproduced):** mixed refused (q3d, q3m); beside another component or another
   `decreases` refused (q3a, q3b; q3l only via check.cpp: issue 1); a closure leaf only: `missing_decreases` (q3c); a
   user's predicate: `missing_decreases` or refused (q3i, q3j, q3k); a helper with no measure: `missing_decreases`
   (q3f); a guarded site refused (q3h); an integer measure beside a held instance keeps the integer check (q3e). No
   function outside a cycle gains a clause (q3g: an empty `decreases`; no existing Viper changed).
4. **Result key (reproduced):** `return t` with both instances owed fails the pair row (q4a, both modes); the caller
   cannot use `t` after handing it over (q4b); a dropped result leaks (q4d); the exemption is exact (q4e second tree
   leaks; q4f inner subtree returned leaks the node; q4h an `ensures` with no instance leaks); two result instances
   refused (q4g); a result beside a parameter at index 1 works, its twins fail (q4k); null result beside a held
   parameter, a result made in a loop: correct (q4l, q4m). Leak row `forperm x [PL(x)] :: x == null || x == res`
   per predicate (lower.cpp:22072-22140); keys by Kind (check.cpp:2335, lower.cpp:9876-9900, encode.cpp:8497).
5. **The rewriting's local (reproduced):** named by the C spelling, not in `cx_.vars`, unique by id; no evaluation
   order changes (effect-free loads before the call; the store's target a local whose address is not taken); `v`
   itself as an argument fails (q5a), `t->left = f(t)` fails (q5b); refused at the C line: a side effect in another
   argument (q5c), a `for` step (q5e), a comma operand (q5f), a holder's leaf (q5h), a non-link target (q5k), a struct
   initializer (q5m); two link arguments, no braces, two declarators verify and their twins fail (q5i, q5g, q5n); in a
   loop: no instance in the invariant -> refused (q5o); with one it verifies and the dropped twin fails at the back
   edge (q5p, q5q).
6. **Vacuity (reproduced):** 20 markers in q6_vacuity.c (both modes), 9 in q6b_vacuity2.c, more in q4k, q4l, q4m,
   q5g, q5i, q5n, q5p: every one reported, nothing else.
7. **No existing program changes (reproduced):** `diff -rq base/vpr b1/vpr`: only MANIFEST and .regen.lock differ;
   208 files new-only, none base-only; rejections: only F2's two pins removed (both modes), 11 new files added; the
   frozen self-test re-run: 4284 + 1000, 0 problems, byte-identical to b1/selftest, only 24 new files vs base; the
   binaries cmp-identical to b1/bin.

## Not determined
Whether the frozen binaries were built from exactly SNAP's source (no rebuild); whether Silicon keys the
predicate-instance measure as inferred (behaviour only: q1c2, q1c3, q1i fail; keeping q1c2 as a twin guards it);
whether a `ReportAt`-wrapped call can reach `link_store_of_call`; recursion over mutual node predicates (Part C).
