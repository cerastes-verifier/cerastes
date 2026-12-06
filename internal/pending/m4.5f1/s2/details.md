# M4.5f1 session 2 (2026-12-05/06): details behind the status entry

The orchestrator's state log (`build/m4.5f1/s2/orchestrator-state.md`, scratch) is the source of every line here.

## Commits (branch `m4.5f1`, local; not pushed)
| Commit | What | Proof | Audit |
|---|---|---|---|
| 2 `302540e9` | Part B: getters (`pg_` functions, their definition checks, applications in contracts with the guard and the framing rows, `f__wf` ghosts), the direct form (one synthesized getter per distinct form), `cerastes_old_value`; `<cerastes.h>`'s two macros and the protected names; C1 (the `typeof` copy); the lint's `pg_` rules and `unfolding` in the token allow-list; record 0069 items 8 to 12 as built; 11 + 73 tests, 4 protected-name tests | regeneration 8512 written, the 8390 existing `.vpr`/`.map` byte-identical to the baseline; `rejections.py --base`: added entries only; VIR self-test 4197 + 827, 0 problems, 4179 identical; both lint commands 0 refused; lint tests 1797/59/110/12; driver self-test 197; format clean; run_tests 286 passed, 0 failed; viper_mutate 331 mutants, 8 new unkilled groups explained | B, BL, Br, Br2, Br3 |
| 3 `35aeaa50` | `tests/memory/verifast/cell.c` and 7 twins; 13 doc examples; the five pages | the same run; `build_docs.sh` and `check_doc_examples.py --html`: clean | C |

## Deviations
- D1 C1's first wording ("typedef layers") narrowed as built (a named typedef stops the search); later the whole rule
  narrowed in four more rounds (D10).
- D2 the guard `G` sees only the instances written before the application (Viper's inhale order): a pinned false alarm.
- D3 new homes (fail closed, pinned): a direct form over the result or whose value names a call, a variable or another
  pointer parameter (M8); a getter value under a conversion other than a plain cast (M4.5f2); a getter's instance
  argument that is not a parameter or the result (M8); a getter value that applies any function (M4.5f2).
- D4 an audit of the lint's `pg_` rules (BL) the plan did not list (the handoff's lesson from session 1's A12).
- D5 test gaps accepted: no `cerastes_old_value` twin with the instance only in the `ensures` (it cannot fail for one
  reason); no `-D` test of a protected name or of C1's `-D` route (the harness passes no `-D`).
- D6 a getter's `ensures` refused (M4.5f2, audit B's S2); a direct form's value naming a value parameter refused (M8,
  audit B's N3).
- D7 the accepted Silicon warning not widened to getters although audit B's trace extends (no consumer; M4.5f2).
- D8 audit BL's issue 5 (the widened predicate-body rule admitted unknown leaf types) narrowed without a re-read.
- D9 the session clock counted in working time after the OOM outage (23:20Z to 04:47Z).
- D10 C1 took four audit reads (B, Br, Br2, Br3) and a fifth, unaudited change (a narrowing: it only adds a stopping
  condition, checked against the diff), proved by the probes and the must-verify files; its one listed limit is
  question 549.

## Expectation corrections (question 160)
First run (`run1`): 227 passed, 16 failed (8 tests); corrections, each a new test (the test-mutator's report 5 lists
file, old line, new line and reason): extra real errors added or the twin restructured to fail once
(`pred_get_framing_instance_consumed_default.c` +1 `permission` at the `ensures`; `pred_get_inc_boundary_overflow.c` +1
`overflow` at the `ensures`; `pred_get_framing_other_pointer_default.c` and `pred_get_framing_old_value_no_instance.c`
reshaped so only the framing rows fail; the callee-with-a-wrong-contract twins' extra caller `check`); the loaded-read
pin's tag (`unsupported_expression`, decision 0041 item 12); a doc example's tag; `pred_get_old_value_bool.c` gained
its keep clause (a test bug, not an expectation); `pred_get_false_alarm_guarded_application.c` lost a `lifetime` line
that came from the probe's own `(void)c2;`. The final run needed none.

## Measured
- The start-up reading (before the first agent): about 172 KB: the plan 40 KB, the handoff 12 KB, record 0069 31 KB,
  record 0062 items 6 to 11 22 KB, `internal/notes/m4.5f1.md` 4 KB (104 KB the plan's list), and the orchestrator's
  own orientation: session 1's state log tail 18 KB and briefings 13 KB, P87's rows 21 KB, the traps 6 KB, session 1's
  details 7 KB. Over the 120 KB guideline of `plan.md`.
- Advisor calls: two (before the briefings; before the close).

## Audits (all Fable at `xhigh`, fresh instances)
B (90 min, interrupted by the OOM 25 minutes in, resumed: clean; S1 to S4 taken; the warning's trace: extends), BL (the
lint: no blocking route under the stop rule), Br (clean but C1's residual Br-1), C (clean; its notes taken), Br2 (C1:
two narrower routes), Br3 (C1: the position test forgeable through `decltype`). Reports `build/m4.5f1/s2/auditor-report-*.md`.

## Test runs (the plan's budget, plus the audits' probes)
The baseline; the header step's proof; the regenerations and `rejections.py --base` at each step (t1 to t11); the VIR
self-test at B1, B2, B3, S3; the lint's four test files and both lint commands (reports 4, 5, 9); the new tests through
`run_tests.py`: run1 to run3 (before the OOM), run4/run5 (after audit B's fixes), run6 (final: 286 passed, 0 failed,
236 s); `viper_mutate.py` (stopped by the OOM at 230 rows; rerun whole twice: 317 and 331 mutants); `build_docs.sh` and
`check_doc_examples.py --html` (four times); the full check on the box.

## The OOM (2026-12-05 23:20:44Z)
The kernel's OOM killer took down the workstation's desktop and every Claude session: audit B ran its probes as an
unbounded `( cerastes verify … ) &` loop (about 50 runs) while the test-mutator's `viper_mutate.py --jobs 12` ran: 47
JVMs and 784 z3 on 29 GiB. Nothing on disk was lost. The owner's rule since: at most 12 concurrent verifier runs across
all agents, batches through `xargs -P`/`--jobs`, no audit probe batch beside `run_tests.py` or `viper_mutate.py`; every
briefing carries it, and the orchestrator watched `pgrep -c java` and free memory for the rest of the session.
