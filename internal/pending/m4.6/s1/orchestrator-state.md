# M4.6 session 1: orchestrator state log

Plan: `.claude/plans/m4-6-chars-and-strings.md` (approved 2026-12-15). Start: Step 0 (§0, §3).
Worktree `.claude/worktrees/m4.6`, branch `m4.6`, base `b646f329` (= local `main`; `origin/main` = `ba090a85`:
the two planning commits `baec16c5`, `b646f329` are NOT pushed yet, owner step 1 half done).
Session dir `build/m4.6/s1`. Build lock `build/m4.6/build.lock`.

## Steps (times UTC, `date -u`)

- 22:21 session start; plan, handoff, notes/m4.6.md, spike-str.md (S2a, S2a+, cross-cutting), records 0041 items
  4/12, 0046 items 3/4/6/8, 0047 item 2, 0048 items 2/5, 0060 items 3/6/12 read.
- 22:23 CI: run 49650195510 (`ba090a85`, session 6's push) in progress: profiles success, windows-wsl2 success,
  macos-27 and ubuntu-26.04 in progress. Session 5's run 49542420085 failed macOS only (`lemma_reject_call_malloc.c`,
  fixed by `e072cebf`, per status). Re-check later.
- 22:24 vlibc clone: HEAD on `m4.6-string` at `1636715` (the side session has just started; no commits yet, no
  report). Step 0 drafts its own shim/source under `build/m4.6/s1/p93/`; reads the branch read-only when it has
  commits.
- 22:25 briefings written (build/m4.6/s1/briefings/: common, edg-backend-1, il-analyst-s61, test-mutator-1,
  lint-owner-1, commit-r-homes). Commit R homes table: src/vir, src/viper, scripts lines keep M4.6 (forms built
  here); encode.cpp's const-object lines -> S15; compound literal from a string literal -> M8 (not in plan §1:
  DEVIATION D1 candidate, to list); memory.adoc:2672 string payload -> M8.
- 22:26 spawned edg-backend, il-analyst-s61, test-mutator, lint-owner (Step 0; background).
- 22:28 record 0075 draft at build/m4.6/s1/record-0075-draft.md (from plan §2; facts section pending P93/S61).
  Commit R, orchestrator's line: memory.adoc:2672 "(a string: M4.6)" -> "(a string: M8)" (uncommitted).
- ~22:30 edg-backend report-1: build/env.sh + build/cerastes exist (bootstrap exit 0, 2m32s; pins clean).
  Baseline started.
- 22:34 test-mutator #1 report 1 (done, 153k tokens): F1 46 files/47 lines, no expect: line names M4.6; F2 only
  array_reject_string_array.c (the global/static twins the plan names DO NOT EXIST: expectation correction E1);
  F3 array_reject_const_array.c, global_array_reject_qualifiers.c L11, reject_string_literal_pointer.c (no static
  const ARRAY pin exists: E2); F4 3 files + h1a_check_char_element (no char-target bare malloc/calloc pin: E3);
  F5 none; names grep clean (only edg-smoke libcxx_headers.c uses <string.h>, frontend-ok). Six extra files with a
  const local array / global const char* = "..." are golden or frontend-error (walker/front end only): NOT a stop,
  verdicts cannot change (checked: their expect lines). Decisions (to send with the baseline go-ahead):
  U1 pp_raw_string_harmless.cpp keeps M4.6 (a raw literal is a narrow literal: item 10 builds its value sites);
  U2 pred_reject_body_range.c -> "home M8" (M4.6 took no range in a predicate body); U3 own_payload_reject_string.c
  L4-5 allocation mentions keep M4.6 (Part H); U4 own_payload_char.c -> M8; U5 reject_free_const.c -> S15.
  nonstring attribute NOT used (not in §1); `char s[3] = "abc"` (no terminator, C) covered by must-fail twins only
  (no native-ok needed) if cerastes accepts it; if the union rule (0020 item 5) refuses it, a pin. Part A list 63
  files -> drop the 8 named rows (~55).
- 22:36 edg-backend report-2: BASELINE IN build/m4.6/s1/base/ (vpr 10738 files 0 missing; selftest 0 problems;
  rejections.txt 3937 runs / 6048 lines; rej-out 3937 files; all exit 0). src/ open. edg-backend on P93.
- 22:37 test-mutator #1 resumed with the decisions: Commit R test lines (report 2).
- 22:40 test-mutator report 2: 21 test files, one comment line each (homes as decided), check-headers 9385/9385 ok.
  Reviewed by orchestrator: OK. No-terminator `char s[3]="abc"`: silent at no flag and -Wall on gcc 16/clang 21
  (warns only at -Wextra) -> union rule does not refuse it: accepted, covered by must-fail twin N35 only (finding
  for item 2's text: no must-verify positive can exist; native-ok tier is -Wextra). Part A list now 54 files.
  test-mutator #1 idle (170k tokens), waits for record 0075 + named build.
- 22:41 lint-owner #1 report 1 (done): Part A needs NO lint change (schar/uchar in VIEW_INT_RANGES). Item 18 rules
  B1-B6 (Part B), C1-C4 (Part C), M1 (Part M) planned with batteries. Findings: (1) `exists` refused only by the
  token table: needs `kw exists` + a G text rule confining it to the str_fz block, same commit as the first
  program printing it; (2) the fixed-block mask handles one block: becomes a list; (3) `application.precondition`
  not a map id today: item 6 (iii)'s out-of-bounds needs it on the ghost-binding line (B4); (4) PLAN GAP: Part H
  needs lint work (counted views refuse schar/uchar on purpose; calloc zero line has no rule) -> lint-owner in
  session 5 (handoff note; test budget already lists lint tests before Commit 8); (5) SHARE RULE CORRECTION: the
  token check starts up to $CERASTES_JOBS JVMs -> every lint run with CERASTES_JOBS=1 (handoff §4 wording wrong).
  Two lint commands: CERASTES_JOBS=1 lint_viper.py <x>/vpr; CERASTES_JOBS=1 lint_viper.py <x>/selftest/*.vpr; plus
  CERASTES_TOKEN_CORPUS=<x>/vpr:<x>/selftest test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table.
  Q1 str_fz text depends on cell field (schar/uchar) -> record: one fixed block per cell field (advisor);
  Q2 LIT_<k> form -> S61; Q3 read-only GB_ tag line -> Part C; Q4 map line -> Part B.
- 22:48 edg-backend #1 report-3 (P93; done at 301k tokens -> RETIRED; state edg-backend-state.md). NO STOP.
  (a) literal value sites identifiable (ck_string; ck_address abk_constant); non-value sites by IL position
  (assert matcher, static_assert entity field, aak_constant). "abc"[1] NOT folded (F2: item 10's subscript is the
  route). Bytes in IL are UNSIGNED: plain char 255 -> -1 (Audit A). C `char s[2]="abc"`: EDG warning #1828, the
  constant already cut; gcc warns at no flag -> union rule (0020 item 5) says REFUSE: record item 2 line (driver
  --diag_error=1828 or encoder refusal). (b) six plain declarations, no asm label: item 14 as written; fortify
  not active (driver refuses -D_FORTIFY_SOURCE/-D__OPTIMIZE__; a program's own #defines -> call_without_contract,
  fail closed): NO driver change; macOS needs `(memcpy)`, `(memset)`, `(strcpy)` -> vlibc_contracts.py admits it
  (Part V). (c) each conversion an eok_cast naming both types. (d) main forms ordinary: item 17. (e) helpers in
  the shim accepted+verified C23/C++20; `inline` enough. (f) refusals = items 12-15 lifts, EXCEPT:
  F1 two-class cerastes_forall over char/schar/uchar/short/ushort in a loop invariant or check refused
  (forall_later_class_arithmetic counts the promotion Convert as arithmetic; encode.cpp:20977, :21346-21360;
  check.cpp twin) -> Part A fix + record line (question 261's rule: exit 3 on wrong programs).
  F3 C++: helper arg `const void *` -> `const char *` front-end error #167 -> shim writes the cast, item 12
  accepts exactly that eok_cast. F4 vlibc_contracts.py refuses the draft 5 ways (Part V). F5 cerastes_* macros
  cannot be defined in a shim (builtins in <cerastes.h>, as planned). F6 __func__ = implicit static const char[]
  local -> not in §1 -> refuse + pin (M8), DEVIATION to list. Side session draft read at c0b172f.
  Scratch p93/ is 787 MB (delete at cleanup).
- 22:49 told il-analyst-s61 to use the worktree build (it had used the main checkout's Dec 6 build as style ref)
  and P93's facts (unsigned bytes, no fold, helper forms); asked its str_fz-per-field proposal.
- 22:49 spawned edg-backend #2 (briefing edg-backend-2.md): Commit R encode.cpp lines + the proof (report-4).
- 22:56 edg-backend #2 report-4: COMMIT R PROOF PASSES (frozen/r): 22 encode.cpp lines reworded (line count
  40707 unchanged; format ok; diff build/m4.6/s1/commit-r/encode-R.diff); rejections 3937 runs/6048 lines
  identical to base; rejtexts 24 files/40 lines differ, all reworded messages (commit-r/rej-diff.txt); regen
  10738/10738 identical (vprdiff 0); self-test 4441+1162, 0 problems, diff -rq 0. Notes: :15138 "of a constant
  (S15)" home unverified (abk_temporary unreached; label only, fail closed); :24044, :28253 texts not exercised
  by any test (strings only); clang-format forced two wordings ("are in S15", "belong to S15").
  own_payload_reject_string.c:5 still names M4.6 for a string payload -> test-mutator with Part A (-> M8).
  Commit R waits for Audit A (plan: "read with Audit A"); docs build owed before it (page changed).

## Agents alive (state files)

- edg-backend #1: RETIRED at 301k tokens (22:48) after P93; state edg-backend-state.md.
- edg-backend #2 (briefing edg-backend-2.md): IDLE after report-4 (Commit R done); next: Part A.
- il-analyst-s61 #1 (briefing il-analyst-s61.md; state il-analyst-s61-state.md): S61 spikes (a)-(e).
- test-mutator #1 (briefing test-mutator-1.md; state test-mutator-state.md): IDLE at 170k; waits for record 0075.
- lint-owner #1: RETIRED at 301k tokens (22:41); state lint-owner-state.md; a fresh one for Part A's lint runs.

## Test runs

- 22:57 Commit R docs: scripts/build_docs.sh exit 0 (2 s); check_doc_examples.py --html build/doc exit 0 (30 html,
  547 blocks, 0 problems); check_doc_examples.py (sources) exit 0 (29 pages, 494 examples, 0 problems).
- 22:36 baseline (regen_vpr, VIR self-test, rejections.py, rejtexts) by edg-backend: all exit 0 (report-2).

## Questions

(none yet)

## Deviations

(none yet)

## After the compaction (23:55 UTC)

- ~23:50 CONTEXT COMPACTED (about 1 h 30 min into the session). Rule (orchestrator.md, re-plan 2026-12-04): close at
  the first split point after a compaction; never start a new part after it. Part A has NOT started (its briefings
  were never sent): Part A moves to session 2. The first split point is Commit R. Re-read state log, plan §3, §7,
  §8, §9, §10 at 23:55.
- 23:55 il-analyst-s61 report-1 (done, 519k tokens, 89 min; RETIRED; nothing running): (a) PASS (owned atom
  built, 583's first option); (b) PASS (256 bytes 16.6 s, per-cell rows, no fallback); (c) PASS only with a form
  outside the table: the recursive helper __vlibc_bytes_equal carries its own two-way ensures (lemma route > 590 s,
  invariant route > 110 s); strcmp's guarded clause well formed; (d) PASS (calloc zero row: item 16 holds);
  (e) OUTSIDE THE TABLE -> STOP: item 17's loop over argv[i] fails the load row of a loaded pointer
  ((t != null) ==> perm(lvloc(block_of(t)).lv) > none); variant A (ARGV_LIVE uninterpreted domain function,
  program_start ensures it for argv[k]'s blocks, load-row disjunct) verifies; B (quantified liveness share) not
  injective; C (waive load row) / D (refuse the loop) not tested. Findings: case (iii)'s exists row needs a ground
  term (user check after strcpy/memset); str_fz one block per cell field; two slow failing twins (97 s, 46 s);
  recursive lemmas over ranges must lend half. 72 fixtures in build/m4.6/s1/s61/fixtures/.
- 23:58 S61 follow-up reading (orchestrator): `!r || cerastes_forall(...)` in an ensures is accepted today
  (tests/memory/forall_sorted_loop.c); `!cerastes_forall(...)` and `== cerastes_forall` are refused in every
  position (forall_reject_not.c, forall_reject_equals.c; 0061 item 1, M4.8, question 249). So S61 (c)'s working
  form (helper's own two-way ensures) needs one M4.8 form (forall under `!`) in a pure function's ensures:
  OUTSIDE S61 (c)'s table (the lemma route is > 590 s: the 120 s stop rule). F1 (P93) amends 0061's
  "a char element compared through C's promotion included; question 261" clause (in the table: P93 (f) row).
  Questions Q1 (S61 (e): argv load row) and Q2 (S61 (c): helper ensures) -> advisor (first advisor call).
- ~00:00 ADVISOR (first call; it answers): Q1 (argv load row) and Q2 (helper's two-way ensures) go to the OWNER now
  (both are §9 stop rules; neither blocks Commit R). Q1: recommend A (ARGV_LIVE) only with a written soundness argument
  and an auditor read before code; default while unanswered: item 17 as written, pinned. Q2: three options (lift the
  one form for a read pure function's ensures; a narrower contract in today's forms; a second lemma spike at Part V's
  start); state the fact by a probe. File 0075 THIS session with items 14 and 17 marked OPEN. Fix before filing:
  item 18 vs S61's `assert exists` (one design across 6, 7, 18); item 6 (iii)'s ground-term limit (+ Part V note:
  strcpy's ensures could restate the terminator as a ground row); S61 facts hand-emitted/no class rows/not linted;
  `__func__` wording keeps assert's expansion a non-value site. Commit R: a scoped audit of R alone (DEVIATION D3:
  the plan read R with Audit A); the parked line own_payload_reject_string.c:5 into R; S61 fixtures NOT in R and
  (c)/(e) not committed as expectations while open. Before cleanup: move session 2's inputs (Part A briefings,
  part-a-tests.md, S61 fixtures/generators/report, agent reports/state files) to internal/pending/m4.6/s1/.
- ~00:01 test-mutator #1 resumed (own_payload_reject_string.c:5); edg-backend #2 resumed (Q2 probe, report-5).
- ~00:03 test-mutator report-3: line 5 -> "(M4.6 then; home M8 since M4.6's Commit R)"; check-headers 9385/9385,
  0 orphans. test-mutator #1 idle (172k).
- 00:04 snapshot refs/tmp/m4.6-s1-r = 05e65cf8 (23 files, 45+/45-); audit worktree build/m4.6/s1/audit-r.
- 00:04 spawned soundness-auditor (Commit R scoped read, 30 min; briefing auditor-r.md; report -> auditor-report-1.md).
- ~00:05 edg-backend #2 report-5 (Q2 probe, char/size_t, C23 + C++20): (a) `!r || cerastes_forall(byte_same, a, b,
  i, n)` in the pure helper's ensures ACCEPTED and VERIFIES (4.9 s / 4.7 s; mutant body fails); (b) `r ||
  !cerastes_forall`, (b2) `!cerastes_forall || r`, (c) `r == cerastes_forall` REFUSED, unsupported_annotation at the
  ENSURES line, messages name M4.8 / question 249 (encode.cpp ~21099). edg-backend #2 idle (128k).
- 00:06 record draft amended per the advisor (status "Open at filing"; items 6 (iii), 7, 14 open 597, 17 open 596,
  18; __func__ wording). Questions numbered 596 (S61 (e), argv load) and 597 (S61 (c), helper ensures).
- ~00:07 push notification sent; question dialog (596, 597) ANSWERED by the owner at once: 596 -> (1) ARGV_LIVE
  (built only after the soundness argument is in the record and read by the auditor before Part M's code);
  597 -> (1) lift a cerastes_forall under `!` (right operand of `||`) in a read pure function's ensures only, in
  Part V with its own record text, tests, audit round.
- 00:08 RECORD 0075 FILED: internal/decisions/0075-chars-and-strings.md (34 KB; status filed 2026-12-16; items 14
  and 17 with the owner's answers and 17's soundness argument; amends 0061 items 1 and 3 named; S61 facts table).
  questions.md: block "M4.6 session 1 (2026-12-16): questions 596 and 597" appended.
- 00:09 session 2's inputs copied to internal/pending/m4.6/s1/ (briefings, part-a-tests.md, reports, S61 fixtures,
  generators, str_fz texts, l1/l3 lemma files, P93 probe sources, lint-owner defs). Full-check briefing written
  (briefings/full-check.md: box lane, 48 jobs before 05:00 UTC). notes/m4.6.md "Session 1" appended. Handoff draft
  build/m4.6/s1/handoff-draft.md.
- 00:11 COMMIT 0b93ce06 "Step 0: record 0075 filed; questions 596 and 597; Step 0's inputs" (269 files; record
  before Commit R in history). CI 49650195510 still in progress.
- Waiting: the Commit R auditor.
- 00:12 AUDITOR REPORT 1 (Commit R, scoped): PASS, 0 blocking, 2 should-fix, 5 notes (saved auditor-report-1.md).
  SF1 (encode.cpp ~814, ~1229 "const objects come with M4.6" also for S15 forms; ~16947 same) -> TAKEN into
  Commit R: edg-backend #2 resumed (string-only fix + proof into frozen/r2, report-6); then a scoped re-read by the
  same auditor. SF2 (three reworded rejections with no pin: :15138 `const char *g = "glob";` (Part C flips it),
  :28253 `(const int *)malloc` (S15), :23963 `(char[]){"abc"}` (M8, deviation D1)) -> CARRIED: the test-mutator
  adds three pins with Part A's list in session 2 (plus a `__func__` pin, D2: refused today with "an element of
  "?", which is not an array local of this function", P93 F6). Notes 3-6 carried (15138's "(S15)" undetermined).
- ~00:18 edg-backend #2 report-6 (SF1 fix, 147k): encode.cpp 814/1215/1216/1229/16947 reworded (strings + one
  comment; 40707 lines; format ok); proof on frozen/r2: rejections --base identical (3937/6048); rejtexts vs base 29
  files/49 lines = R's 24/40 + 9 new lines (array_rows_reject_const.c L12/17/22 x2 modes, array_reject_const_array.c
  x2, global_array_reject_qualifiers.c L11 C23); regen 10738 .vpr/.map identical; VIR self-test identical. Decision:
  the `const` row parameter's message names both homes (a separate text needs a code change: Part C splits that
  gate) -> accepted, carried to Part C.
- 00:20 snapshot refs/tmp/m4.6-s1-r2 = da9bf706 (on 0b93ce06); auditor resumed for the scoped re-read (15 min).
- 00:21 AUDITOR REPORT 2 (re-read of SF1's fix): PASS, 0 blocking, 0 should-fix, 2 notes (row parameter and an
  uninitialized `const` int array read "M4.6": labels, Part C words them). Saved auditor-report-2.md. Auditor done
  (140k).
- 00:22 COMMIT R d27523d1 (23 files, 49+/49-). s15.md's Commit R sentence corrected (uncommitted, close commit).
- 00:22 edg-backend #2 sent the full check (box, lane ~/cerastes-e1e2/base, tip d27523d1, 48 jobs, long tier).
- 00:23 edg-backend #2 report-7: FULL CHECK STARTED on the box at 00:23 UTC (lane ~/cerastes-e1e2/base HEAD
  d27523d1, pins clean; container m4.6-s1-check, Init true; 48 jobs, long tier; bootstrap --build-only ok; box zombies
  0 before (1 transient); disk 432G free; load 57-70 from others' drone-*/cir-config-* containers). Result files in
  the lane's build/: m46s1-check.log, m46s1-check.exit. Cleanup step 6 waits for my word. edg-backend #2 idle (156k).
- 00:23 local cleanup (part 1): audit worktree build/m4.6/s1/audit-r removed; refs/tmp/m4.6-s1-r, -r2 deleted;
  build/m4.6/s1/{p93,frozen,base,commit-r,s61,lint-owner,edg-backend,test-mutator,orchestrator} deleted (tools, Flips'
  lists copied to internal/pending/m4.6/s1/{tools,flips}); build/m4.6 3.4G -> 740K. Local zombies: 1 before, not ours
  (speech-dispatcher's sd_espeak-ng-mb). No java/z3/run_tests running locally; no local containers.
  plan.md M4.6 rows updated (9 expected; session 1 done; side session before Part V).
- ~00:25 ADVISOR (close checkpoint, with the documents on disk): (1) start my own waiter on the box result (done:
  background until-loop on m46s1-check.exit, stops at 04:45 UTC); expected counts = session 6's (26,522 passed, 0
  failed, 12 skipped; 9,385 headers; lint 10,738; self-test 4,441); (2) item 14's helper signature inconsistent ->
  one helper `__vlibc_byte_same(k, a, b, i, n)`, contracts pass 0 (604); (3) durable files pointed at scratch ->
  repointed; copy the rest before deleting build/m4.6/s1; (4) status claims: questions settled without the owner
  logged as 598-604; encode.cpp 26 lines (commit message says 27; not amended); the tenth-session arithmetic; D7
  (Step 0's test_lint_viper.py outside §8); the full check's scope; (5) Part B fixture note; handoff's 350k
  threshold restored. ALL APPLIED by 00:29.
- ~00:45 OWNER (message): "For future sessions the vlibc components have been built and are on vlibc main". Checked
  read-only: vlibc main = origin/main = c0b172f (8cccfdc + c0b172f: src/string.c, include/vlibc/string.h with draft
  contracts, run tests, CLAUDE.md); branch m4.6-string gone; the cerastes pin stays 1636715f. Side report copied to
  internal/pending/m4.6/s1/vlibc-side/. Handoff (pins, owner step 3, push order, vlibc rule), notes (Part V), plan.md
  (side session done), record 0075 P93 facts ("now vlibc's main") updated.

- 02:41: waiter b0ohr8w9l exited 0: the box full check at d27523d1 wrote EXIT=0 (seen 02:41:33 UTC). edg-backend #2 (a7cc9160acc9e453c) asked for the counts and for cleanup step 6 (report-8).
- 02:43: edg-backend report-8. The full check at d27523d1 on the box ran 00:23 to 02:40:54 UTC (2 h 17 min), exit 0, "check.sh: all green", long tier ran. Counts: 26522 passed / 0 failed / 12 skipped; headers 9385/9385; lint 10738; self-test 4441 + 1162, 0 problems; docs 494 examples, 0 problems; format 126 files. All equal to session 6's. I confirmed the exit, the counts and the "all green" line myself over ssh.
- Box cleanup (by edg-backend #2, confirmed by me): container m4.6-s1-check removed; bundle removed on both machines; lane ref refs/tmp/m4.6-s1 deleted; lane at d27523d1, clean; no processes of ours. Zombies: 1 before ([diff] under someone else's edgy run, pid 3066512), 12 during that run, 0 at 02:43 on my count, none ours (pid 3066512 had exited by 02:47, so its user is not known: "a run not this session's"). Disk 435G used / 395G free before and after. Left: 60 bundles in ~ from earlier sessions (S8 to M4.5e2, 872 MB, 2026-11-07 to 12-03), not session 1's.
- Workstation: no process, container or ref of ours. The two exited containers (cir-lib-ad, happy_goldstine) and refs/tmp/e2-s4-frz4 and f1-s1-freeze are not this session's. 1 zombie, not ours (speech-dispatcher). Disk 167G free at the first count, 171G now. build/m4.6 is 384K.
- CI 49650195510 at 02:42: profiles, windows-wsl2 and ubuntu-26.04 green; macos-27 still running (5 h 21 min).
- 02:45: status entry (62 lines with title) and handoff (185 lines) filled: full-check result, cleanup per machine, the box's 60 old bundles as owner step 6. Scratchpad emptied. Final reports, briefings and state files copied to internal/pending/m4.6/s1/. Next: delete build/m4.6/s1/, the close-out commit (documents only, no trailer), the advisor's final read.
- 02:47: close commit ef303774 (documents only, no trailer). build/m4.6/s1/ deleted; this pending copy is now the only state log. Advisor's final read: (1) the saved briefings in internal/pending/m4.6/s1/briefings/ name build/m4.6/s1/ paths, which are now gone: the handoff §3 gets a mapping line (inputs from internal/pending/m4.6/s1/, outputs to build/m4.6/s2/); (2) box disk before is 399 G used (report-7), not 435 G; the lane's build tree is 6.4 G, older than the session, kept; (3) "another user's run" changed to "a run not this session's" (pid 3066512 gone by 02:47); (4) this entry; (5) CI 49650195510 re-checked at 02:47: macos-27 still running, the 6-hour cap at about 03:20 UTC; (6) ListAgents: no agent or waiter alive. The corrections go into a second documents-only commit.
- 02:55: on the owner's word ("Delete the 60 bundles now"), the 60 bundles of earlier sessions in the box's home deleted (cerastes-d2b2*, cerastes-e1e2.*, cerastes-s8; 60 counted before, 0 after); disk 435 G to 434 G used. CI waiter bf42zmqmb stopped on the owner's word ("Don't wait in that CI").
