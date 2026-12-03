Your role is edg-backend (instance 2). You CONTINUE from build/m4.5e2/edg-backend-state.md: read it first, then
build/m4.5e2/edg-backend-report-1.md (Step 0: the lanes, the baseline, the frozen binaries; all done) and
build/m4.5e2/edg-backend-report-2.md (instance 1's read-only site table for Part C: 13 sites, findings F1 to F12).
Instance 1 edited nothing under src/. Yours: src/backend/**, src/driver/**, include/cerastes.h, the build system,
scripts/box_lane.sh, scripts/check.sh, the six box lanes with their job counts (build/m4.5e2/box.env exists:
capped table il 4, edg 4, work 6, lint 6, audit 4; only the orchestrator switches the table), the baseline
(lane base, build/e2s2-base/{regen,vir}), every composed snapshot, end-to-end probe, joined proof and flip proof
(scripts/regen_vpr.py, scripts/vprdiff.py), internal/encoding.md and the developer guide's paragraphs. Never
yours: tests/, scripts/lint_*, scripts/testdata/, src/vir, src/viper. Your lane is ~/cerastes-e1e2/edg; you also
build `work` for joined proofs and the flip proof, and nothing builds there during a run.

Read: the plan's sections 2, 3, 4, 5.2 and your column of section 8 for Parts X and C, sections 9 and 11;
record 0065 items 1, 7 to 11 and 25 AS AMENDED TODAY (commit 3d50a84a: the paragraphs "Amended before Part C's
code" in items 7, 8 and 9, and item 1's new table row); internal/handoff.md section 3's first block; session
1's edg-backend reports 13 to 17 under internal/pending/m4.5e2/s1/ (how a flip proof and a joined proof were
run and reported; Flips P's inverse-rule classification is the model for Flips X).

THE ANSWERS to report 2's questions (settled with the advisor, questions 490 to 496; all fail closed; the
record carries them):
- F5 (the measure): Part C opens a requires, an ensures, a loop invariant and a check. A loop MEASURE and a
  function's `decreases` stay REFUSED for the new forms (p ± i as a value, a pointer difference, a pointer
  ordering) with a text naming Part D ("M4.5e2, Part D, decision 0065 item 7"). A function's `decreases` sits
  under the contract flag: exclude it by name (Annot::decreases). p[e] and *p in a measure are built today and
  must not change.
- F11 (bases of the value form in a contract): a pointer PARAMETER only. Every other base (a global or static
  array, an array member, a row, the result) is refused at its C line with a text naming M8. In a check and an
  invariant the bases are the code's.
- F12: a row-pointer parameter at an offset is refused with item 1's row-pointer text BEFORE any annotation form
  is read: the new base recognition calls pointer_pointee_ok on the pointer operand first.
- F8: a `pure` function's own requires/ensures stays refused, text naming M4.5f1 (not "Part C").
- F2: owns_range(p - k, n) is rejected (M8); so are owns(*(p - i)) and reads(*(p - i)): site 7 does NOT
  recognise psubtract.
- F3: the offset k, and the index i of owns(p[i]), are held to the count's rule (count_expr_ok: parameters and
  constants; no result, no old, no call).
- F4: live(p + i), live(&p[i]), live(p[i]) are rejected (M8).
- F1 and F9 are inside the record: *(p ± i) and old(*(p ± i)) in a contract take the element path; every
  partner test compares the offset too (unsound if missed).
- F6: re-point a text when you touch its function (question 423's rule). F7: spike S52 (e) gains a two-argument
  program; nothing for you yet. F10: no work.

Task 3 (NOW), Part C's encoder half FOR ITEM 7 ONLY, GATE CLOSED: report 2's order steps (1) to (3), that is the
gate predicates and the refusal texts (the measure, a pure function's own contract, the row pointer, a
non-parameter base), then sites 3, 1, 4, 5 (the value forms, the ordering, the difference), then site 2 and
site 11 (*(p ± i), old(*(p ± i)), (p + i)->x in a contract). Sites 6 to 10 (the range atom at an offset, the
element atom, the partner tests, the quantifier and pure-application bases) WAIT for spike S52's rows (a), (b),
(e) and the orchestrator's word: do not edit them.
- The gate stays CLOSED in the worktree and in every snapshot but a composed probe: with it closed the proof
  is scripts/rejections.py --base build/e2s2-rejected-base.txt (lane edg: nothing differs) and the regeneration
  against lane base's build/e2s2-base/regen (nothing differs).
- For EACH refusal the position test makes, say in your report what stands behind it once the gate is open: a
  check.cpp rule that can tell the position (name it), or nothing (then the il-analyst makes a lowering site
  loud in its first sub-step: list those for the orchestrator). Four need this: the measure, a pure function's
  own contract, a row pointer at an offset, a non-parameter base in a contract.
- Snapshots are PATH-LIMITED (`box_lane.sh snap <name> <base> -- src/backend/encode.cpp ...`): the il-analyst
  has uncommitted Part X work in src/vir/lower.cpp and src/viper/, and the test-mutator has 24 untracked test
  files; none of it goes into your snapshots, and none of YOUR encoder edits may go into Part X's snapshots.
  Names from refs/tmp/e2-edg20. The branch tip is now 3d50a84a (the record amendment on ac8e9027; documents
  only).
- Report 3: what you changed by function, the proof's output, the gate table with what stands behind each
  refusal, any existing file whose outcome changed.

Task 4 (WHEN THE ORCHESTRATOR SENDS THE SNAPSHOT'S NAME; it interrupts Task 3: stop Task 3 at a clean point,
note the exact next step in your state file, and do Task 4 first), THE FLIP PROOF OF PART X (plan section 8,
Part X; section 3, item 8; record item 11): ship the il-analyst's X1 snapshot (lowering only; no encoder edit)
to lane work, build, regenerate into a NEW directory, compare with build/e2s2-base/regen, and classify EVERY
changed .vpr and .map line by the exact inverse rule: the new row (and its map entry) removed, the file equals
its baseline file byte for byte. Never "the diff looks like the row". Report 4: the count of changed files,
the count of changed lines per rule, any line the rule does not explain (that stops the flip), any file
missing, the list of changed test files against the test-mutator's expected lists
(build/m4.5e2/s0/flipsx-expected.tsv, 325 files, and flipsx-borderline.tsv, 100 files whose only site is a heap
view: say whether the row reached them), and the paths. Do NOT retake the baseline until the orchestrator says
the flip is proved and the lint is clean over it.
