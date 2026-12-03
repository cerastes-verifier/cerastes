# edg-backend (instance 1) state — M4.5e2 session 1

Worktree: /Users/mattborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s1 (branch m4.5e2-s1, base b9a35f5c).
Files held: build/m4.5e2/box.env, build/m4.5e2/edg-backend-state.md, build/m4.5e2/logs/.  Nothing under src/ touched.

## Box
- box.env written. During Step 0: CERASTES_BOX_SUM_LANES="base il edg work lint" (base 4, il 4, edg 4, work 6, lint 6 = 24).
  **When the baseline is done it goes back to "il edg work lint audit" (not yet done).**
- Box clock runs one hour ahead of UTC (a binary built at 16:46 UTC shows 17:46).

## Lanes (shipped b9a35f5c, `git status --short` empty, rebuilt 16:45-16:50 UTC)
LANE il READY at b9a35f5c
LANE work READY at b9a35f5c
LANE lint READY at b9a35f5c   (its doc/node_modules was missing: copied from work's with cp -a, then rebuilt)
LANE edg READY at b9a35f5c
LANE base READY at b9a35f5c
(audit lane: not touched at Step 0, still on the previous session's commit; ship before its first use.)

## Next
1. Baseline in lane base: build/e2-base/{regen,vir}.
2. Frozen binaries in lane work: build/e2-frozen/.
3. Switch SUM_LANES back; Report 1.

## Done (16:52 UTC)
BASELINE READY: ~/cerastes-e1e2/base/build/e2-base/regen (7643 .vpr + 7643 .map, run 20261202T165029Z-43fe65ca, MANIFEST inside), ~/cerastes-e1e2/base/build/e2-base/vir (3644 .vpr + 3644 .map; vir.log: "3644 lowering cases written, 586 rejection cases checked, 0 problems")
FROZEN READY: ~/cerastes-e1e2/work/build/e2-frozen (cerastes, cerastes-fe, cerastes-fe.sh [ROOT two levels up, execs the frozen cerastes-fe], cerastes-vir-selftest); md5 equal to the base lane's binaries; smoke: frozen `cerastes verify tests/scalar/abs_value.c` verified.
SUM_LANES back to "il edg work lint audit" (sum 24).
Audit lane: still on the previous session's commit (no ship at Step 0).
Step 0 task 1 complete; report 1 written to build/m4.5e2/edg-backend-report-1.md.

## Task 1b (done 16:58 UTC): site table written
build/m4.5e2/edg-backend-report-2.md (17 sites, F1-F5, the texts that name M4.5e2). Read-only; one probe run in lane edg (build/e2-probe-1b/, git status clean).
Next step: Task 2 (Part A encoder half) when the orchestrator files record 0065 revised and il-analyst's A1 exists. Order: flag + code_position() + helper split (byte-identical);
operation() cases behind the flag + the guards of report 2 sites 10/11; comparison() and returned_local_address; detectors (9, 14, 15).

## Task 2 (started 17:20 UTC; Part A's encoder half)
Report 3 written (build/m4.5e2/edg-backend-report-3.md: the two reads). Files I hold: src/backend/encode.cpp (formatted with the pinned clang-format over the whole file; base copy in build/m4.5e2/edg/encode.cpp.base, which is already format-clean).
Done in the working tree (Mac compiles): (1) helper split of subscript_address (element_base, element_index; ElemBase struct), (2) gate kPointerArithmetic (constexpr false) + pointer_arithmetic_position() (const_depth == 0), pointer_arithmetic_refusal(), pointer_pointee_ok(), pointer_offset(), pointer_difference(), pointer_ordering(), operation() cases, comparison() ordering branch, index_address (null-test detectors), returned_local_address, same_pure_expr, the quantifier and pure-application guards.
Uses il-analyst-2's A1 API (vir::ElemForm, Builder::elem_addr(..., form), Builder::ptr_diff) as declared in src/vir/vir.h in the working tree.
Next: wait for il-analyst-2's A1 snapshot name; compose `box_lane.sh snap e2-edg01 <A1 ref> -- src/backend/encode.cpp`; ship to lane edg; build; `scripts/rejections.py build/e2-edg01-rej.txt --base <rejected-base>` (base file: build/m4.5e2/s0/rejected-base.txt, copy into the lane); also regen vs baseline for the helper split's byte identity (copy base lane's build/e2-base into edg lane on the box host). Gate closed: nothing may differ.

## Task 2 done (18:25 UTC)
Snapshot refs/tmp/e2-edg03 (gate closed; lane edg HEAD 4a18a940d8): rejections 0 changed/0 removed; regen 7643 identical. e2-edg03o = same with the gate true (lane work). Report 4: build/m4.5e2/edg-backend-report-4.md.
Working tree src/backend/encode.cpp == e2-edg03's (gate false, formatted). Gate constant: kPointerArithmetic in encode.cpp.
Next: Task 3 (end-to-end probe) when the orchestrator names the lowering snapshot: compose it with e2-edg03, flip the constant in the composed tree only, ship to lane edg, build, run 6-10 programs.

## Task 2B done (19:10 UTC)
Part B encoder half: kPointerUpdates (closed) in encode.cpp; snapshot refs/tmp/e2-edg04 (on e2-il01; gate closed; rejections identical to e2-edg03, regen 7643 identical); e2-edg04o = flag true (lane work), 0 differences. Report 5: build/m4.5e2/edg-backend-report-5.md (first section: the Builder API for B1).
Working tree encode.cpp == e2-edg04's. Next: Task 3 (Part A end-to-end probe) when the lowering snapshot is named: compose with e2-edg04 (or its successor), open kPointerArithmetic (and kPointerUpdates when B1 exists) in the composed tree only.

# instance 2 (2026-12-02)
- Task 3 DONE (probe run in lane edg on refs/tmp/e2-a01 = il07 + edg04 encode.cpp with kPointerArithmetic true + 45 untracked ptr_arith_*/ptr_step_* tests; results in lane build/e2-a01/, run.sh and summary.txt there; local copy of the runner build/m4.5e2/edg/a01-run.sh). Report 6 NOT YET WRITTEN (write it after Task 3b).
- Task 3b IN PROGRESS: encode.cpp edited in the worktree (gate widened to const_depth <= addr_const; pointee test: row parameter m + i allowed, m - i / m1 - m2 / ordering rejected unsupported_expression; item 3 (`m + 1 != NULL`) already array_address_null_test by index_address). Snapshot refs/tmp/e2-edg05 (parent e2-edg04, only encode.cpp). Files held: src/backend/encode.cpp, build/m4.5e2/edg/.
  Next: ship e2-edg05 to lane edg, build, rejections.py --base build/e2-rejected-base.txt (cmp with build/e2-edg04-rej.txt), regen_vpr + vprdiff vs build/e2-base/regen; then open tree (il07 + edg05 + flag) in lane work for the three probes; report 7.

## Instance 2: Task 3 and 3b DONE (2026-12-02)
Reports 6 and 7 written. Snapshots: e2-a01 (probe), e2-edg05, e2-edg06 (final, closed proof done in lane edg: record identical to e2-edg04's, regen 7643 identical), e2-a03/a04 (open, lane work, now on e2-a04). Worktree encode.cpp == e2-edg06 (gate false).
Lane edg is on e2-edg06; lane work on e2-a04. Next: Task 4 (joined proof) when the orchestrator says the tests and the lint are ready.

## Instance 2: Task 3c DONE (2026-12-02)
Report 8. Final snapshot refs/tmp/e2-edg08 (e2-edg07 = narrowing only, not proved). Closed proof on e2-edg08 in lane edg (record identical to e2-edg04's; regen 7643 identical). Open trees e2-a06 / e2-a06b in lane work (now on e2-a06b, both flags open: reset with a ship before any joined proof).
Worktree encode.cpp == e2-edg08 (gate false, kPointerUpdates false). Box quota exceeded (see report 8, section 5). Next: Task 4 on the orchestrator's word.

## Instance 2: Task 4 DONE (2026-12-02)
Report 9. refs/tmp/e2-j1 (il11 + edg08 flag true + lint05's paths + 37 Part A tests). Lane work on e2-j1, built, clean, HELD for the test-mutator's run. Outputs in lane work build/: e2-j1-regen (keep until the lint-owner copied it), e2-j1-vir, e2-j1-rej.txt/.log.

## Instance 2: Task 5 (lane rebuild after the owner's rm), 2026-12-02 ~18:35 UTC
Lanes audit, edg, work, lint re-created by cp -a of base (b9a35f5c), containers restarted (not removed; /work/cerastes inode checked equal to the host dir), shipped, built --fast (53-55 s, 4 builds at once = 20 jobs + il 4).
LANE audit READY at e2-a01 (5c93cc21fb)
LANE edg READY at e2-edg08 (546509fef2)
LANE work READY at e2-j1 (d8c681bdff); build/e2-frozen recreated from base's binaries (md5 equal)
LANE lint READY at e2-j1 (d8c681bdff)

## Instance 2: Task 6 DONE (report 10); Task 7 WAITING for refs/tmp/e2-il14
e2-edg09 (closed proof done in lane edg). Lane work on e2-p09 (probe tree). Task 7 recipe: report 10's last section.

## Instance 2: Tasks 6b and 7 DONE (report 11)
e2-edg10 (closed proof done); refs/tmp/e2-j2 shipped to lane work (HELD for the test-mutator): proofs done, outputs in lane work build/e2-j2-regen (keep until the lint-owner copies it), e2-j2-vir, e2-j2-rej.txt. Lane edg on e2-edg10. Next: Flips P proof on e2-il15; Part B joined proof on e2-il16 (both gates open).

## Instance 2: Task 8 DONE (report 12)
refs/tmp/e2-fp1 (e2-j2 + il15's src/vir, src/viper) in lane edg (built, clean). New baseline: lane edg build/e2-fp1-regen, e2-fp1-vir, e2-fp1-rej.txt. Flag for the orchestrator: 287 changed lines use the clause ", or the pointer may be ..." (no backticks). Lane work: e2-j2, held; e2-j2-regen kept until "J2 COPIED". Next: Part B joined proof on e2-il16, both gates open.

## Instance 2: Task 9 DONE (report 13)
refs/tmp/e2-jb1 (fp1 + il16 + edg10 both flags + 24 ptr_step tests) in lane edg, built, clean, HELD for the test-mutator. Outputs in lane edg build/: e2-jb1-regen, e2-jb1-vir, e2-jb1-rej.txt, e2-jb1-probe. Test defect: ptr_step_owning_member.c lacks <stddef.h> (NULL).

## Instance 2: Task 10 DONE (report 14)
e2-edg11 (macro/ReportAt-aware copy guard); proofs on e2-edg11 (closed), e2-fp1x (Part A open vs fp1), probes on e2-jb1x (both gates). Lane work on e2-jb1x. Waiting: recompose Part B tree e2-jb2 when told (il-analyst-4's wording fix).

# instance 3 (2026-12-02)
- Task 11 DONE (report 15): refs/tmp/e2-jb2 (400b509811) shipped to lane work, built (47 s), clean, HELD for the test-mutator. Proofs in lane work build/: e2-jb2-regen, e2-jb2-vir, e2-jb2-rej.txt/.log (baseline e2-fp1-* copied from lane edg). Results: regen 7784 written; 45 maps change only by the wording rule, 10 files (5 programs) differ because their sources changed since fp1; VIR 0 .vpr differ, 35 maps rule-only, 27 e2b cases; rejections: 2 pins removed, 1 changed (source), 16 added files-modes' rows, no exit 3. Lane edg on e2-jb1 untouched. Next: orchestrator's word.
- Task 12 DONE (report 16): container cerastes-fullcheck-ubuntu-26.04 created and smoked (bootstrap 4 s, verify 5 s, 64 old untracked logs in its dir); check.sh VIR_CASES_MIN=3725 in the worktree.
- Task 13 DONE (report 17): internal/encoding.md +85 lines (§2 14, §3 30, §8 41), worktree only, not committed; no trusted method added by Parts A and B (dev/soundness.adoc list unchanged). Scratch read tree: scratchpad jb2/src (git archive of e2-jb2).
