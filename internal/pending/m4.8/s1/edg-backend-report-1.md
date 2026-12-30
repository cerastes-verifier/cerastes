# edg-backend-1 report (M4.8 session 1, Step 0)

**Verdict: items 1 to 3, 5 and 6 of the briefing are done; item 4 (baseline) is running detached. No tracked file changed.**
T-0 is in S/t0/table.md: E10, E11, E13 (four forms), E23 (two), E24, E12 (S19's), E14c show the internal row beside a user error in the same C function.
**Not covered by 1709's rule as worded: E8 (both forms) and E14b.** E8's failure is not an internal row (a user-category row failing for the wrong
reason, "insufficient.permission"); in e8_body no user error is printed at all. E14b has internal rows in the synthetic method `fnptr_call_3`, which
has no user error (the user error stands in `fnptr_ext_3__wf`). E11 reproduces with an empty body (a `(void)q` on the bad path hides it: exit 1).
E12: the tied twin verifies; the untied program prints two user `permission` errors beside the internal row, against the triage's l. 224; whether they
are right errors is not established.

1. Tools: read; sed had re-pointed the paths correctly (only README's header/ref name corrected). shellcheck: only info/SC2155 in mutation_box_run.sh and
   mutation_lane.sh (test-mutator-M's, scratch; left). stopours.sh: `-n` and a real stop of my own `setsid sleep 300` worked; it refuses an empty pid.
2. Watchdog: pid 3463866 (`setsid nohup tools/watchdog.sh 50400`), log S/watchdog.log.
3. Frozen base: `S/tools/mkwt.sh base-wt HEAD base` rc 0, 1 min 53 s; S/frozen/base/README present.
4. Baseline: `setsid nohup bash S/tools/baseline.sh base HEAD 8 2` (pid 3544687, out S/base-baseline.out; started 01:12Z). Stages in S/base/steps.txt,
   logs S/base-logs/. At 01:32Z: self-test done (rc 0, 6216 lowering cases, 2012 rejection cases, 0 problems); regeneration running (13377 .vpr);
   left: refusal texts (7516 runs, at most 2 at a time through memrun), the refusal record, then the line ALL in steps.txt.
   Check: `cat S/base/steps.txt` — every stage must say rc=0; a `rejtexts` run takes one of the session's two verifier slots (refusals only).
5. Lane: S/lane.md (container cerastes-m4.8, --init true, 40 GB, bootstrap rc 0, frozen binaries in frozen/base). The mutation lane was not touched.
6. T-0: S/t0/table.md; programs S/t0/*.c; outputs S/t0/out/; per-row listing S/t0/rows.txt; scripts S/lane/{lane_run.sh,t0_table.py,t0_cover.py}.
   Ran: T-0 (14 programs x C23, C++20), E11 variants (6 x 2), E12 tied (1 x 2), all on clang4; no verifier run of mine on the workstation
   outside the baseline.
7. Not done (a later briefing).

Counsel calls: none.
