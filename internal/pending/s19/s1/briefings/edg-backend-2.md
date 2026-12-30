# edg-backend, briefing 2 (Part B's and Part C's encoder places; the inverse tool)

Read `$S/briefings/common.md`; record 0086 (`$W/internal/decisions/0086-*.md`) items 7, 8, 9, 10 (a), (e), "Existing Viper that changes"; `$S/q-encode-check-edits.md` (il-analyst-Q2's list for your places). Role `edg-backend`.
1. **In `$S/q-wt`** (il-analyst-Q2 writes `lower.cpp` and `selftest_cases120.inc` there): `encode.cpp` (`quantified_parameter_bare_and_indexed` and its use, `mark_forall_positions`, `forall_site_read`, the `pure` `requires` refusal) and `check.cpp` (8622 to
   8680, 9505 to 9532, the mirror of item 7). Tags and lines of the forms that stay refused do not change; their texts name M8 where they named M4.8.
2. **`$S/tools/unname.py`**, the inverse of Part A's rules (after `tools/unowned.py`, with `--test`): it gives a changed `.vpr` and its map back to the base's bytes and refuses every shape it does not know; it also works on a file that another row's rule changed (it touches only its own
   shapes). Start from the record's items and `$S/part-a-shapes.md`; the final copy goes to `internal/pending/s19/tools/`.
3. Part C's (a) in `signature_vtype` (784, beside the limit at 832) and `reject_array_value` (45295), and (e) in `src/viper/selftest.cpp`, in the main worktree after Commit 2, when I say so.
Then the proofs, as I call them.

**Added 2026-12-30 03:30Z, newer than the text above.** Role `edg-backend-2`, state `$S/edg-backend-2-state.md`, report `$S/edg-backend-2-report-1.md`; your predecessor's state is `$S/edg-backend-state.md` (lane, tools, proofs).
- `$S/q-encode-check-edits.md` is there (E1 to E5, C1 to C4), with `$S/q-encode-check-tested.patch` (E1, E2, C1 to C3, tested by il-analyst-Q2: apply those two files only). Build E3, E4, E5 and C4 on top, in `$S/q-wt`.
- **One more rule for E1 (question 2228):** a quantifier given a LAMBDA (`cerastes_forall([](const int i) { .. })`, the form that M7 lifts) on the left of `||` keeps today's refusal there, with today's tag, line and first words. Reason: `tests/run_contracts/forall_decides.cpp`
  L11 pins `cerastes-unsupported_annotation` for `forall(<lambda>) || g`, and no `expect:` line outside the plan's six flips may change. Decide it by the argument's form at the marking; the text may add that the lambda form is M7's.
- After your edits: `$S/q2/rej.py` (il-analyst-Q2's: 181 rejection files with a quantifier, no Silicon) shows only the six flips; the self-test in `$S/q-wt` shows exactly one problem, `fql_rej_in_do_once` (question 2227, with the owner: do not touch it).
- Then `tools/unname.py` against `$S/part-a-shapes.md`. il-analyst-C2 is still at Part A's code: read its regenerated tree only when it has handed back (I tell you).
- Remove what il-analyst-Q2 left when you no longer need it: worktree `$S/q2-test`, `$S/frozen/q2test`, the lane binary `q2a`.
