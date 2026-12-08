# M4.5f4 session 2 (2026-12-08): details behind the status entry

**Audits** (`audits/`; each saved by the orchestrator from the auditor's hand-back: B-1 verbatim in substance, the rest
CONDENSED; the full probes were under /tmp and are deleted at the close unless kept below):
- `auditor-report-B-1.md` (Part B, 90 min): no blocking; SF1-SF5, N1-N4; the inserted unfold's guard mutated by hand.
- `auditor-report-BL-1.md` (Part B lint, 45 min): no blocking; SF1 (list forms in a `while` admitted through 0070's
  loop rules; closed in Part C's lint), N1-N5.
- `auditor-report-C-1.md` (Part C, 120 min): no blocking; SF1 (the vlibc spelling read as the list), SF2, N1-N5.
- `auditor-report-C-2.md` (re-read of the Audit C fixes): no blocking; SF-A (pins), N-a-N-f.
- `auditor-report-CL-1.md` (Part C lint): **B1 blocking** (a lint admission: a hand-over-only loop fell to the
  ordinary-loop rules); S1, N1-N5.
- `auditor-report-CL-2.md` (re-read of the CL fixes): no blocking; B1 closed; SF1 (D7's form), SF2 (tests).
- `auditor-report-D7.md` (re-read of D7's refusal): no blocking; SF1, SF2 (tests), N3-N5.
Seven rounds; one blocking finding (CL B1), fixed and closed.

**Agents' reports and state files:** `build/m4.5f4/s2/` (kept for session 3): edg-backend-report-1/2, il-analyst-report-1,
test-mutator-report-1..3, lint-owner-report-1/2 (Part B); test-mutator-bfix-report-1/2; edg-backend-c-report-1/2,
il-analyst-c-report-1, test-mutator-c-report-1 (design); edg-backend-c2-report-1, il-analyst-c2-report-1/2,
test-mutator-c2-report-1..3, lint-owner-c2-report-1 (Part C); edg-backend-cfix, il-analyst-cfix, test-mutator-cfix
(Audit C fixes); lint-owner-clfix, il-analyst-clfix2, test-mutator-clfix2 (CL fixes and D7); the orchestrator's state
log `orchestrator-state.md`; the briefings in `briefings/`.

**First-run corrections of new tests** (question 160; each named with its run output in its report): Part B
test-mutator-report-2 (13 tests: leak lines at the closing brace, `&n->value`'s null-dereference, `cerastes_live`,
loop pins needing a measure, `stack_take`, #550 warnings), test-mutator-bfix-report-1 (int member, self_comparison,
#550); Part C test-mutator-c2-report-2/3 (back_edge_not_held + termination, nested_alloc_value_unset uninitialized,
limit_loop_two_empty + back-edge pair row, entry_open_drop_rest leak line, return_open_leak L42),
test-mutator-cfix-report-1 (continue leak line: attributes and keyword on one line; the vlibc invariant pin's measure),
test-mutator-clfix2-report-1/2 (handover_null_unheld rewritten for the holders rule; #550).

**Mutation evidence:** every new must-fail test went through `viper_mutate.py --new-vs` (Part B: 0 new unkilled groups;
bfix: 0; Part C: 1 new group, the `ensures` range's lower bound, closed by
`negative/own_list_loop_return_after_ordinary_post_low.c`; cfix: 0; clfix2: 0). Not mutable by the tool: the inserted
unfold's guard and the fold on demand's `perm(P(a)) < write` guard (`if` conditions); Audit B mutated the first by hand
(no must-fail method came to verify).

**Proofs:** the base `build/m4.5f4/s2/base` (session 1's tip), then `b3` (Commit 2's tree), `c3`/`c4` (Part C's).
