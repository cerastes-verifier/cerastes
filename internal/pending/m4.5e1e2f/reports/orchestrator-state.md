# Orchestrator state log — M4.5e1e2, Part W (plan .claude/plans/m4-5e1e2f-arrays-of-structures.md, as amended 2026-12-01)

Session: orchestrator Opus 5.5 at xhigh (started with `claude --agent orchestrator`; the owner's first message
"M4.5e1e2W"). Branch `m4.5e1e2f-arrays-of-structures`, worktree `.claude/worktrees/m4.5e1e2f`,
build dir `build/m4.5e1e2f/`. Every time below is from `date -u`.

## Steps

- 16:25:55 UTC session start (`date -u`: Tue Dec 1 16:25:55 UTC 2026). Plan taken: the amended plan above; execution
  starts at section 6 (Step 0). The main checkout held an uncommitted `internal/handoff.md`: the owner's inline
  answers to the re-plan's questions 421 to 428 and to "the merge".
- Owner's inline answers found (handoff §8, last section): 421 concur; 422 concur; **423 "Follow alternative"**
  (re-point the diagnostics that name M4.5e2 for forms that are M8's now, in THIS session: "one mechanical step in
  the Part W session (an edit of encode.cpp and check.cpp with an audit read, proved by rejections.py)"); 424 concur;
  425 concur; 426 concur; **427 "These both need to be handled so no cutting either."** (M4.5e2 has no seam: for
  plan.md's M4.5e2 row and the handoff at close); 428 concur; the merge: "Fixed".
- `git fetch`: origin/main = c84e5c12 = local main (PR #40 merged as c9815c10; the planning and re-plan commits
  re-created on top of it with new hashes). Tree of c84e5c12 == tree of the branch tip a77c2b3e (`git diff` empty).
  8bcf06d7 is an ancestor of both.
- Committed the owner's answers on local main as written: **8a323319** (only internal/handoff.md).
- Merged local main into the branch in the worktree: **8ae0d0f2** (one conflict in handoff §8's last section, both
  sides the same text but main's with the owner's answers; main's taken). `git diff main 8ae0d0f2` empty.
  **Base = 8ae0d0f2** (contains 8bcf06d7 and the plan).
- Submodules initialized with --reference to the main checkout's stores (edg f0ed5525af, silicon 6b540aa45e,
  silver f02e70106, vlibc 6e41fbeef4). `scripts/bootstrap.sh` started in the background (log
  build/m4.5e1e2f/bootstrap.log).
- Box rule (plan section 4): date 2026-12-01, before 2026-12-06 → the cap holds. Window 21:00–05:00 UTC.
  At 16:29:21 UTC (`date -u`) the CAPPED table is in force: il 4, edg 4, work 6, lint 6, audit 4 (sum 24); base only at Step 0.

## Agents alive (role → state file)

- edg-backend-1 (agent ae36178333f4ae7b9), spawned 16:31:48 UTC, briefing briefings/edg-backend-1.txt → build/m4.5e1e2f/edg-backend-state.md
- il-analyst-1 (agent abf30defa76fcd3b6), spawned 16:31:48 UTC, briefing briefings/il-analyst-1.txt → il-analyst-state.md
- test-mutator-1 (agent a72f95679fca77b46), spawned 16:31:48 UTC, briefing briefings/test-mutator-1.txt → test-mutator-state.md
- lint-owner-1 (agent a43095fa7ef0e8aa4), spawned 16:31:48 UTC, briefing briefings/lint-owner-1.txt → lint-owner-state.md — REPLACED at 450k (stopped 17:4x)
- lint-owner-2 (agent a38c2eff2606a8f82), spawned 17:44:00 UTC, briefing briefings/lint-owner-2.txt → lint-owner-state.md — FINISHED 21:09 UTC (510k; report 2)
- lint-owner-3 (agent a179208a563c2e272), spawned by 21:22:38 UTC, briefing briefings/lint-owner-3.txt → lint-owner-state.md (phase A stop time 23:30 UTC)
- soundness-auditor LW (agent af2003677ba381cc3), spawned 21:29:14 UTC, briefing briefings/auditor-LW.txt, read-only; snapshot j2a, audit worktree .claude/worktrees/m4.5e1e2f-audit, lane audit
- soundness-auditor LW2 (agent a0cd25d10e00b3ea9), fresh, re-audit on j3 — FINISHED 00:40 UTC (352k)
- lint-owner-4 (agent a641259342e10b75d), spawned ~00:47 UTC, briefing briefings/lint-owner-4.txt → lint-owner-state.md — FINISHED 01:54 UTC (237k; reports 7, 8; lint47)
- edg-backend-2 (agent abb9813c817e2b61a), spawned ~00:48 UTC (Task 12) → edg-backend-state.md
- soundness-auditor LW3 (agent a9d3136506a1f81cd), fresh, third reading on j4, spawned ~01:57 UTC (briefings/auditor-LW3.txt; hand back by 03:45 UTC)
- full check: box, check lane, started 02:01:34 UTC on j4q (check-e1e2f-w-j4q.{log,exit})
- retired: lint-owner-3 (362k), edg-backend-1 (408k), auditor LW (465k), auditor LW2 (352k), lint-owner-4 (237k); idle: il-analyst-1 (340k), test-mutator-1 (174k), edg-backend-2 (94k)

## Test runs

(none yet)

## Questions

- 423's alternative (owner): to be executed; how it fits the ensemble → advisor (Q429).

## Deviations

1. Commit 8a323319 on local main (the owner's own inline answers, verbatim) before merging main into the branch:
   the main checkout was dirty with them, and the handoff §2 warns that an auto-stash merge once dropped a section.
2. 423's alternative adds work outside the plan: the re-pointing of diagnostics naming M4.5e2 (owner's word).
- 16:29:21 UTC bootstrap exit 0 (build/cerastes, cerastes-fe, cerastes-vir-selftest present). `npm ls @antora/logger`
  in doc/: one hoisted copy (3.2.3, the rest deduped). CI (`gh run list --workflow ci.yml --limit 5`): three runs in
  progress (main push c84e5c12 16:07Z; main push PR #40 merge 14:11Z; PR m4.5e1e2e 13:14Z), two nightlies cancelled
  (11-30, 11-29). Recorded only.
- 16:31:48 UTC: the four Sonnet agents spawned with the plan's section 14 briefings (brackets filled; saved under briefings/). Step 0 items 2-5 started.
- 16:36:24 UTC: advisor call 1 (answered: the advisor works). (1) Write record 0064 item 17's witness amendment now, with
  the cases LW reads (const pointer and typedef pointer: entry; struct S**: none; structure global without array
  member: entry); il-analyst to confirm VIR keeps no qualifier/typedef. (2) **Q429 settled** (no soundness content):
  423's alternative = string literals in encode.cpp and check.cpp only, token swap only, two-home literals left and
  listed, nothing to M4.5e5 (427), no sweep of other stale names, the 88 test files' `Pins:` comments NOT touched
  (logged as 429's alternative for the owner); one grep for the population; owners classify into
  build/m4.5e1e2f/repoint-table.md; orchestrator checks it against plan.md's table before edits; edg-backend's
  encode.cpp after baseline+R3 on its own ref; il-analyst's check.cpp (+2 self-test lines) after W3 is proved, its own
  sub-step; its own commit on top of Commit 1; proof = token-only literal diff, the stays-set exact, vprdiff empty
  (.map too), rejections.py --base empty; audit read as a separate subject of LW if ready, else a short read.
- Population (`git grep -c M4\.5e2 HEAD`): src/backend/encode.cpp 98 lines; src/vir/check.cpp 24; src/viper 2 (one
  self-test .inc); scripts/lint_viper.py 1 (a lint problem text, line 8053: not a diagnostic, not in 429's scope;
  listed); tests: 88 files (memory 86, scalar 1, vlibc 1), comments, not touched; doc/ and include/: none.
- Record 0064 amended (16:36:24): item 17 "The type witness" (the rule, which formals/results/globals, no line added, what
  the lint does, what it does not, consequence) and a status-header line. NOTE (invariant 6's order): il-analyst-1
  had begun editing lower.cpp/lowered.h/emit.cpp from the plan's section 7 a few minutes before the record text
  landed (git diff at 16:3x showed +59 lower.cpp); the record says the same as section 7 plus the cases above; the
  il-analyst was told to re-check against it.
- 16:36:24 UTC: messages sent: il-analyst-1 (the record's cases; confirm VIR; check.cpp re-pointing queued, not now);
  edg-backend-1 Task 2 (Step A: classify encode.cpp's 98 lines into repoint-table.md, then stop; Step B after my word).
- 16:37:20 UTC: test-mutator-1 report 1 (hand-back; idle, resumable): the six lint_two_types_* files written (3 positive-side:
  lint_two_types_main.c, lint_two_types_atoms.c verified; twins negative/lint_two_types_main_check.c check@L30,
  _main_index.c out-of-bounds@L32, _atoms_post.c postcondition@L41, _atoms_call.c precondition@L49), rows registered
  before any run; nothing run. R3 waits for frozen binaries. (Its Pins: task will not come: Q429.)
- 16:38:19 UTC: edg-backend: frozen binaries in work/build/e1e2f-frozen/ at 16:41 UTC (base 8ae0d0f2, smoke verified); il lane
  at base and built. **Job-count move (logged per plan section 4):** during Step 0 the base lane's 4 jobs are the
  audit lane's 4, lent (audit runs nothing before round LW); sum stays 24. Base returns to 0 and audit to 4 when the
  baseline is done.
- 16:38:19 UTC: test-mutator-1 resumed for R3 (lane work, 6 jobs, frozen binaries).
- 16:39:49 UTC: **Run R3** (test-mutator, lane work, 6 jobs, capped table, frozen binaries of 16:37:14 UTC by the box's
  clock): 16:38:43–16:39:10 UTC, exit 0, 2720 runs / 4114 lines (scalar 1030/1070, memory 1353/2688, vlibc 76/79,
  annotations frontend-error 261/277), no MISMATCH; record build/m4.5e1e2f/s0/rejected-base.txt (4114 lines). Load 6.07.
  (edg-backend's message said "16:41 UTC" for the frozen binaries; the box's file times say 16:37 — its time was
  wrong, the order of events is right.)
- 16:42:28 UTC: edg-backend Task 2 Step A: repoint-table.md for encode.cpp (98 lines). Checked by me against plan.md's table:
  accepted with 13792, 13807, 2303 moved to "two homes: left, listed" (pointer-shaped bases reach them). Final: 48
  lines to M8, 1 to M4.5e4 (15690), 23 stay, 7 two homes, 6 no row, 13 comments. Step B authorized after the
  baseline (own ref from 8ae0d0f2, encode.cpp only; token-inverse check and the stays set on the ref alone).
- 16:47:46 UTC: edg-backend reports 1 and 2 (hand-back; idle, resumable). Step 0 done: box.env (capped il4 edg4 work6 lint6
  audit4, base 4 for Step 0 outside the sum, window 32), scripts/box_lane.sh (per-lane jobs, quota, refusals of larger
  -j; self-test ok; shellcheck clean) and scripts/bootstrap.sh (CERASTES_BUILD_JOBS as ninja -j; unset = unchanged).
  Lanes: base/work/audit at 8ae0d0f2 built; il at the il-analyst's 15ef3b0bc4; edg at refs/tmp/e1e2f-edg01; lint at the
  lint-owner's e1e2f-lint02 (base binaries). df: 150G free. Round trip ~2.5 min. **Baseline** (base lane,
  build/e1e2f-base/): regen 7631/7631 .vpr+.map (84 s, -j4); VIR 3631 lowering + 586 rejection, 0 problems.
  Race: the lint-owner and edg-backend set up the lint lane concurrently (two cp -a); git status empty; lint-owner told
  to check its corpora. box_lane's self-test is not in check.sh (the preflight runs it; left so).
  **Step B (Q429)**: refs/tmp/e1e2f-edg01 = 5b10ba899c (parent 8ae0d0f2), encode.cpp only, 49 lines; proofs 1 and 2 hold
  (token-only in a literal; remaining 49 = expected set). Builds rc 0 in lane edg. Conditions 3-5 later on top of Commit 1.
- 16:47:46 UTC: **Job-count move back**: base 0, audit 4 (baseline done). Lint-owner told the baseline exists.
- 16:48:56 UTC: edg-backend report 3 (hand-back; idle): drafts in the worktree, uncommitted: internal/encoding.md §6 paragraph
  "The type witness"; dev/soundness.adoc one bullet; dev/testing.adoc a paragraph on lint_mutate.py and lintcmp.py and the
  full-check list item; scripts/check.sh two lines (test_lint_mutate.py, test_lintcmp.py after test_lint_viper.py).
  **Deviation (outside the budget, on the Mac):** edg-backend ran test_lint_mutate.py (24 OK) and test_lintcmp.py (12 OK)
  once on the Mac (python unit self-tests; the plan runs nothing on the Mac but compiles and docs).
- 16:51:59 UTC: il-analyst-1 (message, not hand-back): **snapshot refs/tmp/e1e2f-il02 (15ef3b0bc4) = W1+W2+W3**, five
  conditions run; VIR 3643 lowering / 586 rejection, 0 problems (base 3631/586); 12 e1e2w_* through the harness
  (--expect-passed 12); 726 self-test .vpr differ only by the witness, all .map identical. Entry names are Viper names
  (`p_p__0=struct_0_A`, `res=`, GB_ names). Lint-owner told to work from il02.
- 17:00:56 UTC: il-analyst-1 report 1 (hand-back): il02 = W1+W2+W3 (il01 not proved; il02m/il02p/il02p2 mutant/probe refs:
  never join). (a)-(e) ran: (b) 3643/586/0; (c) 12 passed (141 s box, load ~18); (d) 6536 identical, 726 .vpr differ
  only by the witness (stripped = base), all .map identical; (e) first-struct mutants fail 11 of 12 (the no-entry case
  unaffected, as it should). Sites: function() (bodiless branch same m), wf_method(), program_start_method(). VIR keeps
  no const/typedef (read). VIR_CASES_MIN 3631 → 3643 (edg-backend's, preflight).
  **Its questions** (to the advisor, batched with the lint-owner's measurement): Q-a `pf_` function heads get no
  witness (proposal: LFunction head_comment after result_tag; no existing text changes: the 81 pf_ heads over a Ref
  formal are scalar pointees); side fact: a pure function with reads(*p) on a structure pointer → exit 3 in lowering
  ("a struct has no cell fields of its own"), pre-existing, fail closed. Q-b typed heap views get entries (keep).
  Q-c a pointer leaf of a by-value structure parameter gets an entry (keep + a case); ghost formals of __wf get none.
  Q-d the lint rule "entry names no alloc_struct_ method": 298 of 737 self-test files have such an entry (the kit
  emits allocations only for local structures); C-level unknown → lint-owner to measure on C-level text.
- 17:00:56 UTC: il-analyst-1 resumed with Task 2 (Q429 classification of check.cpp 24 lines + 2 self-test lines; reading
  only; stop for my check). Lint-owner sent Q-d's facts and asked for the C-level measurement.
- 17:03:39 UTC: il-analyst-1 report 2 (Q429 check.cpp table): 24 check.cpp lines + 2 self-test comment lines. Checked by me:
  accepted (14 swap to M8; 2 stay; 4 two homes; 2 no row; 4 comments). Swap authorized as its own sub-step on il02.
- 17:05:16 UTC: il-analyst-1 report 3 (Q429 check.cpp): **refs/tmp/e1e2f-il03 = 9724ec1b** (parent il02), check.cpp only, 14
  lines token-only in literals; stays set = the 10 named; (a) compile+format clean; (b) VIR 3643/586/0; (d) 7286 files
  byte-identical to il02's. NOTE: the worktree's check.cpp holds il03's text (commits are composed from refs, not the
  worktree).
- 17:37:32 UTC: lint-owner-1 report 1 (hand-back with background work still running; 449k tokens: at the 450k replacement
  line → replace from its state file once that work ends). Tools done (lintcmp.py, lint_mutate.py; self-tests 12 and 26
  pass in the lane; 30 weakenings each killed). Reference of the base lint over 49,652 files (regen 0, vir 0, E1 363,
  E2a 321, E3a 32, E3b 612, S4 224, S5 8 = H5's counts; L3 75, C4 1, A1 72, A2 63). Corpora checked after the double
  cp: diff -rq clean, no zero-size .vpr. **The count:** 74 of 176 fixtures and 546 distinct self-test texts (123 tests,
  26 classes) need an entry; the worktree lint is RED (111 of 1448 self-tests fail). Rules written: witness form;
  "needs an entry" measured by blanking/raising allocation counts; combine per witnessed type; program_start under its
  head's types; question-380 counts from the root's witnessed type. On il02 vs base lint: 0 newly refused, 4 newly clean
  (the four two-type global units). Battery over the 12 e1e2w units: 0 regressions (details in report).
  **Its questions:** Q1 the record's "entry naming no alloc_struct_ method is refused" would refuse real text (740 of
  1787 il02 entries; 557 name a type that appears nowhere else) → written as "only where its group reads a table";
  the C-level split not measured. Q3 pf_ heads, hv_ ghost formals and pointer globals: no witness, rows read as before.
  Q4 the pre-witness corpora are refused for want of entries (10,741 new lines, all missing-entry; 0 newly clean).
  "Combine is looser for one case": in a witnessed group, loaded-pointer lines are cleared by ANY run.
  **Process:** ran on the box host's python 3.14.4 over raw ssh (no container at 17:00; container cerastes-e1e2-lint
  exists now: Up 52 min at 17:37), jobs ≤ 6 (box load 1.8 at 17:37). Analysis scripts ran once on the Mac (reading).
- 17:42:42 UTC: **advisor call 2** (batched: il-analyst Q1-Q4, lint-owner Q1, Q3, Q4 and the looser combine). Settled,
  logged as 430-434 (all fail closed, advisor's to settle):
  430 pf_ heads: edg-backend confirms the encoder rejects a structure-pointer parameter of a pure function; the lint
      counts table-reading groups rooted at a `function` formal over il02 and the W regeneration. If 0: no witness on
      function heads, the lint refuses such a group (no fallback), the record's `cerastes:result` sentence deleted, the
      witness noted for M4.5f1. If not 0: back to the advisor. (PENDING the count.)
  431 heap views and by-value pointer leaves keep their entries; __wf ghost formals none; in the record (done); il04 =
      one case for the by-value leaf on il02.
  432 an alloc-less entry refused only where its group reads a table; else form, declared root, no duplicate; no "type
      the file does not show". Condition: on the W regeneration no table-reading group has such an entry. Record
      amended (done).
  433 the looser combine NOT accepted: no line may clear on a weaker condition than the base lint gave it; loaded-
      pointer and hv_ lines clear only under their field type's run; proved by a mutant class (restate such a row at
      another declared type's count in a two-type unit, --base: 0 regressions). Blocks the LW snapshot.
  434 "no real file newly refused" over the W regeneration and il02 only (say so); "nothing newly clean" over all twelve
      stale corpora (the run stopped after five: L3 and C4 not yet run).
  For the successor: fix the 111 tests by giving each text an entry with its type passed explicitly; only the
  pre-approved "two-type globals refused" assertion flips (others by name); one more mutant class: a witness on a head
  that should have none (alloc_struct_*, a scalar-pointer formal). For LW: a table-reading group that survives both
  perturbations.
- 17:42:42 UTC: sent: edg-backend Task 4a (compose refs/tmp/e1e2f-j1 = base + il02 src/vir,src/viper + six tests + its
  scripts; regen + stripped vprdiff + VIR + rejections.py --base in lane work; copy regen into lane lint; 430's reading).
  lint-owner-1: stop its background run, bring its state file current, then stop (replacement at 450k). il-analyst-1
  Task 4: il04 = one by-value-leaf case on il02.
- 17:42:42 UTC: record 0064 item 17 amended for 431 and 432 (before the rule is final).
- 17:44:00 UTC: lint-owner-1's state file brought current (17:43 local file time; its own text says "~18:00 UTC", wrong);
  nothing of it runs on the box (ps: only other users' processes). Its reply was not delivered (one report per
  background cycle); stopped by TaskStop. **lint-owner-2 spawned** (agent a38c2eff2606a8f82; briefing
  briefings/lint-owner-2.txt: the plan's 14.3 + continue from the state file + rulings 430-434 + the successor items);
  runs through box_lane.sh in the lint container.
- 17:48:45 UTC: **edg-backend report 4 (joined proof, first half, j1)**: refs/tmp/e1e2f-j1 = 5946262b (base + il02 src/vir,
  src/viper + six tests + its scripts; src/backend = base). Lane work built (56 s), clean. **Run: regen** 7643/7643
  (67 s); stripped comparison: 0 missing, 0 .map differ (7631), 6194 .vpr identical, 1437 witness-only, 0 other;
  vprdiff.py agrees. **Run: VIR self-test** 3643/586/0; stripped: 2905 identical, 726 witness-only, 0 other.
  **Run: rejections.py --base** R3: identical (2720/4114, 25 s). Copied into lane lint: e1e2f-j1-regen, e1e2f-j1-vir.
  box_lane.sh fixed after j1 (a -j refusal edge; self-test extended); next compose takes the worktree's copy.
  **430 by reading:** no pf_ function can have a structure-pointer formal (pure_function_rules ~7420-7500 refuses with
  Diag::pure_function; read_forall_function has the same filter; only the self-test kit bypasses it). Lint-owner-2
  told; its count decides.
- 17:48:54 UTC: test-mutator resumed: Task 3, run the six new tests once, timed, on j1 in lane work (6 jobs, builds held).
- 17:55:14 UTC: **Run: the six new tests once, timed** (test-mutator report 3; lane work at j1, 17:49-17:54 UTC, capped table,
  load 4.7/10.1/10.6): lint_two_types_main.c verified+native-ok 22 s; _main_check check@L30 29 s; _main_index
  out-of-bounds@L32 (one row) 24 s; lint_two_types_atoms.c verified+native-ok 42 s; _atoms_post postcondition@L41 53 s;
  **_atoms_call precondition@L49: over 120 s, killed at 2:19 in c23 (c++20 not started): undecided** (fail closed).
  Section 4 rule 3: over 120 s → a smaller program or tests/long/ with a short twin, settled with the advisor. The
  test-mutator proposes a smaller twin (a callee owning one global array; one statement violates its requires).
  → advisor, batched (Q435).
- 17:55:37 UTC: il-analyst-1 report 4: **refs/tmp/e1e2f-il04 = f773713b** (parent il02; selftest_cases39.inc +25 only): case
  e1e2w_by_value_structure_pointer_leaf (head `method f_take__0(p_h__0_m0: Ref, p_h__0_m1: Ref, p_h__0_m2: Int) //
  cerastes:struct-types p_h__0_m0=struct_0_A`). (a)-(e) ran: 3644/586/0; 1 passed; 7286 identical to il02 + 2 new
  files; the leaf-dropping mutant fails only the new case. **Name reuse:** the name il04 had been used for unproved
  attempts (il04, il04a-d) and was re-pointed to the proved commit; the lane re-shipped as il04f (same commit). One
  attempt failed because edg-backend edited scripts/box_lane.sh mid-run; il-analyst now runs a private copy
  build/m4.5e1e2f/box_lane.il.sh. Part W lowering tree = il04; VIR_CASES_MIN 3644 at the preflight.
- (no entries 17:56-21:08: waiting on lint-owner-2; edg-backend, il-analyst and test-mutator idle.)
- 21:09:29 UTC: **window opened**: `scripts/box_lane.sh quota window` (box-quota.log line "2026-12-01 21:09:29 UTC quota
  window"; every lane 32). One test runner at a time still holds.
- 21:09:15 UTC: **lint-owner-2 report 2** (build/m4.5e1e2f/lint-owner-report-2.md; 510k tokens, 223 tool uses, 3.4 h;
  finished, nothing of it running). **Final snapshot refs/tmp/e1e2f-lint34 = 470f9fc0** (lint_viper.py md5
  d308c3e8…, checked here; scripts/ only: lint_viper.py +414/-?, test_lint_viper.py, lint_mutate.py, test_lint_mutate.py,
  lintcmp.py, test_lintcmp.py, scripts/testdata/** 79 modified + 2 new pairs in part_w).
  **Runs (lane lint, container, 6 jobs, one at a time):** self-test 1465 tests 0 failures (17 new WitnessTests);
  test_lint_mutate 33, test_lintcmp 12 green. lintcmp base 8ae0d0f2 vs lint34 over W regen (7643) + il02 (3643):
  0 files newly refused; newly clean = the 12 lint_two_types_* files + e1e2w_two_globals_a_then_b/_b_then_a/
  _wrong_value_fail + e1e2w_static_local_and_global (80 gone lines = the base's three two-type-global messages).
  All twelve stale corpora (49,652 files): 0 gone lines, 0 newly clean; 6,017 newly refused, all "no type witness
  entry names X". lint_mutate --base: 0 regressions in every class of R1 (737 witnessed VIR files, all classes, cap 30),
  R1b, R2b (737+1449, count- and loaded-restated, cap 12), R3b (24 two-type files, all classes, uncapped).
  **Counts: Q430 = 0** (function heads: 0 table-reading groups; pf_ methods: 236 groups, 0 read a table);
  **Q432 = 0** (the alloc-less message fires 0 times over 11,286 files).
  Tool fix found by reading: count_positions read `offset_of(x) == 0` as a count (267 of R1's count-restated); fixed,
  test + two weakenings added; R1b/R2b are the rerun.
  **Open points it raises (→ advisor, batched with Q435):** (1) member_array_counts (bound-local body rows) is still a
  union over the unit's allocations: a formal's body rows at another type's count lint clean (equal to base; pinned
  test); in Part W's scope? (2) witness-added-formal: an entry on a scalar- or pointer-to-pointer formal accepted (394
  of 395 clean; can only narrow; 0 regressions); accept as admission? (3) 430's "refuse a table-reading group rooted at
  a `function` formal" NOT built: no lint rule reads a table inside a `function` body, so it could never fire;
  predecessor's draft removed as dead code. (4) the hv_ half of 433 NOT built: an hv_ line naming no
  `.v_ptr_struct_T` has no type in the file (431 gave __wf ghost formals no entry); clears as in the base.
  (5) 433's loaded-type condition is proved by a synthetic twin only (0 real loaded-restated mutants in multi-variant
  units). (6) 181 clean witness mutants that state a count were not opened → audit LW's list. (7) **26 fixtures were
  given entries by hand although their C sources exist** (plan §8: "regenerated from source where a source exists"):
  it asks that edg-backend regenerate them and compare (strip-equal and entries equal).
  Disclosures: host python 3.14.4 over raw ssh for match_fixtures.py, match_w.py, first count_430.py (deviation, like
  lint-owner-1's); four fixture-writing scripts ran on the Mac (saved); processes it killed: two pkill in its own
  container (lintcmp at lint25, uncapped lint_mutate after 45 min), the predecessor's stray waiter pid 3198754 on the
  box host, a stray `sleep 600` on the Mac.
- 21:10:26-21:18:15 UTC (between two `date -u` readings): **advisor call 3** (batched: Q435 + lint-owner-2's seven open points). Rulings (to be logged as 435-440 in
  handoff §8): **435** withdraw atoms_call as undecided (no in-place edit), a NEW twin under a new name (both globals of
  both types in the unit, the callee owns one array), row registered before its one run; over 120 s again → drop it
  (atoms_post twins atoms.c). **member_array_counts**: not waived; if the receiver of the pinned n=8 case's body rows is
  the witnessed formal itself, the plan sentence covers it → build it before LW in one bounded slice (per-fact pattern
  of lint_contract_length_counts; a real file still newly refused after one fix → back to lint34 + owner question,
  default S9); if a local typed by the text → residue to S9 + owner question. **witness-added-formal** accepted as an
  admission (record item 17 "What it does not do"); LW looks for a reader where an entry's presence takes a looser
  path. **430 on function heads**: the refusal cannot fire, the earlier wording withdrawn; pf_ method rule stands; delete
  the record's cerastes:result sentence; rewrite the 430 draft; M4.5f1's row in plan.md gains the witness and the lint's
  reading of function clauses; LW probe: a function with a wrong-count member fact, refused or clean? **433's hv_
  clause** withdrawn (needs ghost-formal entries 431 denied; as built no weaker than base); draft rewritten + an owner
  question (unsound in kind, equal to base). **181 unopened mutants** → LW with a mechanical split (only a count
  directly on member(<witnessed root>, k) is a candidate; not through a load, not in program_start). **26 hand-edited
  fixtures**: edg-backend emits each source, compares head-line entries per method, no overwrite, before the snapshot.
  Mechanics: a lint or fixture edit goes to a fresh lint-owner (lint-owner-2 at 510k); any lint_viper.py edit voids
  every "final" proof → all rerun on j2; record item 17's refusal list must match the lint (a witness on another head, a
  non-Ref root, "no single run holds them all"); admissions 4 and 5 grouped with the residue into one owner question.
  Gaps the advisor named: (a) plan §8's "ensures-false battery over the two-type units: 0 clean" not in report 2;
  (b) LW's extra class: a C program whose witnessed group loads a pointer of a colliding type, emitted in both modes,
  base vs lint34 (refused by lint34 only = a real file newly refused = blocks).
- by 21:18:15 UTC: **(a) read from the lane** (build/e1e2f-lint-ref/bat3b.{trusted,contracts}.tsv): ensures-false CLEAN 81
  (trusted) / 457 (contracts), ALL in f_* methods (user C functions: bodiless declared ones in trusted scope, verified
  ones in contracts scope); **0 in alloc_*, zero_arr_*, copy_arr_*, program_start**. Audit L3's battery
  (internal/pending/m4.5e1e2e/tools/audit-L3/ensfalse.py) mutates only those trusted kinds, so by L3's definition the
  figure is **0 clean**. (An `ensures false` on a declared C function's contract is the user's own trusted contract.)
- by 21:18:15 UTC: member_array_counts: the pinned case (lint34 test_lint_viper.py:10559) has its body rows over a LOCAL
  `ma_0` bound by `ma_0 := loc(member(p, 1), 0)` to a member of the witnessed formal p (entry p=struct_0_S); rows at 8
  (struct U's count) lint clean. Neither of the advisor's two branches exactly: the receiver is a local, but its count is
  fixed only through the witnessed formal (the text cannot type it) → reconcile call.
- 21:18:15 UTC: sent edg-backend Task 5 (the 26 fixtures: emit at j1 in lane work, compare head-line entries per method, no
  overwrite; report 5). Sent test-mutator Task 4 (Q435: withdraw atoms_call to build/m4.5e1e2f/withdrawn/, a new twin,
  row registered first, one timed run both modes; snapshot ref refs/tmp/e1e2f-tm01 of its tests; report 4).
- 21:18:15-21:20:58 UTC: **advisor call 4** (reconcile, member_array_counts): the deciding test is whether only the witness can fix
  the count; `ma_0 := loc(member(p, 1), 0)` is such a local → covered by the plan sentence ("every reader of a
  formal-, result- or global-rooted group takes its table from the entry"), unless the approved plan §7 names bound
  locals or member_array_counts as out of reach. **Checked:** plan §7 (lines 600-607) names neither; it says the
  per-variant runs stay "only for roots no entry can cover (a local, a loaded pointer)", and a local bound to a
  witnessed formal's member is not such a root (its chain ends at p). Only lint34's test comment calls it an admission
  of the record, and record item 17's "What it does not do" does not list it. → **BUILD** by a fresh lint-owner-3 in one
  bounded slice with a stop time (scope: locals whose binding chain ends at a root with an entry, count = that type's
  own allocation at that path and index; every other chain keeps the union). Proof: the pinned n=8 case flips to refused
  by name; twins on real witnessed text (entry renamed, entry dropped) refused; lintcmp 0 real files newly refused; the
  report says the battery cannot see body rows (twins only). Bail-out: one fix; a real file still newly refused → back
  to lint34 + owner question (default S9). Fixture corrections from edg-backend's report 5 land in the same snapshot.
  j2 is composed only after that snapshot; every "final" proof reruns on j2.
- 21:20:58 UTC (logged): **correction of the (a) entry above** (from build/m4.5e1e2f/lint-owner/data/battery3b.{trusted,contracts}.log
  and the lane tsv): ensures-false over the 24 two-type files, trusted scope: alloc_struct_ **0 of 336**, program_start
  **0 of 430** (L3's kinds: 0 of 766), f_ 81 of 86, all 81 base_clean=True (equal to base). Contracts scope:
  alloc_struct_ 0 of 336, program_start 0 of 430, f_ 457 of 493; 172 base_clean=True, the other 285 are exactly the
  mutants of the 16 files the base refuses unmutated (lint_two_types_* 270, e1e2w_static_local_and_global 12,
  e1e2w_two_globals_* 3); 0 regressions. The clean f_ ones replace rows the encoder wrote (in bodiless declared
  functions: audit C4's known finding, "`ensures false` in place of any `ensures` row is clean"; in verified methods
  Silicon checks the body against it). Withdrawn: my earlier reason "the user's own contract".
- 21:20:58 UTC (logged; its run was at 21:19 UTC): **test-mutator report 4** (build/m4.5e1e2f/test-mutator-report-4.md): atoms_call withdrawn, undecided
  (> 139 s), moved unedited to build/m4.5e1e2f/withdrawn/. **New twin tests/memory/negative/lint_two_types_atoms_one_call.c**,
  row `error precondition @ L46` (c23, c++20; twin lint_two_types_atoms.c) registered before its run; one edit from the
  positive (main writes gq[0].a[1] = 9 before peek_q(), whose requires says gq[0].a[1] == 3); both globals of both types
  kept. **Run: PASS both modes, 43 s** (lane work, snapshot refs/tmp/e1e2f-tm02 = dd64ebc8a = j1 with the swap, no
  rebuild, 21:19 UTC, window table). **Small deviation from the ruling's wording:** the callee's one atom is
  `reads(gq)`, not `owns` (the positive's existing callee, so the twin stays one edit from a verified program); the
  ruling's purpose (one atom consumed at the failing call in a two-type unit) holds. Accepted, listed.
  **Snapshot refs/tmp/e1e2f-tm01 = 63ea0900** (on 8ae0d0f2, temporary index; exactly the six lint_two_types files,
  256 insertions; blobs cmp-equal to the worktree's). test-mutator-1 idle (158k).
- 21:21:33-21:22:38 UTC: **lint-owner-3 spawned** (agent a179208a563c2e272, subagent type test-mutator as its predecessors;
  briefing briefings/lint-owner-3.txt; state lint-owner-state.md; reports 3 (phase A) and 4 (phase B)). Phase A: the
  bound-local reader for locals whose binding chain ends at a witnessed root, the fixture corrections from
  edg-backend's report 5, self-tests green, snapshot lint35+; **STOP TIME 23:30 UTC** (then back to lint34 + owner
  question, default S9). Phase B: every "final" proof rerun on j2's outputs + the plain lint over j2's outputs.
- by 21:23:15 UTC: **record 0064 item 17 amended** (before lint-owner-3's code, invariant 6): the cerastes:result sentence
  replaced by "a Viper function gets no comment" + question 430's settlement (witness on function heads and the lint's
  reading of function clauses: M4.5f1); the refusal list completed to match the lint (a non-Ref root; the comment on
  any line other than a C-built method's or program_start's head); question 433's combine rule (one run holds the
  root's type and every loaded pointer's type; "no single table's run holds them all" refused); the per-fact
  length-fact reader; **question 436 (the bound local)** written as being built; "What it does not do" lists the
  admissions (form-only entries of groups that read no table; question 437's entry on a scalar/pointer-to-pointer
  formal; __wf ghost rows; question 380's (index, count) key; renames between non-colliding tables; Rule A's 1;
  pointer globals and locals).
- 21:23:32 UTC (logged): **edg-backend report 5** (build/m4.5e1e2f/edg-backend-report-5.md): **all 26 hand-edited fixtures'
  entries equal the j1 emission on every method** (sources all found; real_twotypes_e1/e2 from audit-L3/pe/). Strip-equal
  22 of 26; the 4 others differ by older encoder text (alloc_struct_ comment "type U" vs "type struct U"; per-cell
  initial-value rows in real_gu_contract_global), not by entries. **Run:** one emission run, 3 s, lane work at the j1
  build (lane HEAD dd64ebc8a = j1 + test files only; build/cerastes not rebuilt), verify --keep-vpr with the
  silicon_timeout self-test hook (no Silicon). Its times "21:20 to 21:35 UTC" are its own reading (the box clock;
  my date -u at its hand-back was ~21:24). Its cmp.py ran on the box host's python (reading only; listed with the
  other host-python runs). Told lint-owner-3: A2 has no corrections. edg-backend-1 idle (346k).
- 21:25:51 UTC (logged): **edg-backend report 6** (build/m4.5e1e2f/edg-backend-report-6.md): encoding.md §6 and soundness.adoc
  aligned with the amended record item 17 (430, 432, the refusal list, 433, 436, a pointer to "What it does not do");
  testing.adoc unchanged (read, no contradiction); check.sh VIR_CASES_MIN 3631 → 3644 (line 106; check.sh runs
  test_lint_viper.py, test_lint_mutate.py, test_lintcmp.py at lines 86-88). **refs/tmp/e1e2f-edg02 = c8432a3a** (on
  8ae0d0f2, temporary index; six files, blobs cmp-equal to the worktree's; box_lane.sh --self-test ok; shellcheck
  clean). No box run. edg-backend-1 idle (359k) → next Task 4b on j2.
- 21:25:51 UTC: **plan.md** (mine): M4.5e2's row "No seam" (question 427, the owner's words), its homes in the table and
  M4.8's needs drop M4.5e5; M4.5f1's row gains the witness on function heads and the lint's reading of function clauses
  (question 430). Auditor LW briefing drafted: briefings/auditor-LW.txt (brackets to fill at j2).
- 21:26 UTC: build/m4.5e1e2f/compose.sh written (mine): composes a joined tree from snapshot refs on 8ae0d0f2 with a
  temporary index, refuses a path two refs change, takes my own files from the worktree by name. Trial ref e1e2f-jtest
  made and deleted (its src/tests against j1: only the il04 case and the twin swap, as expected).
- 21:27:13 UTC: **refs/tmp/e1e2f-j2a = ae2b1a9c** (compose.sh: il04 + tm01 + edg02 + lint34 + record 0064 from the
  worktree; 123 files, +6784/-238). Shipped to lane audit (status clean), **built** (58 s, window table).
- 21:28:23 UTC: audit worktree .claude/worktrees/m4.5e1e2f-audit created (detached at j2a; this session's).
- 21:29:14 UTC: **soundness-auditor LW spawned** on j2a (briefing briefings/auditor-LW.txt: the plan's list verbatim + 8
  items: a table-reading group that survives both perturbations; the colliding-loaded-pointer C program, both modes,
  base vs new lint (blocks if a real file is newly refused); 437's entry presence taking a looser path; 430's function
  probe; the 181 mutants by a mechanical split; 436's delta; record item 17 against the lint; Q429 as a separate subject).
  **Deviation (timing):** the audit starts before lint-owner-3's bound-local snapshot, on j2a = lint34; the delta
  (one reader in lint_viper.py and its tests) is sent to the same auditor in the same round when it exists. Reason:
  waiting would idle the audit up to two hours; lint_mutate cannot see body rows, so the battery the auditor
  reproduces does not depend on the delta. j2 (the final joined tree) is still composed only after the snapshot, and
  every "final" proof reruns on j2 (the advisor's order kept).
- ~21:57 UTC (hand-back; logged 21:58:20): **lint-owner-3 report 3** (phase A; build/m4.5e1e2f/lint-owner-report-3.md; 224k, 35
  min). **refs/tmp/e1e2f-lint39** (lint_viper.py md5 bd13cec9…, +35; test_lint_viper.py +134; tools and testdata
  unchanged; lane lint clean). A1 built: bound_locals types a bound local's root by its entry (formal/result of f_*/pf_*,
  GB_ on program_start), count from that type's own alloc_struct_ at path and index; entry naming a type with no
  alloc_struct_ → refused; else the union. **Beyond the brief (accepted, tightening only, listed):** a local that is a
  plain copy of a witnessed formal is typed too. A2: no fixture changes (report 5). A3 **ran** in lane lint at lint39:
  test_lint_viper 1471 OK, test_lint_mutate 33 OK, test_lintcmp 12 OK. Proofs: (i) the pinned n=8 case flips to
  refused (renamed test_a_members_count_is_the_literal_of_the_roots_own_types_allocation; other assertions named in
  its §2); (ii) **twins on real text impossible**: the count is read only for from-0 non-acc rows; shadow run over 11,286
  files: 211 bound locals get another count, 0 consulted by any row; hand-built one-edit twins (renamed, bogus type,
  dropped) all refused; (iii) **ran** lintcmp base vs lint39 over j1-regen (7643) and j1-vir (3643): 0 newly refused,
  newly clean 12 + 4 (the same 80 gone lines as report 2); (iv) twins only (lint_mutate cannot see body rows).
  Weakening check: witnessed_type → None fails 9 of 14 BoundLocalRowTests. **New admission found (unsound in kind,
  equal to base):** pointer-form rows (offset_of(t) <= k < offset_of(t) + N) and marked acc rows over a bound local are
  tied to no count of the root's type (e1e2f_nested_member_counts: + 2 → + 4 lints clean); pinned as an admission
  test. **My decision (no advisor call):** residue → S9 + owner question **438** (no reader exists for those rows; tying
  them is a new rule over count rows, not "a reader taking its table from the entry"); the auditor asked to judge it.
- 21:57:41 UTC: record 0064 item 17: 436 as built (copies of a formal; the from-0 rows only; 0 real rows read it) and the
  pointer-form admission (question 438) in "What it does not do".
- 21:57:47 UTC: **refs/tmp/e1e2f-j2 = 14953034** (compose.sh: il04 + tm01 + edg02 + lint39 + record; against j2a: the
  record, lint_viper.py, test_lint_viper.py only).
- 21:58:20 UTC: sent edg-backend Task 4b (j2 in lane work: build; regen + stripped comparison vs baseline; VIR output +
  stripped comparison; rejections.py --base; copy outputs to lane lint as e1e2f-j2-regen/-vir; report 7). Sent the
  auditor the delta (lint34 → lint39, j2, report 3, question 438 to judge). lint-owner-3 waits for j2's outputs
  (phase B).
- 22:01:45 UTC (logged): **edg-backend report 7 — the joined proof on j2** (build/m4.5e1e2f/edg-backend-report-7.md; lane work,
  window table, 32 jobs; 369k). Lane at 14953034, clean; build rc 0, 49 s. **Run: regen** 7643/7643, 27 s: stripped
  comparison vs baseline (lane base build/e1e2f-base/regen): 0 missing, 0 .map differences (7631), 6194 .vpr identical,
  1437 witness-only, 0 other, no comment off a head line; vprdiff agrees (1437 "differs: vpr", none "map"); only in j2:
  the six lint_two_types tests (12 programs); vprdiff j1 vs j2: 7641 identical, only the twin swap → the six tests not
  rerun (rule 2). **Run: VIR self-test** 3644 lowering, 586 rejection, 0 problems; stripped vs baseline: 2905 identical,
  726 witness-only, 0 other, 0 map; vs j1: 3643 identical + the new case. **Run: rejections.py --base** 2720 runs, 4114
  lines, identical (14.6 s). Copied to lane lint: e1e2f-j2-regen (7643), e1e2f-j2-vir (3644). Box load ~6-7.
- 22:01:45 UTC: lint-owner-3 told to start phase B (all final proofs on lint39 over j2's outputs; report 4).
- 22:44:46 UTC (logged): **lint-owner-3 report 4 — phase B on j2 at lint39** (build/m4.5e1e2f/lint-owner-report-4.md; logs
  lint-owner/data/B/; finished 22:43 UTC by its reading; window table, 32 jobs, one run at a time; lint md5 bd13cec9 on
  every run). **Ran:** self-tests 1471 / 33 / 12 OK. lintcmp base vs lint39 over j2-regen + j2-vir (11,287 files): 0
  newly refused; 80 gone lines = the base's three two-type-global refusals in 16 files (12 regen incl. atoms_one_call,
  4 VIR), newly clean exactly those. Stale corpora (49,652): 0 gone lines, 0 newly clean (6,017 newly refused, all
  "no type witness entry names X"). **Plain lint over j2: 7,643 regen + 3,644 VIR files, 0 problems** (the joined
  proof's lint half). lint_mutate --base: 0 regressions in every class of R1 (738 files), R2b (2,187), R3b (24); R3b's
  tables byte-identical to report 2's; R1/R2b moved only by sampling (seed plus path; controls on report 2's own
  directories reproduce report 2's tables exactly). Not run: the 181 mutants (LW's), the other classes on the 1,449
  regen files (as in report 2). Open: question 438 (pointer-form rows). lint-owner-3 idle.
- ~22:53 UTC (hand-back; saved 22:55:46): **audit round LW report** → build/m4.5e1e2f/auditor-report-LW.md (341 lines; from
  the lane's report.md); probes copied to build/m4.5e1e2f/audit-LW/ (12 MB; the corpora copies regen/, vir/, wregen/,
  wvir/, base/, j2/ left in the lane). Auditor 465k, finished; ran 21:29-22:53 UTC. **No wrong program that verifies;
  no internal error; no rejected form accepted.** Findings:
  **1 BLOCKING** — the 433 combine refuses VERIFIED programs: x3_global.c / x4_global_zero.c (struct Q {n; a[2]},
  struct P {struct Q *q; a[3]}, a static P global pointing at / zero-filled; both verify in c23 and c++20; base clean;
  j2a and j2 refuse one program_start line "no single table's run holds them all"). Each of the two runs reports 0
  problems; cause: loaded_types (11324) counts program_start's initial-value row `....v_ptr_struct_0_Q == null` as a
  load; the combine judges every program_start group, while an f_ group is judged only when some run reports a problem.
  No test has the shape, so "0 real files newly refused" did not see it. Fix options (its): count a load only where the
  group uses the loaded pointer as a block root, or apply the loaded-type condition only to a group some run refuses;
  pin x4 as a twin.
  **2 SHOULD-FIX** — a table-reading group survives both ablations (y1_arrays_beside.c: local arrays of A and B beside
  fa(struct A *p)/fb(struct B *q)): alloc_arr_struct_struct_0_A restates len(member(…,1)) == 2, and _ablated_texts
  perturbs only alloc_struct_* clauses, so the entry can be dropped (M0) and even dropped with the rows restated at B's
  count (M2) and the lint stays clean (base clean too: not a regression). Falsifies record item 17's "a dropped entry …
  is a refusal" and the plan's "an entry dropped … refused". 0 such holes in the corpora. Fix: ablate every allocation
  method that states len(member(…)), or count a direct len(member(<root>,k)) == N (N≠1) as reading a table.
  **3 SHOULD-FIX** — record says a pf_ definition-check method "is read like the others"; the lowering's wf_method
  writes a witness there (self-test kit only); the lint refuses a witness on any pf_ head (fail closed; 0 in 11,287
  files). Record or lint to change before M4.5f1.
  **4 NOTE** — 438 (pointer-form rows) is a lint admission, not a wrong-program risk (asserts add no assumption;
  invariants are checked at entry/preservation; 0 exhale/inhale/assume rows over such locals); agrees with S9. Record
  correction: 26 from-0 non-acc rows stand over COPIES of a witnessed formal (read by the copy branch at the union's
  count; no verdict moves) — the record's "no real row of that form" holds only for direct roots.
  **5 NOTE** — copy of a copy and load chains keep the union (equal to base; record should list copy-of-a-copy).
  **6 NOTE** — hv_ ghost-formal entries accepted by the form rule and ignored (list it); repoint-table.md row 2303's
  text stale ("swap to M8 | inferred"; the code left it, correctly); cerastes_old as a quantifier argument read as
  question 248 → M8 in the table, argued not settled by plan.md.
  Verdicts: plan's list all HOLD (witness shapes ran incl. const, typedefs, result, static locals, struct**, int*,
  by-value leaf; no method missed; stripped comparison on ALL files reproduced; battery reproduced; extended with all
  six witness classes on the regen files and a two-edit class: 0 holes outside y1; 357's boundary holds; fixtures on a
  sample of 5). Items: 1 DOES NOT HOLD (finding 2); 2 DOES NOT HOLD, blocking (finding 1); 3 holds (0 "refused without,
  clean with" over 639+144 / 2348+508 mutants); 4 clean, no rule decides (acceptable: Silicon checks function pre/post);
  5 holds; 6 (a)(b) hold, (c) admission; 7 findings 2/3 + two missing admissions; 8 (Q429) HOLDS (49 + 14 lines, one
  token each: 48+14 M4.5e2→M8, 1 →M4.5e4 at 15690; no condition changed; two-home and staying literals unchanged).
  Not reproduced by it: stale corpora, R2b, 430/432 counts, lint-owner-3's 211/0, rejections --base, the six tests.
- 22:56-22:59 UTC: **advisor call 5** (the audit's findings). Rulings: **finding 1** (fail closed; blocks Commit 1): test
  both candidate fixes on two more shapes emitted by edg-backend ((A) x4's unit + static struct P gpa[2]; (B) a struct P
  *p formal under owns(*p) whose contract compares p->q without dereferencing); if either is refused only by the new
  lint under (b), build (a) (a load = the pointer used as a block root); the root entry's own run still clears every
  line; the 433 twin stays refused; program_start 0/238 and 0/430 unchanged; pin x3/x4 as clean fixtures. **Finding 2**
  (unsound in kind, equal to base): TAKE now: extend the ablation to the structure-typed allocation methods the count
  readers pin from (not shape reading); proof y1 M0, M2 refused, M1 still refused, lintcmp 0 newly refused; if not clean
  in one attempt → cuts Part W's stated proof → owner. **Finding 3** (fail closed): record only (a pf_ head takes no
  witness; its table-reading groups are refused); check encoding.md. Mechanics: record before code; one bounded slice
  for both fixes with a stop time; phase B once on that snapshot with the auditor's x/y/w texts as an extra lintcmp
  corpus; j3 needs no regeneration if git diff j2 j3 -- src tests is empty; the re-audit by a FRESH auditor (the first
  at 465k): the delta plus the two new shapes through Silicon; notes 4-6 into the record now; correct "in no real file"
  in the 433 draft and the commit message; cerastes_old at check.cpp 3107 / encode.cpp 15359: cite plan.md's row or list
  for the owner.
- 22:59:55 UTC: **record 0064 item 17 amended** (before the lint code): pf_ heads take no witness (finding 3); the
  ablation covers alloc_struct_, alloc_arr_struct_, zero_arr_struct_ (finding 2); a load = a pointer used as a block
  root, a value row loads nothing (finding 1, option (a)); 436's sentence corrected for copies (note 4); copy-of-a-copy,
  other-local and load chains keep the union, hv_ entries accepted and ignored (notes 5, 6).
- 23:00 UTC: the auditor's x, x2, y, y2, w texts copied (my ssh cp, files only) from lane audit to lane lint
  build/e1e2f-lw-probes/ (23 .vpr). Sent edg-backend Task 8 (emit (A), (B), x3, x4 in both modes at j2, emission only;
  copy to lane lint build/e1e2f-lw-shapes/; report 8). Sent lint-owner-3 the slice for findings 1 and 2 (STOP TIME
  00:30 UTC; report 5; then phase B again or a fresh instance).
- 23:01:13 UTC: drafts corrected: 430 (pf_ heads), 433 ("in no real file" withdrawn; finding 1), 429 (cerastes_old at
  check.cpp 3107 / encode.cpp 15359 read as plan.md's "(d) Quantifiers, the rest: memory-reading arguments", M8;
  listed for the owner). Auditor LW finished (465k).
- 23:02:33 UTC (logged): **edg-backend report 8** (build/m4.5e1e2f/edg-backend-report-8.md): shape A (x4's unit + static struct
  P gpa[2]; program_start head GB_gp__0=struct_1_P GB_gpa__1=struct_1_P) and shape B (peek(struct P *p) under owns(*p),
  p->q == NULL in requires, p->q == cerastes_old(p->q) in ensures; heads p_p__0=struct_1_P) written; A, B, x3, x4
  **emitted** at j2 in both modes (one run, 2 s, lane work, silicon_timeout hook; no Silicon); 8 pairs in lane lint
  build/e1e2f-lw-shapes/ with the sources; sources on the Mac in build/m4.5e1e2f/lw-shapes/. lint-owner-3 told. Sent
  edg-backend Task 9 (encoding.md for the LW amendments; edg03). edg-backend 382k.
- 23:03:11 UTC (logged): **edg-backend report 9**: encoding.md §6 gains (a) pf_ heads take no witness, (b) the ablation over
  alloc_struct_/alloc_arr_struct_/zero_arr_struct_, (c) a load = a block root; soundness.adoc unchanged (no
  contradiction). **refs/tmp/e1e2f-edg03 = b77205c3** (against edg02: encoding.md +3/-3 only; checked here). Kept the j2
  outputs in lanes work and lint as the new baseline if j3's src/tests equal j2's. No box run.
- ~23:50 UTC (hand-back; logged 23:52:33): **lint-owner-3 reports 5 and 6** (findings 1 and 2; phase B on lint42; 362k).
  **refs/tmp/e1e2f-lint42** (lint_viper.py md5 e827f39f…; tools unchanged; lane lint clean). **Finding 1: fix (a) alone**
  (ran: shape A, x3, x4 clean under base, refused by lint39 only, clean under (a); shape B clean under all three → (b)
  not built): loaded_types counts a load only as the first argument of member( or block_of(; value rows, offset_of(,
  acc( cells load nothing; the root entry's own run still clears every line; test_433 unchanged and green. Fixtures
  part_w/e1e2f_lw_{x3_global,x4_global_zero,shape_a_global_array,shape_b_formal_compare} clean; refused twin: x3's gq0
  rows at 3 cells (a first twin on x4's gp linted clean — a group that reads no table — and was discarded). **Finding
  2:** _ablated_texts perturbs alloc_struct_*, alloc_arr_struct_*, zero_arr_struct_*; y1 clean, M0 and M2 now refused,
  M1 still refused; y2 unchanged. **Proofs ran on lint42:** self-tests 1477 / 33 / 12 OK; weakening checks (revert
  loaded_types: 5 fail; revert ablation: 2 fail). lintcmp base vs lint42 over j2-regen + j2-vir + lw-probes + lw-shapes
  (11,318 files): 3 newly refused = y's M0, M1, M2 (intended); 10 new lines in x6/x7, which the base already refuses
  (no status change); j2-regen + j2-vir alone: 0 newly refused, 0 new lines, the same 80 gone lines. Plain lint over
  j2: 11,287 files, 0 problems. Stale corpora: 0 newly clean; newly refused 6,017 → 6,048 files (all "no type witness
  entry names X"; the wider ablation). lint_mutate --base: 0 regressions in R1, R2b, R3b; R3b program_start 0/238 and
  0/430 in both scopes; R2b = lint39's; R1 moved only as intended (witness-type-bogus clean 852 → 837,
  witness-comment-dropped 781 → 766: the 30 newly refused are units with a local array of structures beside the
  formal); witness-added-formal 396 → 397 clean (finding 1 removed the one refusal that held it). Not rerun by it: the
  auditor's twoedit.py. Noted: x6 and x7 verify but the lint refuses them, base and new alike (S9 or M8).
- 23:51 UTC: **refs/tmp/e1e2f-j3 = c7b40662** (compose.sh: il04 + tm01 + edg03 + lint42 + record). **git diff j2 j3 --
  src tests: empty** → j2's outputs (report 7) stand; no regeneration. Against j2: 14 files (record, encoding.md,
  lint_viper.py, test_lint_viper.py, five fixture pairs).
- 23:52:08 UTC: j3 shipped to lane audit (build --fast: no work), audit worktree moved to j3.
- 23:52:33 UTC: **soundness-auditor LW2 spawned** (fresh; briefing briefings/auditor-LW2.txt: the delta j2 → j3; x3, x4, A,
  B through Silicon; y1's mutants; twoedit.py rerun on lint42; the record's amended sentences; 357's boundary).
- 23:52:58 UTC: **refs/tmp/e1e2f-j3q = b8c7c82c** (parent j3; temporary index; + encode.cpp blob of edg01 and check.cpp
  blob of il03, checked: il02's and j3's check.cpp and j3's encode.cpp equal the base's; +63/-63). Sent edg-backend
  Task 10: Q429's proofs 3-5 on j3q in lane work (regen vprdiff vs j2's outputs empty; VIR identical; rejections.py
  --base identical) + proofs 1-2 re-read; in parallel with the re-audit (they depend on src only, which the lint fixes
  do not touch).
- ~23:56 UTC (hand-back; logged 23:55:55): **edg-backend report 10 — question 429's proofs on j3q** (lane work, window
  table; build rc 0, 17 s). **Run: regen** 7643/7643 (26 s): vprdiff vs build/e1e2f-j2/regen "7643 identical, 0
  differences" (no .vpr, no .map). **Run: VIR** 3644/586/0, vprdiff vs j2's "3644 identical". **Run: rejections.py
  --base** 2720 runs, 4114 lines, identical (13.9 s). Proofs 1-2 re-read on j3q's blobs: encode.cpp 49 lines token-only
  in literals, M4.5e2 left on exactly the 49 expected lines (23 stays, 7 two-homes, 6 no-row, 13 comments); check.cpp 14
  lines token-only, all to M8 (the table's swap set), M4.5e2 left on 10 lines = stays 2 + two-homes 4 + no-row 2 +
  comments 2. Lane work left at j3q.
- 23:55:55 UTC: **preflight started** (plan section 4) on j3q: edg-backend Task 11 (format.sh --check, py_compile,
  box_lane.sh --self-test, VIR_CASES_MIN, check.sh's "edg configuration" and "walker oracle" steps in lane work;
  build_docs.sh and check_doc_examples.py (source and --html) on the Mac); test-mutator Task 5 (--check-headers,
  mutate.py --validate, test_run_tests.py, the 13 e1e2w cases through run_tests.py --expect-passed 13). The lint items
  (lint self-tests, the lint over the regeneration and the VIR output) are lint-owner-3's phase B on lint42 (report 6),
  after the last fixes; not rerun. edg-backend 399k (near its limit: a fresh instance takes any task after this one).
- 23:57:49 UTC (logged): **edg-backend report 11 — preflight share** (lane work at j3q, ~23:56 UTC, 44 s; Mac docs). **Ran:**
  bash -n and shellcheck scripts/*.sh clean; format.sh --check "96 files conform"; py_compile rc 0; VIR self-test with
  check.sh's comparison: 3644 stated, 586, 0 problems, VIR_CASES_MIN 3644 → VIR-COUNT-OK; check_edg_config.sh ok;
  check_edg_options.sh 386 options match; check_vlibc_headers.sh 4 compilations clean; walker_oracle.py 136 goldens,
  1924 facts, 0 failed. **box_lane.sh --self-test: rc 1 in the lane container** (no git identity: its real-snap case
  dies in git commit-tree; the base's script fails identically there; passes with an identity set and on the Mac, where
  the tool runs; not a check.sh step) → accepted as passing on the Mac; noted. Mac: build_docs.sh rc 0, no warning;
  check_doc_examples.py OK (26 pages, 392 examples, 0 problems) and --html OK (27 files, 0 problems).
- 00:13:10 UTC (logged): **test-mutator report 5 — preflight share** (lane work at j3q, 23:56-00:12 UTC, window table, load
  ~8; outputs build/m4.5e1e2f/pre/). **Ran:** --check-headers 6824 of 6824 ok (1 skipped: differential/verifast), 12 s;
  mutate.py --validate rc 0 (374 tests, 12864 mutants, 860 equivalents), 7 s; test_run_tests.py 1287 tests OK
  (skipped=1), 958 s; run_tests.py --pr-base= --expect-passed 13 over the 13 e1e2w cases: 13 passed, 0 failed (both
  _fail cases included), 17 s. **The preflight is complete and green** (with edg-backend report 11 and lint-owner-3's
  phase B on lint42, report 6), pending only the re-audit.
- 00:40 UTC (hand-back; saved 00:41): **re-audit LW2** → build/m4.5e1e2f/auditor-report-LW2.md (from the hand-back; no
  file in the lane); probes → build/m4.5e1e2f/audit-LW2/ (twotype/ copy left in the lane). Auditor 352k, finished; ran
  23:52-00:39 UTC. **No wrong program that verifies; no internal error.**
  **1 BLOCKING (a second finding in the 433 rule after its fix):** r3/r3c/r3d (fra(struct A *p, struct C *c) with
  owns_range(p, 2), owns(*c), owns(*c->q); struct C { struct B *q }; A and B collide) VERIFY in both modes, base
  clean; lint42 AND lint39 refuse "no single table's run holds them all". Runs {B}, {C} refuse A's range rows (13 each),
  so the group is judged; two rows of p's group that read no table (a liveness-amount assert, a framed read's guard)
  use c->q's blocks as roots → load B. Fix (a) does not close the class. Its rule: clear a group when the root's own
  run clears every line and each loading line is clean in a run holding its loaded type (r3d meets it); or measure the
  load by ablation. **2 SHOULD-FIX:** y3 (scalar matrices m2[2][2], m3[2][3] beside fa/fb): alloc_arr_row_int_2/3 state
  len(member(...,0)) == 2/3, pinned by lint_contract_length_counts, not ablated → M0 (entry dropped) and M2 (restated +
  dropped) lint clean (base clean too); the record's "a dropped entry … is a refusal" false again (record, encoding.md,
  plan line 604). **3 SHOULD-FIX (pre-existing, base-equal, outside the delta):** a structure global's group in the
  trusted program_start restated CONSISTENTLY at another count (fact + rows; g1, x4) lints clean under both lints
  with the entry intact; program_start's ensures are assumed, so such text would let gp.a[3] verify; not listed.
  **4 NOTE:** loaded_types misses a load wrapped in a conditional (never weaker than base; 0 such in witnessed groups).
  **5 NOTE:** record's zero_arr_struct_ claim false (0 of 222 state len(member(); authoritative's docstring stale;
  encoding.md's pf_ wording; a test asserts only "some problem". Verdicts: x3, x4, A, B verify and lint clean; 433
  twin refused; twoedit on lint42: wvir 0 holes, y1 0 holes, y3 8 holes; item 3 HOLDS (reproduced lintcmp 0 newly
  refused, R3b subset 0/238, 0/430; the B39 vs B logs move only as report 6 says); item 5 HOLDS.
- 00:41-00:44 UTC: **advisor call 6** (the re-audit). Rulings: **finding 1** (fail closed; blocks Commit 1): REMOVE the
  433 loaded-type clause (it caused both blocking findings: colliding types never share a run, so every judged group
  with a colliding load was refused); new rule: a witnessed group is cleared when its root entry's own run finds no
  problem on any line (the base condition with the run pinned: never weaker than base, never stricter than lint42); not
  the auditor's per-line rule (loaded pointers are outside Part W, plan §7); record first; checks: r3, r3c, r3d, x3, x4,
  A, B clean; 405's cases refused; test_433 twin — which rule refuses it, if clean lint with base (equal → listed
  admission); a probe for the fresh auditor: a judged group whose root's entry type has no allocation (r3d with c at a
  static struct C never a local): verified, base-clean and refused = blocking. **Finding 2** (unsound in kind, equal to
  base): owner, no second attempt (pinning only from structure allocations would make a scalar-matrix parameter need
  an entry it cannot have); qualify "a dropped entry … is a refusal" in the record, encoding.md, the commit message;
  status says the plan's proof item is not met for units with a row/matrix allocation at the same key. **Finding 3**
  (unsound in kind, in assumed text, equal to base): owner, S9 default, FIRST in the owner's list; pin g1_gp_at_4 as an
  admission; in "What it does not do"; stop citing program_start's 0 of 238 for it. Mechanics: j4's src/tests must
  equal j3's (then report 10 and the non-lint preflight stand; recompose j3q on j4); fresh instances for phase B and the
  encoding.md edit; fix note 5's text points in the slice; withdraw report 5's "no shape remains"; **THE LAST CYCLE**:
  if the third audit finds another verified, base-clean program refused, Commit 1 waits for the owner (close with the
  refs named, say so first); start check.sh by ~02:45 UTC; report passing twelve hours in the status entry's first lines.
- 00:45:38 UTC: **record 0064 item 17 amended** (before the lint code): the combine (root entry's own run; the
  loaded-type clause withdrawn, history kept); the dropped-entry exception (row/matrix allocations of scalars;
  question 440); zero_arr_struct_ states no length; the program_start consistent-restatement admission (question 439).
- 00:46 UTC: the re-audit's probe texts (r3, y3, z, g, s; 32 .vpr) copied by me (files only) to lane lint
  build/e1e2f-lw2-probes/.
- by 00:46:43 UTC: **lint-owner-4 spawned** (agent a641259342e10b75d; briefings/lint-owner-4.txt; phase A STOP 01:50 UTC,
  reports 7 and 8; phase B right after). **edg-backend-2 spawned** (agent abb9813c817e2b61a; Task 12: encoding.md §6 for
  (a)-(d) and the pf_ wording; edg04; report 12). lint-owner-3 (362k) and edg-backend-1 (408k) retired (idle).
  Owner-question numbering: 438 pointer-form rows; 439 program_start consistent restatement (listed FIRST); 440 the
  row/matrix dropped-entry exception; 441 residue; 442 x6/x7; 443 question 429's two choices.
- 00:47:37 UTC (logged): **edg-backend-2 report 12**: encoding.md §6 for (a) the combine as amended, (b) the row/matrix
  exception (question 440), (c) zero_arr_struct_ perturbed and stating none, (d) the program_start admission (question
  439), and the pf_ wording; soundness.adoc read, unchanged. **refs/tmp/e1e2f-edg04 = c18de757** (against edg03:
  encoding.md +4/-4; checked here). No box run. edg-backend-2 94k, idle. Auditor LW3 briefing drafted
  (briefings/auditor-LW3.txt).
- 01:54:46 UTC (logged): **lint-owner-4 hand-back, reports 7 and 8** (one hand-back). **refs/tmp/e1e2f-lint47 = fea772c1**
  (lint_viper.py md5 aa146907…, test_lint_viper.py b92fac97…, lint_mutate.py fdd8c308…, docstring line). Phase A
  00:47-01:10 (inside the 01:50 stop): `authoritative` = the runs holding the root entry's type, or every run;
  `loaded_types` and the message "no single table's run holds them all" removed; r3, r3c, r3d (both modes), x3, x4, A, B
  clean under both lints; r3d pinned clean with a refusing twin; 405: 88 of 88 restatements refused (9 fixtures); the
  test_433 twin is CLEAN under both lints (each fact at its own term's type) -> renamed a base-equal admission, two
  variants stay refused by the per-fact reader; y3 M2 (440) and g1_gp_at_4 (439) pinned as admissions, clean under
  both. Weakening "any run clears" survives every real text (the per-fact reader refuses 405 in every run); a scripted-runs
  unit test kills it. Self-tests 1482/33/12. Disclosure: lint43-46 intermediate; lint46 lost two tests by a slicing
  mistake, lint47 restores them. Phase B 01:12-01:51: every figure of report 6 reproduced exactly (R1 1760/0 reg; R2b;
  R3b program_start 0/238, 0/430; lintcmp j2 0 newly refused, 80 gone; stale 6,048/45,532; plain lint 0 on 11,287).
  For me: (1) the scripted-runs test's docstring says "ten fixtures" (nine yielded twins) — test file frozen, not fixed;
  (2) the record credits 405's refusal to the entry-pinned run: measured redundant; (3) record line ~1617 older
  sentence. lint-owner-4 done (237k), retired.
- ~01:55 UTC: record 0064 amended (mine): the 433 paragraph says the pinned run is a second refusal for 405's shapes
  (measured: the per-fact reader refuses 88 of 88 in every run); the fourth session's two-global sentence (~1617) points
  to Part W. encoding.md (edg04) credits nothing to the pinned run: unchanged.
- 01:55:5x UTC: **refs/tmp/e1e2f-j4 = 00c5611b** (compose.sh: il04 + tm01 + edg04 + lint47 + record);
  `git diff j3 j4 -- src tests` EMPTY; delta 13 files. Shipped to lane audit (build --fast: no work; status clean; lint md5
  aa146907); audit worktree moved to j4.
- 01:56:41 UTC: **refs/tmp/e1e2f-j4q = 09f4922d** (tree 69b92060; parent j4; + encode.cpp of edg01, check.cpp of il03):
  Commit 2's trial tree; `git diff j3q j4q -- src tests` EMPTY, so question 429's proofs on j3q stand.
- 01:57:22 UTC: **soundness-auditor LW3 spawned** (agent a9d3136506a1f81cd, fresh; briefings/auditor-LW3.txt filled: j4, 13 files,
  items 1(a)-(f), 2-6; hand back by 03:45 UTC; report build/audit-LW3/report.md in lane audit). Window table (32/lane).
- ~01:58 UTC: **advisor call 7** (start the full check in parallel with LW3?): yes, on j4q, if (1) the code is frozen
  (no LW3 outcome changes src/, tests/, scripts/ or doc/ this session: a blocking finding goes to the owner, a lint
  should-fix to the handoff, the "ten fixtures" docstring included), (2) the check is reported on tree 69b92060 and
  `git diff j4q <Commit 2>` is empty or outside what check.sh reads, (3) fullcheck.sh exits on a failed bootstrap,
  (4) nproc/uptime read and logged. If LW3 blocks, the check stands as evidence on an uncommitted tree; no rerun.
  **Checked:** (1) frozen, logged here: no doc/ change is owed (plan §12: user pages change only where they describe
  the lint's tags; no user page does, grep of pages outside dev/); (2) check.sh's scripts read internal/ only for a
  record's FILE NAME (lint_viper.py `internal/decisions/NNNN-*.md must exist`), so record text edits after it are
  outside what it reads; (3) fullcheck.sh fixed (bootstrap rc != 0 -> exit 3, check not started); (4) box 02:00:20 UTC:
  nproc 172, load 1.58/4.42/9.09; check lane at the fourth session's Commit 9 (8bcf06d7), 0 tracked changes (61
  untracked: earlier sessions' check logs), no check.sh/run_tests running. Window table: audit lane 32 + check 32.
  **Deviation (to list):** the full check runs before LW3's verdict and before the commits, on Commit 2's tree.
- 02:00:41-02:01:34 UTC: **the full check started** (build/m4.5e1e2f/fullcheck.sh refs/tmp/e1e2f-j4q e1e2f-w-j4q 32): check
  lane at 09f4922d (tree verified 69b92060), 61 status entries (untracked old logs), bootstrap --build-only rc 0
  (build/cerastes rebuilt, 03:01 on the box's clock = 02:01 UTC), `CERASTES_LONG=1 CERASTES_JOBS=32 scripts/check.sh`
  started detached at **2026-12-02 02:01:34 UTC**; log ~/cerastes-s8/p-ubuntu-26.04/check-e1e2f-w-j4q.{log,start,exit}.
  Window table; the audit lane at 32 beside it.
- 02:01:21-02:01:30 UTC: worktree's encode.cpp and check.cpp set from j4q (`git restore --source=refs/tmp/e1e2f-j4q
  --worktree`; the worktree's src/, tests/ and scripts/ now equal j4q's, checked by blob); Mac build (lockf
  build.lock, cmake --build build/cmake): rc 0.
- 02:01:49-02:02:13 UTC: **the plan's Mac row: the session's six new test files, once, on the Mac, on j4q's tree**
  (Commit 2's): **24 passed, 0 failed, 0 skipped**, native-ok Apple clang 4, GCC 4 (24 s).
- 02:02 UTC: commit1-msg.txt updated (the 433 combine as amended; question 440's exception; the probes pinned).
- 02:03-02:09 UTC: close-out drafts while LW3 and the check run: status-draft.md (full text, placeholders for LW3,
  the check, the commits, the end time); handoff-head-draft.md (head, §1, §2); handoff-q-draft.md (title 429 to 437;
  433's measured note); handoff §4.2 (M4.5e2: no seam, question 427; M4.5f1: the witness on function heads, question
  430), §4.3 (M4.8's needs without M4.5e5), §4's S9 brief and plan.md's S9 row (questions 438 to 442 by default; more
  than ten forms, planned again before it runs); stage-pending.sh and pending-README.md for internal/pending/m4.5e1e2f/.
- ~02:46 UTC (hand-back; saved 02:46:32): **audit round LW3** → build/m4.5e1e2f/auditor-report-LW3.md (scp of the lane's
  report.md, md5 d7465491 = the auditor's); probes (294 files under 300 KB, weak1 lint copy left out) → audit-LW3/.
  Auditor ran 01:57-02:46, lane audit at j4, window table; stopped its own uncapped lint_mutate at 02:27 (timeout,
  reported). **No blocking finding; no wrong program verifies; no internal error.** Items 1(a)-(e), 2-6 HOLD: r3,
  r3c, r3d, x3, x4, A, B verified 14/14 and clean under base/lint47/weak1; 405 refused (twoedit M1 135 refused, 15
  clean = Rule A's 1); test_433 twin clean under both (variants refused by the per-fact reader); (d) the advisor's
  probe verified and clean, no alloc_struct_2_C, branch read + scripted runs; (e) 0 PIN groups over 64 probe texts and
  2187 witnessed files, lint47 = weak1 on 2264 files; twoedit wvir 0 holes, y1 0, y3 8 (= 440's class); phase B
  logs = report 6's but the self-test count; lintcmp reproduced (0 newly refused, 80 gone); no 357 rule touched.
  **Finding 1, SHOULD-FIX (text only):** the pinned run is the ONLY refusal of a partial restatement (rows and
  quantified facts at the other type, the root's unquantified fact left), pinned by the real-text
  PartESrangeTests.test_one_receivers_… and the scripted test_433_…; my 01:55 record sentence and report 7 / the
  test docstring said otherwise. **Note 2:** the record's "a loaded pointer's lines are read under the root's run"
  is imprecise (a line whose receiver is a loaded pointer is its own group, no entry, any run). **Note 3:** y3's
  admission test pins 1 of the class's 8 holes (adequate). **Note 4 (pre-existing, equal to base, fail closed):**
  p6_garray_a_and_s.c (global arrays of A {int a[2]; int n;} beside a static S {int n; int s[5];}) verifies in both
  modes and every lint refuses it (array-global reader takes A's member-1 cell for S's leaf) → owner/S9.
  auditor LW3 retired (367k).
- 02:47 UTC: **record 0064 amended** (mine, text only; outside what check.sh reads): the 433 paragraph per finding 1
  (the pinned run is the only refusal of the partial restatement; two self-tests pin it; no emitted text decided)
  and note 2 (a line whose receiver is a loaded pointer forms its own group). encoding.md: says neither; unchanged.
  Not taken (frozen, advisor call 7): the docstring of test_433_… ("found NO real text") → handoff, S9.
- 02:47-02:49 UTC: **advisor call 8 = checkpoint 5**: no block; recompose with the record (j5, j5q), check the deltas;
  fix the drafts LW3 contradicts (pinned run; probes' timeout); bound 405's headline by question 439 (two-type form,
  LW2's x4_gp_at_Q2); untaken items to handoff/S9 with the freeze as reason (both test_433 docstring errors, LW3's
  optional twin and lint_mutate class, note 4's p6 into 442); plan.md's three "Part W is future" places; read the
  check's counts (3,644 cases, 7,643 linted, >18,557 tests) to show the build was new; size of stage-pending; no
  trailer after the commits.
- 02:48 UTC: **refs/tmp/e1e2f-j5 = ac87e0a9** (compose.sh, same four refs + record after LW3) and **refs/tmp/e1e2f-j5q =
  4751bd54** (tree 353c27f3); `git diff --stat j4 j5` and `j4q j5q`: the record only (+16/-7); no plan.md, handoff.md,
  status.md or .claude/ in the tree. The worktree equals j5q on all 143 committed paths.
- 02:50:05 UTC: **Commit 1 = 352bd50c** (tree of j5; parent 8ae0d0f2; message commit1-msg.txt with the audit paragraph
  and 405 bounded by 439) and **Commit 2 = 2a7f2463** (tree of j5q; message commit2-msg.txt); branch
  m4.5e1e2f-arrays-of-structures moved from 8ae0d0f2 (update-ref with old value), `git reset -q` (index only).
  Trailers: 0. Status: only internal/handoff.md and plan.md modified. **`git diff --stat refs/tmp/e1e2f-j4q 2a7f2463`:
  record 0064 only (+16/-7)** — the check's tree 69b92060 differs from Commit 2 only in a file check.sh reads by name.
- 02:50-02:55 UTC: drafts corrected per checkpoint 5: status-draft (405 bounded by 439; the pinned run per LW3; the
  probes' timeout; the check's and the Mac's tree "Commit 2's but for record 0064's text"); handoff-q-draft (433's
  measured note per LW3; 439 gains the two-type form x4_gp_at_Q2; 442 gains LW3's p6); handoff §4's S9 brief and
  plan.md's S9 row gain LW3's untaken items (both test_433 docstring errors, the twin on emitted text, a lint_mutate
  class; reason: the code frozen for the check); plan.md: Part W done in the order table and M4.5's paragraph, its
  sessions-table row removed, M4.5e1e2's Done row added, the header paragraph; record 0064's status line: Part W
  accepted as built; handoff head, §1, §2 spliced and §8's two Part W sections appended; stage-pending.sh run:
  21 MB → 6.7 MB after leaving out .map files and the Viper under out/ (667 files); key-path grep: only
  `~/.ssh/id_rsa` path names, as in scripts/box_lane.sh.
- 02:53 UTC: the check at 15,558 log lines in its tests step (0 FAIL); a background waiter polls the exit file each
  minute.
- 03:16:01 UTC (waiter): **the full check ended: exit 0, `check.sh: all green`, `check.sh: long tier: ran
  (CERASTES_LONG=1)`** (start 02:01:34 UTC; log last written 03:15:09 UTC; ~73 min; window table, the audit lane busy
  until 02:46). Tests **18,577 passed, 0 failed, 12 skipped**, native-ok clang 3,511, GCC 3,511; Viper lint 7,643
  files clean; VIR self-test **3,644 lowering cases**, 586 rejection cases, 0 problems, 3,644 passed, lint 3,644
  clean; test_lint_viper 1,482 OK, test_lint_mutate 33 OK, test_lintcmp 12 OK; harness self-test 1,287 OK; walker
  oracle 0 failed; docs and check_doc_examples (source and --html) OK; 0 FAIL lines. The counts (3,644, 7,643, 1,482)
  are Part W's, so the build was new. Tree 69b92060 = Commit 2's but for record 0064's text.
  build/m4.5e1e2f/check-summary.txt written.
- 03:16:31 UTC: `box_lane.sh quota capped` (box-quota.log); no run_tests/lint_mutate/lintcmp/silicon/cerastes process in
  any of the six lanes.
- 03:17-03:17 UTC: status.md (Part W's entry first, the fourth session's full entry replaced by `git show
  8a323319:internal/status.md` in the header, a history row); the entry's claims checked against this log (the lint
  runs over j1's then j2's outputs; 0 of 238 is single-group; deviation 11: Commit 1's record text after LW3, not
  re-read); handoff §1's check state and quota line; the refs counts (e1e2f-* 82; 874 of 956 others);
  stage-pending.sh rerun (6.7 MB, with check-summary.txt and auditor-report-LW3.md). Idle agents (il-analyst-1,
  test-mutator-1, edg-backend-2) have nothing running; none resumed.
- 03:17 UTC: the closing commit (record 0064's status line, status.md, handoff.md, plan.md, internal/pending/m4.5e1e2f/).
- 03:18 UTC: **advisor call 9** (the close): fix the handoff body where Part W is still future (§3 tools note, §4.2
  table row, its paragraph, M4.5e2's brief: done); verified read-only: no check.sh walker covers internal/ (shellcheck
  and py_compile on scripts/ only; --check-headers and run_tests on tests/ and doc examples), the checked tree had
  no .c under internal/ and the closing commit adds 107 (not run by anything); the 12 skips = the VeriFast directory
  + 11 platform:macos files (grep ^SKIP); question 310 opens M4.5e1e2 (§8); `git fetch`: origin/main c84e5c12, local
  main 1 ahead; advisor calls nine; a section title "(2026-12-01/02)".
- 03:21 UTC: **corrections commit** (handoff §1, §3, §4.2; status.md's advisor count, title, end time, Done list).
