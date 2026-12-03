# edg-backend (instance 1) state — M4.5e2 session 2

Worktree: /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s2 (branch m4.5e2-s2, base ac8e9027).
Files held: build/m4.5e2/box.env, build/m4.5e2/edg-backend-state.md, build/m4.5e2/logs/. Nothing under src/ touched.
Box: capped table, SUM_LANES="base il edg work lint" during Step 0 (base 4).

## Lanes (shipped branch m4.5e2-s2 = ac8e9027)
LANE il READY at ac8e9027
LANE work READY at ac8e9027
LANE lint READY at ac8e9027
LANE edg READY at ac8e9027
LANE base READY at ac8e9027

## Baseline (14:52 UTC)
BASELINE READY: ~/cerastes-e1e2/base/build/e2s2-base/regen (7808 .vpr + 7808 .map, run 20261203T144943Z-495c38d7, MANIFEST inside), ~/cerastes-e1e2/base/build/e2s2-base/vir (3725 .vpr + 3725 .map; vir.log: "3725 lowering cases written, 640 rejection cases checked, 0 problems")
FROZEN READY: ~/cerastes-e1e2/work/build/e2s2-frozen (cerastes, cerastes-fe, cerastes-fe.sh [ROOT two levels up, execs the frozen cerastes-fe], cerastes-vir-selftest); md5 equal to the base lane's binaries; smoke: frozen `cerastes verify tests/scalar/abs_value.c` verified.
SUM_LANES back to "il edg work lint audit" (sum 24) in box.env.
Audit lane: still on session 1's commit (ship before first use).
Task 1 done; report 1 written. Next: Task 2 read-only site table (report 2), no src/ edit.

## Task 2 read-only site table DONE (report 2, build/m4.5e2/edg-backend-report-2.md)
Nothing under src/ touched. Files I hold: box.env, edg-backend-state.md, logs/. Next step: no src/ edit of Part C before the orchestrator's word
(F2, F3, F5, F8 of report 2 are questions with defaults). Then order: gate predicates + texts (flag closed) -> contract values (sites 3, 1, 4, 5) -> site 2 ->
range atom and element atom (6, 7, 8) -> quantifier and pure-application bases (9, 10); each proved on a snapshot (rejections.py --base, regen vs build/e2s2-base/regen).
Lanes: il/work/lint/edg/base on ac8e9027 (clean); audit not shipped. Baseline: lane base build/e2s2-base/{regen,vir}; frozen: lane work build/e2s2-frozen.

Report 2 corrected after the advisor read (old_c, site 13, probe, F5 restated, F11, F12); probe files in lane edg build/e2s2-probe; R3 record copied to lane edg build/e2s2-rejected-base.txt.

# INSTANCE 2 (started 15:15 UTC) -- Task 3: Part C encoder half, item 7 only, gate closed
Files held: src/backend/encode.cpp (clang-formatted over the whole file with build/tools/clang-format-23.1.3; it was clean before), box.env, this file, logs/.
Env: TMPDIR=$PWD/build/m4.5e2/tmp; /tmp/claude-1000 hit EDQUOT once (tmpfs shared): redirect long outputs to build/m4.5e2/logs/*.log.
Done in encode.cpp (gate kPointerArithmeticAnnotations {false}, new; kPointerArithmetic stays true = Part A's):
 - Ctx::pointer_argument; measure_position(), annotation_position() (positive list), pointer_arithmetic_position() annotation branch, annotation_position_refusal(), annotation_arithmetic_refusal(), pointer_arithmetic_refusal() uses them.
 - contract_element_address(+form, strict_what, as_value), contract_element_finish(+form, pointer_first, as_value); new contract_pointer_offset, contract_element_value, is_pointer_offset_node, contract_offset_element.
 - hooks: operation() padd/psubtract (contract -> contract_pointer_offset), address_of (contract & subscript -> contract_element_value), comparison() ordering text, contract_read / old_call / old_c (`*(p +- i)`, `old(*(p +- i))`), place_pointer (padd refused), pointer_argument++ around pointer args of forall and application.
Snapshot refs/tmp/e2-edg20 (on HEAD 3d50a84a, path-limited to encode.cpp), lane edg: rejections.py --base: identical (2758 runs, 4221 lines); regen: 7808 identical vs build/e2s2-base/regen (vprdiff: 0 differences).
Next: gate-open probe (e2-edg20o in lane edg: encoder routing; check.cpp 'not accepted yet' = built), read remaining consumers, report 3.

## Task 3 DONE (instance 2, ~16:05 UTC) -- report 3 = build/m4.5e2/edg-backend-report-3.md
Final closed snapshot refs/tmp/e2-edg24 (lane edg HEAD b9c4a8c4ed, clean; e2-edg20,22,23 superseded): rejections identical, regen 7808 identical. Open probe tree e2-edg24o. Worktree encode.cpp == e2-edg24's.
Sites done: gate predicates + texts, 3, 1, 4, 5, 2, 11. NOT done (wait for S52 a/b/e + the orchestrator's word): sites 6, 7, 8 (partner tests), 9, 10.
Task 4 (flip proof of Part X) NOT started: waiting for the orchestrator's message naming the il-analyst's X1 snapshot. Recipe: snap-free; `box_lane.sh ship work <X1 ref>`, build, regen into a NEW dir
(build/e2s2-x1-regen), vprdiff against ~/cerastes-e1e2/base/build/e2s2-base/regen (copy it into lane work first), classify every changed line by the exact inverse rule. Expected lists: build/m4.5e2/s0/flipsx-expected.tsv (325), flipsx-borderline.tsv (100).
Probe leftovers to clean at session end: lane edg build/e2s2-probe20, build/e2s2-edg2{0,2,3}-{rej.txt,regen}; local build/m4.5e2/edg/probe20.
# INSTANCE 3 (started 15:55 UTC) -- Task 4: flip proof of Part X; first: audit lane at e2-x20
LANE audit READY at e2-x20
Task 4 DONE (instance 3, ~17:05 UTC): report 4 = build/m4.5e2/edg-backend-report-4.md. Flip proof of Part X on e2-il25 PROVED (regen 826 changed / 1729 rows / 4 bindings, self-test 340 / 431 / 13, 0 failures; 425 test files = expected 325 + borderline 100). Flipped regen at lane work build/e2s2-x25/regen. Baseline NOT retaken; orchestrator says when. Lane audit stays at e2-x20.

# INSTANCE 3 -- Task 5 (started ~17:20 UTC): Part C encoder half, items 8, 9, 10 (sites 6-10), gate CLOSED
Files held: src/backend/encode.cpp (worktree == e2-edg24 at the start), box.env, this file, logs/, edg/. Lane work: build NOTHING (test-mutator). Lane edg: mine. Lane audit at e2-x20 (not mine to change).
Design (advisor-read): atom `a` stays the bare Formal; the offset lives in an encoder side map (atom_offset_) written by ONE helper; a final "lowering not built" rejection in finish_atoms for any atom with an offset (loud until VIR lands); one offset-equality helper at all partner sites.
Snapshot names from refs/tmp/e2-edg25 (path-limited to src/backend/encode.cpp, parent 6eb6eb61).
Status: reading done; next: IL-shape probe (lane edg, il_display), then code.
Task 5 progress (~18:00 UTC): encode.cpp coded (sites 6,7,8,9,10), formatted, builds. refs/tmp/e2-edg25 (parent 6eb6eb61, encode.cpp only) shipped to lane edg: rejections.py --base identical (33 s), regen 7808 identical vs build/e2s2-base/regen (102 s). Next: open-gate probe tree e2-edg25o (build/m4.5e2/edg/open_gate.sh), probes, report 5.
Task 5 (~19:40 UTC) FINAL TREE = refs/tmp/e2-edg30 (== worktree encode.cpp; closed; parent 6eb6eb61; e2-edg25..29 and the e2-edg2x/3xo open trees are superseded). Proof script build/m4.5e2/edg/all30.sh (open probes + open rejections, then the closed proof) writes build/m4.5e2/logs/e30-proof.done; lane edg is left on the CLOSED e2-edg30 at its end. Report 5 = build/m4.5e2/edg-backend-report-5.md (rewrite after the e30 results). Leftovers: lane edg build/e2s2-probe25{,b,c}, build/e2s2-edg2{5,7,8,9,30}-{rej.txt,regen}; local build/m4.5e2/edg/probe25{,b,c}.
Task 5 DONE (~20:10 UTC): final tree refs/tmp/e2-edg30 proved closed (rejections identical, regen 7808 identical, e30-proof.done); open-tree pins: only the 5 Flips C files change; report 5 = build/m4.5e2/edg-backend-report-5.md final. Lane edg on closed e2-edg30, clean.
# INSTANCE 4 -- Task 6 DONE: check.sh VIR_CASES_MIN 3738; internal/encoding.md paragraph; report 6 = build/m4.5e2/edg-backend-report-6.md. Task 7 waits for the orchestrator's snapshot name (refs/tmp/e2-x21 or later). Files held: scripts/check.sh, internal/encoding.md edits (done), state, logs.
# INSTANCE 4 -- Task 7 DONE: report 7 = build/m4.5e2/edg-backend-report-7.md; one failure: format.sh --check on src/viper/selftest_cases42.inc (layout). Lane work at e2-x21, built, released.

# HANDOFF TO THE NEXT SESSION'S edg-backend (written by instance 4, end of session 2)
Part X is committed as 315cbae4 on m4.5e2-s2; the worktree's src/ equals that commit (encode.cpp restored; local build/cerastes md5 00d44878cfec8323cf1fc4ab3c775ee5; smoke of doc/.../range_struct_past_end_error.c: one permission line, exit 1).
PART C's ENCODER HALF (items 7 to 10, sites 1 to 11; gate kPointerArithmeticAnnotations {false}) is NOT on the branch. It is saved three ways, all byte-equal to the last worktree encode.cpp:
 - refs/tmp/e2-edg30 (closed gate; parent 6eb6eb61, path-limited to src/backend/encode.cpp), refs/tmp/e2-edg30o (open gate, the probe tree);
 - internal/pending/m4.5e2/s2/partC/encoder-half-e2-edg30.patch (= `git diff 315cbae4 refs/tmp/e2-edg30 -- src/backend/encode.cpp`, checked byte for byte; apply with git apply on 315cbae4).
It is UNAUDITED (no soundness-auditor read of it) and OFF the branch. Proved only: closed gate -> rejections.py identical and regen 7808 identical (report 5); open-gate probes pin only the 5 Flips C files. The lowering (src/vir, src/viper) for atoms with an offset is NOT built: finish_atoms rejects any atom with an offset loudly ("lowering not built").
Reports: build/m4.5e2/edg-backend-report-2.md (site table, F-questions), -3.md (items 7 / sites 1-5, 11 and its probes), -5.md (items 8-10, sites 6-10: design = atom stays the bare Formal, offsets in side map atom_offset_, one offset-equality helper), -4.md (Part X flip proof), -6/-7/-8.md (Part X's edits and joined proof). Scripts: build/m4.5e2/edg/{all30.sh,open_gate.sh,open29.sh,proof28.sh,pre7.sh,pre8.sh}.
BASELINE: lane base build/e2s2-base/{regen,vir} (and a copy in lane work) PREDATES Flips X (7808 / 3725). Session 3 takes its own baseline from 315cbae4 (self-test 3738, regen 7832 entries); the flipped regen of this session is lane work build/e2s2-x21/regen (and build/e2s2-x25/regen = flipped, 7808).
LANE LEFTOVERS to clean (nothing deleted yet; the box check was running):
 - lane work ~/cerastes-e1e2/work: build/e2s2-x21/ (vir, regen, e2x, logs, rej files), build/e2s2-x25/ (regen, vir, inverse_regen.py, *-inv-*), build/e2s2-base/ (copy of baseline), build/e2s2-frozen/ (frozen binaries); lane at e2-x21 (c80c7ba120).
 - lane base ~/cerastes-e1e2/base: build/e2s2-base/ (regen, vir).
 - lane edg ~/cerastes-e1e2/edg: build/e2s2-probe20, build/e2s2-probe25, build/e2s2-probe25b, build/e2s2-probe25c, build/e2s2-edg2{0,2,3,4,5,7,8,9,30}-{rej.txt,regen}, build/e2s2-rejected-base.txt (R3 copy); lane at the closed e2-edg30.
 - lane audit ~/cerastes-e1e2/audit: at e2-x20 (shipped for the audit), lanes il and lint: whatever their agents left (not listed by me).
 - local: build/m4.5e2/edg/probe20, probe25, probe25b, probe25c.
 - refs: refs/tmp/e2-* (session names from 20): keep e2-edg30, e2-edg30o; the rest are the orchestrator's to prune.
