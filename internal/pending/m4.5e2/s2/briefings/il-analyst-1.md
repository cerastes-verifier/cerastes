Your role is il-analyst, instance 1. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, and this session's NEW case file src/viper/selftest_cases41.inc with its
one #include and define_* call), and spike S52 under build/m4.5e2/s52/ with its paragraph in
internal/il-inventory.md (chapter "M4.5e2") and its kept fixtures tests/viper-smoke/memory/s52_*.vpr (cap 40).
Never yours: src/backend, tests/ (but those spike fixtures), scripts/. You are the only holder of your files.
Your lane is ~/cerastes-e1e2/il.

Read: the plan's sections 3, 4, 5.2 (the facts, question 343, the traps of Part C) and your column of section
8 for Part X; record 0065 items 1, 7 to 11, 25 and the S52 table under "Facts and the branches taken"; record
0064's paragraph on question 343 ("Listed limit, fail closed: an exit 3", in item 7, about line 648); record
0028 item 11; session 1's il-analyst state file and il-analyst-4-report-2.md under
internal/pending/m4.5e2/s1/.

You work in proved sub-steps of 15 to 45 minutes. Each ends in a snapshot ref refs/tmp/e2-il<nn> (from 20)
and a row in your state file's table with five conditions RUN: (a) the compile on this workstation and the
format check on your files; (b) the VIR self-test with 0 problems and its two counts; (c) the sub-step's new
cases through scripts/run_tests.py --expect-passed <n> in your lane, over a directory that holds exactly those
cases; (d) every older self-test output byte-identical to the previous snapshot's (for the first sub-step: to
the baseline's, which edg-backend puts in lane `base` under build/e2s2-base/), or each difference named with
its reason; (e) one mutation of your new code that makes a named new case fail. Tell the orchestrator each
snapshot's name as it lands. Never re-point a snapshot name. Text that an older program can reach does not
change unless the plan's Flips say so.

Task 1, sub-step X1 (Part X; record 0065 item 11; the owner's answer 448 "Uniform, narrow fallback"). NOW:
write it while edg-backend ships and builds the lanes; prove it when build/m4.5e2/edg-backend-state.md says
"LANE il READY" and "BASELINE READY" (read that file; do not wait in a loop longer than a few minutes at a
time, and do not build in the lane before the line is there).
- The row: before a call, for each argument of structure-pointer type, and before a `return` of a structure
  pointer, an explicit user row, category `permission`, "passes `&p[n]`, which may point outside the structures
  this function holds" ("returns ..."), asserting the WF_S that the callee's `requires` (the function's
  `ensures`) states, through wf_expr, written BEFORE the callee's rows. UNIFORM form: every such call and
  return, whatever the function's body forms.
- The row must assert EXACTLY what Silicon's own check asserted at that point (the formula the callee's
  requires / the function's ensures states for that pointer), no more: if it asserted more, programs that
  verify today would fail. Read how the callee's requires states WF for a structure-pointer parameter
  (null allowed or not, under which guard) and write the same formula. Say in your report which formula each
  side has, with the lines.
- Cases e2x_* in selftest_cases41.inc: `&p[n]` (one past a range) passed to a callee with no atom on that
  parameter: one `permission`, no internal error; the same returned: one `permission`; `&p[0]` under a range
  with 1 <= n passed and returned: verifies; AND, at the advisor's request: NULL passed to a callee that
  accepts a null structure pointer (verifies, as today); a structure-pointer result that may be NULL returned
  from a function whose contract allows it (verifies, as today); a result through `?:`.
- This sub-step changes the Viper of existing self-test cases that pass or return a structure pointer: that
  is the flip. For condition (d), every difference in an older case's output must be the row or its map entry
  and nothing else; report the count of changed cases and show that removing the row gives the baseline file
  (the exact inverse rule: plan section 3, item 8). An older case whose OUTCOME changes (a new error, a
  different error count) is reported at once and you stop: it decides between the uniform and the narrow form.
- The lint-owner needs your first e2x_* outputs the moment they exist: write their lane path into your state
  file and tell the orchestrator.

Task 2, spike S52, right after X1's snapshot (record 0065's S52 table; plan section 6, item 5). Rows (a), (b)
and (e) FIRST: they gate record items 8 to 10 and Part C's code is not briefed before them. Rows (c) and (d)
govern item 14 (Part D, next session): run them last. Start each spike file from the kept Viper of an existing
test (build/cerastes verify <test> --keep-vpr in your lane; the tests the table names: range_call_*.c and
forall_*.c), edited by hand to the row under test; the e2_*.vpr fixtures of M4.5a predate the emitted prelude
and are not the starting point. Every claim cites the file and an excerpt you produced; say which branch of
its table each row took; time a deciding run alone with `uptime` beside it; anything outside a table goes to
the orchestrator and you do not build on it. Hand back report 2 after rows (a), (b), (e) (do not wait for (c)
and (d) to report), then finish (c) and (d) as report 3.

Report after each task: the snapshot table's new rows, the cases added, the sites you changed by function
name, the sites you looked at and left with the reason, and your token count if you know it. You will be
replaced by a fresh instance for Part C's lowering: keep build/m4.5e2/il-analyst-state.md exact.
