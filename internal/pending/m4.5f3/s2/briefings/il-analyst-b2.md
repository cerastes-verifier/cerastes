# il-analyst #2 (a fresh instance), M4.5f3 session 2: Part B's fixes after the first run

Read first: `build/m4.5f3/s2/briefings/common.md` (rules; **your share: 3 verifier runs**); your predecessor's briefing
`build/m4.5f3/s2/briefings/il-analyst-b.md`, its state `build/m4.5f3/s2/il-analyst-state.md` (take it over and keep
it) and its reports `build/m4.5f3/s2/il-analyst-report-1.md` and `-2.md` (what Part B's lowering is, where it lives);
record 0074 item 10 as amended today (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`: the back edge's leak
rows); the first run's report `build/m4.5f3/s2/test-mutator-report-3.md` (§A and §B) and its raw output
`build/m4.5f3/s2/test-mutator/run1.out`. Your reports continue the numbering: `il-analyst-report-3.md`. Files: `src/vir`,
`src/viper` (one holder of `lower.cpp`), as before; `scripts/format.sh --check` at the end.

**The build `b1` is frozen and under audit (Audit B reads the snapshot `refs/tmp/f3-b1`); fix in the live tree, build
with flock when ready, and do not run `run_tests.py` yourself (the test-mutator's runs are scheduled by the
orchestrator).**

1. **(A) Item 10's back-edge leak rows** (a tool finding, a false `leak`; a STOP for the F3 file
   `tests/memory/negative/pred_loop_pair_back_edge.c`, whose outcome must come back to exactly `permission @ L76`):
   for exactly the counted pair (two instances `P(a)`, `P(b)` of one nullable user predicate in one loop invariant),
   each instance's back-edge leak row becomes `perm(P(x)) <= ((a == b) ? (2 * write) : write)` (record item 10, as
   amended), with `perm_twice`; every other leak row byte for byte as before. Find every place the bound is written
   (the back edge; the loop's exit, if a leak row there bounds an instance of the invariant; the entry, if any) and
   say which you changed and why; a row you are unsure of is a question in your report, not a change. Expected after
   the fix (the test-mutator's run decides): `tests/memory/pred_seq_pair_two_nulls.c` verified,
   `negative/pred_seq_pair_check_after_loop.c` one `check @ L65`, `negative/pred_loop_pair_back_edge.c` one
   `permission @ L76`, both modes. A self-test case for the row (positive and its twin: a third null instance carried,
   `leak`).
2. **(B) The nine self-test case defects** of report 3 §B: the six `seqb_pair_*` cases (their getter over a nullable
   predicate reads a cell that its `__wf` cannot frame: write the getter as the integer ones over a nullable
   predicate are written, or say why the lowering is wrong instead); `seqb_len_measure_function_not_descending_fails`
   (the refold before the recursive call, so that the termination row is the one that fails);
   `seqb_loop_invariant_false_at_entry_fails` (one error only); `seqb_stack_reverse_swapped_invariant_fails` (its
   expectation is `invariant-preserved`, as the C twin's: the swapped invariant holds at entry). A new case's
   expectation may be corrected after its first run with the reason written beside it (question 160); say which.
3. **Proof** (no Silicon of yours): the VIR self-test against `build/m4.5f3/s2/base/selftest` (old outputs identical),
   `regen_vpr.py` + `vprdiff.py` against `build/m4.5f3/s2/base/vpr` (only F3's files differ), `format.sh --check`.
   Then hand back with report 3; the orchestrator freezes `b2` and schedules the run.
