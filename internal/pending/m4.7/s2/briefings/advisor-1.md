# Advisor call 1 (M4.7 session 2): two questions before Audit A

Session: M4.7 session 2 (Part A, Commit 1). Kind of call: questions (a third, the checkpoint before Commit 1, follows
later in a call of its own). W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7, S = $W/build/m4.7/s2.
Plan: $W/.claude/plans/m4-7-function-pointers.md (§4 Parts A and X, §9, §10). Record: $W/internal/decisions/
0076-function-pointers.md (items 5, 7, 8). State log: $S/orchestrator-state.md. Handoff: $W/internal/handoff.md §3, §4.
Write your report to $S/advisor-report-1.md as well as handing it back.

## Q1. Item 8's first two bullets: in Commit 1 or in Commit 2? (soundness; does not block the agents now, blocks Audit A)

**Unsound if built as the plan splits it, for as long as Commit 1 stands alone.** Facts:
- The plan puts item 8 whole into Part X (Commit 2, session 3). Without it `fnptr_ext_<k>` carries no `static` local's
  atom, so an exported function with a `static` local that calls through a pointer and then checks the local verifies
  wrongly (S62 (a)'s `a_target`: `$W/internal/pending/m4.7/s1/il-analyst-s62-report-1.md`, "The advisor's program").
  Commit 1 is a commit on the branch `m4.7`, unpushed; `main` does not get it before Merge M.
- The encoder has the mechanism already: `atom_edges_` beside `edges_`, and `fn_rows_`, the extra rows of the two
  synthesized functions in `add_static_local_atoms`, "as a set (Part X adds to both)" (`$W/internal/encoding.md`,
  "Function pointers", last bullet; `$W/src/backend/encode.cpp`, section "function pointers").
- The lint rule "the trusted method's contract is the dispatcher's without `fp != NULL`, clause for clause" (item 5) refuses
  today's emission: the dispatcher carries its implementers' `static` atoms and the trusted method does not
  (`$S/lint-owner-state.md`, "Open (emitter)"). With item 8's rule the two are equal by construction (every implementer is
  an escaped function).
- In Part A a pointer cannot leave the unit through a declared-only function, a global or a member: all refused.

Options:
- (a) **Build item 8's first two bullets in Part A:** the escaped functions ((a) every converted function, (b) every
  function with a verified body and no internal linkage, `main` apart) and their `static` locals' atoms on
  `fnptr_ext_<k>`, the dispatcher and every caller through K. Part X keeps the declared-only functions (question 717's
  half, which changes an existing test's Viper), a function pointer in a declared-only signature, their tests and Audit X.
  The advisor's program and its `static` twin enter Part A's tests; Audit A covers the rule. Cost: small (the
  mechanism is there); a deviation from the plan's split, no change of the record.
- (b) As the plan splits it: Commit 1 verifies the wrong program until Commit 2; the commit message, the handoff and the
  page would have to say so; the lint's rule would need an exception that Part X removes again.
- (c) An interim refusal in Part A: a unit that calls through a pointer and has an escaped function that reaches a `static`
  local is refused. Fail closed, but it flips tests of the row itself (`fnptr_impl_implicit_atoms*`).
**Recommended: (a).**

## Q2. After Commit 1, does this session go on to Part X? (no soundness content; does not block)

- Session time so far: 45 minutes (start 00:57Z); Part A's code and tests are written and the first programs run end to end.
  The estimate for Commit 1 with Audit A is about 04:30Z, hour 3.5.
- The plan §10 gives session 2 "Commit 1" and session 3 "Commit 2; the series merged …; Commit 3"; §0: "A part not started
  by hour 10 opens the next session"; `.claude/agents/orchestrator.md`, "Stopping": close at the first split point after
  about 10 hours or after a compaction of the context. In session 1 you settled "closing here, not starting Part A".
- Options: (a) go on to Part X in this session if Commit 1 has landed by about hour 6 and my context has not been
  compacted, the full check once after it; the fork lane's end and Part E stay session 3's. (b) Close at Commit 1.
**Recommended: (a)**: it closes question 717 (a wrong verification that exists today) a session earlier, and the owner's
memory notes ask for sessions sized by context health.
