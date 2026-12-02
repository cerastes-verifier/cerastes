# edg-backend state (instance 1), M4.5e1e2 Part W, 2026-12-01 ~16:52 UTC

## Done
- Task 1 (Step 0): box.env, scripts/box_lane.sh (job counts, cap, window, quota, -j refusal, self-test ok), scripts/bootstrap.sh CERASTES_BUILD_JOBS; lanes base/il/edg/work/audit at base 8ae0d0f2 (il and lint hold others' snapshots),
  lint lane container made (lane dir made concurrently with the lint-owner); baseline in lane base build/e1e2f-base/{regen,vir} (7631; 3631/586/0); frozen in work build/e1e2f-frozen. Report: build/m4.5e1e2f/edg-backend-report-1.md.
- Task 2 (question 429): Step A table build/m4.5e1e2f/repoint-table.md; Step B ref refs/tmp/e1e2f-edg01 (5b10ba899c, encode.cpp only, 49 lines), built in lane edg, proofs 1 and 2 done. Report: edg-backend-report-2.md.

## Files I hold (uncommitted in the worktree)
scripts/box_lane.sh, scripts/bootstrap.sh. (encode.cpp changes are in refs/tmp/e1e2f-edg01 only; the worktree's encode.cpp is the base's.)

## Next
Wait for Task 4 (the joined proof on the tree composed on top of Commit 1) and for the orchestrator. Lane edg is at edg01 (clean, built); lane base idle, lane work idle (frozen), lane audit at base.
For the joined proof: stripped comparison of plan section 8 (vprdiff vs baseline: .vpr differences only, no .map difference; after removing ` // cerastes:struct-types ...` head-line comments every .vpr byte-identical), then the new baseline.
Possibly add `bash scripts/box_lane.sh --self-test` and the two new lint self-tests to scripts/check.sh when they exist.

## Update ~17:55 UTC
Task 3 done (report 3: encoding.md, soundness.adoc, testing.adoc, check.sh two lines; uncommitted drafts). Task 4a done: j1 = refs/tmp/e1e2f-j1 (5946262b33), lane work built at j1, stripped comparison clean (1437 witness-only .vpr diffs, 0 map diffs, 0 other; VIR 3643/586/0; rejections identical),
regen and vir copied to lane lint (build/e1e2f-j1-regen, build/e1e2f-j1-vir). Q430 answered in report 4. Worktree scripts/box_lane.sh has a post-j1 fix (-j regex); next compose includes it. Waiting for Task 4b (the final joined proof after both halves, then the new baseline).

## Update 21:36 UTC
Task 5 done (report 5): the 26 hand-written fixtures' witness entries equal to the j1 emission on every method (strip-equal 22 of 26, the other 4 older text). Lane work at dd64ebc8a (= j1 + tests), j1 binary; build/e1e2f-t5/ in lane work holds sources, emission, comparison. Waiting for Task 4b.

## Update (Task 6 done)
Report 6; refs/tmp/e1e2f-edg02 = c8432a3a62 (my six files, VIR_CASES_MIN 3644). Worktree holds the same. Next: Task 4b, the final joined proof on j2 (the orchestrator composes j2 from refs after lint-owner-3's snapshot, ~23:30 UTC): ship to lane work, build, regen, stripped comparison against the baseline, VIR self-test, rejections --base, new baseline.

## Update 22:05 UTC (Task 4b done)
j2 (1495303418) shipped/built in lane work (clean); regen 7643/0 missing; stripped vs base: 0 map diffs, 1437 witness-only .vpr, 0 other; VIR 3644/586/0; rejections identical; copies in lane lint build/e1e2f-j2-regen and -vir. Report 7. Standing by: baseline retake at Commit 1 (new baseline in lane base from the Commit 1 tree), Commit 2 proofs, preflight.

## Update (Task 8 done)
Report 8: shapes A and B written (build/m4.5e1e2f/lw-shapes/), x3/x4 copied; 8 pairs emitted at j2 (lane work) and copied to lane lint build/e1e2f-lw-shapes/. Standing by (baseline retake at Commit 1, Commit 2 proofs, preflight).

## Update (Task 9 done)
Report 9; refs/tmp/e1e2f-edg03 = b77205c3ac (encoding.md only changed vs edg02). The j2 regen/vir in lane work (build/e1e2f-j2/) are the candidate new baseline: keep. Standing by for Commit 2's proofs.

## Update (Task 10 done)
Report 10: j3q (b8c7c82cf) shipped/built in lane work (clean); regen 7643 identical to j2 regen (0 .vpr/.map diffs); VIR 3644/586/0 identical to j2's; rejections identical; proofs 1 and 2 hold on both files. Lane work stays built at j3q. Baseline = build/e1e2f-j2/{regen,vir} in lane work. Standing by for the preflight.

## Update (Task 11 done)
Report 11: preflight share on j3q: format 96 conform, py_compile, shellcheck, edg config/options/vlibc headers, walker oracle, VIR count 3644 ok; box_lane --self-test ok on the Mac, fails only in the lane containers (no git identity, same at base); build_docs.sh 0 warnings; check_doc_examples both forms ok. Standing by.

## Update (Task 12 done, instance 2)
Report 12; refs/tmp/e1e2f-edg04 = c18de75715 (encoding.md only changed vs edg03: the combine of question 433, the exception of question 440, zero_arr_struct_, question 439, the pf_ wording). soundness.adoc read, unchanged. Standing by; lane work still at j3q.
