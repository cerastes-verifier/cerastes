# Re-read of the Audit CL fixes (snapshot cba70b5d over e2963ad4) — saved by the orchestrator (condensed)

**No blocking finding.** ~24 of 30 min; /tmp/claude-1000/rereadCL/; nothing edited. Worktree scripts byte-identical to
the snapshot.
1. **B1 closed:** r08, r10 refused (the token row of a predicate loop's back edge has the exemption `false`); s01 (0
   token, 0 list rows), s02 (0 list rows), s03 (list-row exemption) refused; list_return_in_loop.vpr and
   list_loop_handover.vpr clean; t02, t04, r07 still clean (S9 (A)). Silicon: r08 fails at `x == null`, r10 verifies.
2. **S1 docstrings match the code** (mine, body_local_of, loop_has_fold, is_predicate_loop, return_tail_reaches_end);
   record 0071 item 14 in the worktree states the rule as built. 3. **N2 done** (test_lint_viper.py:25515 asserts D1,
   D5, D12). 4. **Fixtures:** four maps differ only in the message column; no .vpr changed; every fixture regenerates
   byte-identically from c3/bin. 5. **Hand restoration clean:** 4 hunks (+34/-23); AST: 845 top-level nodes before and
   after, same names, same order; only the module docstring, loop_has_fold, is_predicate_loop's call and
   lint_list_loops' docstring changed; ListLoopTests: 3 edited, 4 added, none removed.
- **Attacks on the return-tail exemption** (a3, a4, a5/a5b, a6, a7 refused; a3b, a8 clean and harmless; rl1, rl2 lint
  clean, Silicon reports the leak; a2 = r07 decorated, S9 (A)): the scan is straight-line to an unconditional
  `goto l_end`, so a path that runs the fold always leaves the loop.
- **SF1.** The lint refuses the encoder's own output for a block site handed over inside a loop
  (lint_viper.py:6926-6929; predates the fix): e6_site_handover_in_loop.c (a loop mallocs a `struct stack`, `head =
  NULL`, calls `stack_dispose(s)`): c3 verifies it with a predicate loop's rows; e6c_leak.c reports the leak; the lint
  refuses the fold on demand over the loaded leaf (.vpr:189). Fail closed; no corpus test has the shape. Decide:
  admit (record item 8) or refuse in the reader (invariant 3); either needs a fixture and tests.
- **SF2.** No program under tests/ exercises B1's trigger (none of 187 corpus loops with a fold on demand changes
  classification): add c1_consume_null.c and a must-fail twin; e3_nested_handover.c, e4_handover_then_return.c ready.
- **N3.** Residual for M4.5f5: the call trigger was not added; once a result can hold a list instance (M4.5f5),
  `m = make(); consume(m);` has a no-op fold on demand and deleting it makes the loop ordinary for the lint: add the
  call trigger then. **N4.** No false refusal from the fix (151 reachable files clean). **N5.** No map rule lost.
  **N6.** Docstring nits (module :261-262; is_predicate_loop :6514-6515; section comment :6399-6402; encoding.md has no
  statement of the lint's loop rule). **N7.** list_loop_alloc.c:2 provenance names the 02:15Z build. **N8.**
  `WHILE_WORD_RE` bound twice (:337, :6295; predates; the second wins). **N9.** Stray s2/s4 .vpr(.map) at the worktree
  root (removed by the orchestrator: an agent's probe output of Audit C's s2.c/s4.c). **N10.** D1/D5/D12 asserted twice.
- Reproduced: test_lint_viper 1933 OK; ListLoopTests 19; lint_mutate 59; viper_tokens 110/1 skipped; teeth vs a control.
