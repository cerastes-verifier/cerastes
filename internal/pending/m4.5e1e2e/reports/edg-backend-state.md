# edg-backend state (first instance), 2026-12-01 ~01:50 UTC

Done:
- Task 1 (Step 0): lanes at cd6ffb4c, baseline in lane base (7439 / 3351 / 554), frozen binaries in lane work (build/e1e2e-frozen). Report 1 delivered.
- Task 2 (the encoder's half of three dimensions, gate kOpenDepth3 FALSE): re-read, built, probed, proved closed. Report: build/m4.5e1e2e/edg-backend-report-2.md.

Files I hold (uncommitted in the worktree): src/backend/encode.cpp (the only change; 38 lines: vir_type_is_scalar_matrix, vir_element_arrays_not_direct, value_depth_closed/value_depth_text(t), the element-copy rejection in the struct-copy routine).
Snapshot: refs/tmp/e1e2e-edg1 (= refs/tmp/e1e2e-edg2, commit 44e824882f: base cd6ffb4c + that one file), shipped to lane edg and built there CLEAN (status 0, gate closed).
Throwaway (never to be shipped to another lane, never committed): build/m4.5e1e2e/edg2/{vir_dump.inc,mkprobe.py,shipprobe.sh,rp.sh,lane_run.sh,sum.py,cmp.py,gen_diff.py,gen_f.py} and the probe dirs probes, probesB..probesG, out/.  shipprobe.sh --open makes lane edg DIRTY by design (re-ship a clean snapshot with a NEW ref name to clean it).

Lane edg now: clean closed build of edg1.  Lane edg's build/e1e2e-edg1 and build/e1e2e-edg2 hold the proofs and probe outputs.

Next step: wait for the orchestrator (the first interim joined proof, when the il-analyst's slice 1 snapshot exists).

## Update 2026-12-01 (task 3 started)
Report 2 accepted. Task 3 (rulings of questions 396/397, probe of 381 at depth 3): in progress. Step 1: measure the whole-value positions on the report-2 tree (gate-open throwaway build in lane edg, dumper); step 2: one predicate on place+type called from every whole-value position (q396); step 3: extend 384's predicate to guarded range atoms over depth-3 shapes (q397); step 4: probe cerastes_old of a global array of struct W; proof closed-gate; snapshot refs/tmp/e1e2e-edg3 (src/backend only); report 3.
Lane edg: currently clean closed build of refs/tmp/e1e2e-edg2 (will go dirty by the throwaway build).
Files I hold: src/backend/encode.cpp.

## Update 2026-12-01 (task 3 done)
Task 3 done: q396 predicate (vir_place_index_steps / whole_value_too_deep, called from object_value and the struct-copy routine), q397 (guarded param range atoms, dead while the gate is closed), 381 probe (already rejected, no change). Snapshot refs/tmp/e1e2e-edg3 (8676519865, src/backend only), shipped and built clean in lane edg; closed-gate proof: rejections identical (4039), regen/vprdiff 7439 identical, format ok. Report: build/m4.5e1e2e/edg-backend-report-3.md. Context ~300k (under 550k).
Files I hold: src/backend/encode.cpp (uncommitted in the worktree). Next: wait for the interim joined proof.

## Update (task 4 done)
Task 4: early e2e probe of slice 1 on refs/tmp/e1e2e-e2e1 (throwaway: edg3 encoder with gate open + il7 vir/viper). No mismatch; cube probes behave; unbuilt forms stop cleanly (exit 2). Neutrality: regen 7439 identical; rejections differ only in matrix_reject_slice4_staging. Lint (committed) 76 problems in 14 files: third bound variable in alloc/zero-fill and scope-exit foralls. Lane edg back on clean edg3 (refs/tmp/e1e2e-edg3b). Report: build/m4.5e1e2e/edg-backend-report-4.md. Next: wait.
## Task 5 (second instance) started Tue Dec  1 02:06:37 UTC 2026

## Update (task 5 done, second instance) 
j1 (refs/tmp/e1e2e-j1, d9d0ae644b) shipped and built in lane work (clean, gate true). Neutrality 7439 identical, 52 new entries; VIR 3391/555/0 problems, base files byte-identical; rejections differ only in q395's files, the staging pin (L25 now unsupported_expression x2, not flipped) and the 4 new cube pins (all match headers). VIR_CASES_MIN must become 3391. Report: build/m4.5e1e2e/edg-backend-report-5.md. Files I hold: none edited (src/backend/encode.cpp in worktree is the earlier uncommitted edg3 change). Next: wait for the next joined proof.
## Task 6 (e2e2) started Tue Dec  1 03:00:52 UTC 2026

## Update (task 6 done: e2e2)
refs/tmp/e1e2e-e2e2 (1fa27e88c4) = j1 + il47's src/vir, src/viper; probes, proofs, lint done; report 6 written (build/m4.5e1e2e/edg-backend-report-6.md). Finding: w7 (*p = t; u = *p; through &v[i]) exits 3 on the 300 s Silicon timeout, verifies in 532 s with --timeout=1200. Lane edg back on clean edg3 (refs/tmp/e1e2e-edg3c, HEAD 8676519865). Lane work still j1 (d9d0ae644b). VIR_CASES_MIN to 3498 at il47. Next: wait.
## Task 7 (lint measurement) started Tue Dec  1 03:33:19 UTC 2026

## Update (task 7 done: lint measurement)
Report 7 written. il47 self-test lint: 676 lines, 85 wmat cases only (ALLOC 85, ZERO 69, FORALL 455, OLD 67 in 26 cases); older and cube cases clean; every OLD line shares its line with a FORALL "no local matrix" line. Standing task script: build/m4.5e1e2e/lintmeas/lintmeas.sh <name> <vir-ref> <scripts-ref> (tested on il47 as t47). Lane edg clean edg3 (refs/tmp/e1e2e-edg3d, 8676519865). Next: wait for a snapshot name (il60 and up).
## Task 8 (lintmeas il81) started Tue Dec  1 04:01:38 UTC 2026

## Update (task 8 done: lintmeas il81, scripts tm-d16)
Report 8 written. 3529/581/0 problems. Lint 975 lines: 676 wmat (unchanged) + 299 in the 23 e1e2f_mprange_* cases (e1e2f_mp_* 8 clean; older and cube clean). New kinds: N1 "row ranges j ... no length fact" 216 lines, N2 forall-not-shape with the two-level len fact tail 83 lines. No kept-flag/guard site; amount rows in 48 of the N1 lines. Lane edg clean edg3 (refs/tmp/e1e2e-edg3e). Next: wait for the next snapshot.
## Task 9 (joined proof j2) started Tue Dec  1 04:38:41 UTC 2026

## Update (task 9 done: j2)
j2 (0bf07db587) shipped, built in lane work (clean, gate true). Neutrality 7439 identical vs base; vs j1 regen 7489 identical + 2 differ (matrix_depth3_shapes_wrong, test file changed by tm-e5); VIR 3498/571/0, base+j1 files identical; rejections identical to j1's record; lint 0 and 0. 36 new programs (26 j1 + 10 audit twins). VIR_CASES_MIN -> 3498. Report 9: build/m4.5e1e2e/edg-backend-report-9.md. Lane edg clean edg3 (edg3e). Next: wait for slice 2's joined proof or a lintmeas snapshot.
## Task 10 (Parts A,B,C; lane il) started Tue Dec  1 05:08:51 UTC 2026

## Update (task 10 done: Parts A, B, C)
Part A message sent (lint tm-f1 over il110: wd_* two-matrix cases only exception; loops only N1/N2). Part B BUILT: refs/tmp/e1e2e-edg4 (12de854bac, src/backend only): DepthSite enum, six switches (Local, RowParam open; StructRange, Static, Member, Literal closed); worktree src/backend/encode.cpp carries it (old copy: build/m4.5e1e2e/encode.edg3.cpp.keep). Proof in lane il on a3e4 (41d88ffa15): regen vs base 7439 identical, vs j2 7511 identical; rejections: only the new member_whole_values test and the staging pin flip. Part C e2e3 done, no wrong verdict, no exit 3. Lane il back on il110 (il110b). Report 10 written. Next: wait.
## Task 11 (j3 in lane edg) started Tue Dec  1 06:17:44 UTC 2026

# Instance 3 (third instance), started 2026-12-01 ~07:15 UTC
## Task 11 done: the element-address text at three dimensions (edg5)
Fix: src/backend/encode.cpp, subscript element-address builder: a new `row_base` flag set in the `row_of_decay` branch; the folded-decay text block (`&g[1][0]`) now requires `!row_base`. Snapshot refs/tmp/e1e2e-edg5 (a3fb899afb, src/backend only, 6-line diff vs edg4). Ship tree refs/tmp/e1e2e-j5 (696e2b0fea = j3 + il124's src/vir, src/viper + edg5), shipped and built in lane il (clean). Worktree encode.cpp = edg5 (uncommitted).
Proof (lane il, build/e1e2e-j5): vprdiff vs base 7439 identical, 0 diffs; vs j3 regen 7577 identical, 0 diffs; rejections identical to j3's rej.txt (4071 lines). Probes y03/y04/y05 in both modes: all texts correct. Report 12: build/m4.5e1e2e/edg-backend-report-12.md. Lane edg untouched (read only: j3 regen and rej.txt copied host-side to lane il). Next: wait for Task 12.

## Update (task 11 done: j3 in lane edg)
j3 (6b9de2d910) shipped/built in lane edg (clean). regen 7577; vs base 7439 identical, vs j2 7511 identical (33 new programs); VIR 3618/584/0, base+j2 files identical; rejections vs j2: whole_values_reject (6 rows) + staging pin <verified>; lint 0/0; format 95 files conform. VIR_CASES_MIN -> 3618. Report 11 written. Lane edg stays at j3 for the test-mutator. Next: wait.
## Task 12 first half done (instance 3)
scripts/check.sh VIR_CASES_MIN=3631; internal/encoding.md: new bullets "Three dimensions in the encoder" and "Three dimensions in the lowering" (before section 4), a section-2 bullet "Three index steps", stale depth-3 sentences of the Part E paragraph reworded; doc/modules/ROOT/pages/dev/soundness.adoc: trusted-methods list gained alloc_arr_row/alloc_arr_mat/alloc_arr_struct. Next: wait for the final join message.
## Task 12 second half (final join j6, lane edg) started Tue Dec  1 08:16:51 UTC 2026
Task 12 second half done Tue Dec  1 09:07:16 UTC 2026; lane edg at tm-h7 clean, nothing running; report 13 written
