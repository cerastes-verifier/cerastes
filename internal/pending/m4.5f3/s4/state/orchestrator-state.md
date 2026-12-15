# M4.5f3 session 4: orchestrator state log

Plan: .claude/plans/m4-5f3-lemmas-and-ghost-sequences.md (session 4: Part L, Part M). Branch m4.5f3 at 333bb9f4 (= main:
session 3 merged by the owner, plus 5 docs-only commits; no src/scripts/tests change since c861c6dd). Session dir build/m4.5f3/s4.
Build in build/ is from c861c6dd (Dec 11 14:37), current for code.

## Owner's first message (12:52 UTC)
"M4.5f3, session 4, from Part L. All weekly model budgets have been reset."
Handoff §8 answers (in the file, by the owner): Q1 (lone-quote route) option (a): a short round before Part L, with an
Opus or Fable re-read. Q2 (strings for M4.6) option (a): the range with the encoder-supplied length (M4.6's planning).
Budget reset: audits on Fable per the plan; advisor checkpoints restored.

## Steps
- 12:52 start; read plan, handoff, record 0074 (all), notes m4.5f3.md, s3 common briefing, Audit G7 report, s3 status.
- 12:55 orientation for round 7: `## p ##` in pinned headers: libc++ 0; clang resource 1; glibc math.h (`__ ## function ## ieee128`,
  literal outers), sys/cdefs.h (`__ ## f ## _alias`, __glibc_fortify, literal outers), complex.h, sys/socket.h; own-file
  tests with the shape: pp_char_sep_harmless.c (verified; CAT3(L, , 'a')), negative pp_char_sep_relex.c/.cpp,
  pp_counter_paste_three.c.
- 12:57 advisor (checkpoint: before the round's approach): probe whether `##` is needed, whether "lone" is too narrow; ask the
  owner before code (expect: changes outside Flips); measure with the scan, not grep; order baseline -> record -> fix -> pins ->
  proofs -> snapshot -> Fable re-read BEFORE commit; Part L agents out of src/ until the round's binary is frozen; 1.5 h box.
- 12:59 probes (build/m4.5f3/s4/probes/r7, cerastes-fe.sh -E): p1 no paste: no re-split (the `##` is needed); p2a `'ab`
  (non-lone unterminated), p2b lone `"` vs string, p2d `u8'`: all re-split through the empty-middle paste; p3 a quote FORMED
  by an earlier unchecked paste (`CAT3(1, , 'a')` -> `1'a` `'`, passed through PASS(x,s) CAT3(x, , s)) re-splits a string:
  no unterminated literal written anywhere, so (b) alone does not close it. macro.c:8262: #1665 recorded only when
  prev_sect_len != 0 (empty middle -> unchecked) and not GNU va-arg; check_concatenations TRUE in GNU/Clang modes.
- 13:00 question Q-s4-1 to the owner (push + dialog): approve (a) narrowed + the expect: changes + the one-round cap.
- 13:02 Q-s4-1 ANSWERED by the owner: "Refuse ## p ## (Recommended)": refuse a parameter between two pastes in own files and
  reachable macros, except both outer operands identifiers written in the macro; pp_char_sep_harmless.c re-expected rejected
  with a new verifying control; the three negatives re-expected to their new lines; cap: one fix, one Fable re-read, a later
  route recorded open (Q-s3-8), no eighth round.
- 13:04 briefings build/m4.5f3/s4/briefings/{common,edg-backend-r7,test-mutator-r7}.md. Spawned edg-backend-r7
  (ac0f1527e7da59afe; share 6; Task 1 baseline -> frozen/base, base/; Task 2 the rule; Task 3 proofs on frozen/r7) and
  test-mutator-r7 (a271ec4c0522f143d; share 4; Task 1 drafts only, then waits).
- 13:05 record 0074 item 18: "Open, for the owner (UNSOUND)" replaced by "The unchecked paste (session 4, round 7)": the rule,
  the probes, the exception, the cap, the cost; "As built" counts after the proofs (before code: invariant 6). The probes
  cited at internal/pending/m4.5f3/s4/probes/r7/ (copy them there at the close).
- 13:07 CI check (advisor's non-blocking item): nightly CI on main RED 3 nights (cde61831, 5399a371, 333bb9f4): the
  ubuntu-26.04-gcc15-build profile fails to build (GCC 15 -Werror=return-type: check.cpp:7621 step_shape,
  lower.cpp:23284 stmt_touches, Part G's exhaustive switches with nothing after them); fail-fast cancels macos-27 etc.,
  so Commit 5's preprocessor rule has NOT yet run on Apple's headers. g++-15 -c over all 31 src TUs
  (build/m4.5f3/s4/gcc15/): these two are the only errors. DEVIATION D1: the fix (outside the plan) given to the
  il-analyst as Task 0; its own commit (src/vir only).
- 13:09 il-analyst spawned (a88df1a0fd5da7c07; briefing il-analyst-l.md; share 3): Task 0 GCC fix (edit after frozen/base
  is cut; compile-only proof with g++-15 and clang++-21), Task 1 Part L VIR design note (no other src edits).
- 13:16 spawned edg-backend-l (aaf20d1533b032d9c; briefing edg-backend-l.md; share 1; Task 1 IL probes + reader design
  note, no src edits until round 7 is committed) and test-mutator-l (a153f81f160082757; briefing test-mutator-l.md;
  share 0; ~45 Part L drafts under build/m4.5f3/s4/test-mutator-l/drafts/, not in tests/ while r7's proofs run).
- 13:19 test-mutator-r7 report 1: 20 files in tests/ (4 re-expected under Q-s4-1: pp_char_sep_harmless.c rejected @ L7;
  pp_char_sep_relex.c/.cpp L9 L10 L11 (header grew a line); pp_counter_paste_three.c L10 L15; twin: lines of the relex
  pair re-pointed to the new control pp_paste_ident_outer_harmless.c (twin_problem: a twin must be verified/golden);
  1 new control (verified on base, both modes); 15 new pins (A `## b ##`, B unterminated literal, the four "alone",
  digraph, unused, chain, system <link.h> ElfW platform: linux). Decision: pp_char_sep_harmless.c stays where it is.
  NOTE: written into tests/ during edg-backend-r7's baseline: the base may or may not include them; the r7 proof
  compares over the same files (watch the report).
- 13:24 il-analyst report 1 (Task 0): step_shape `return false;`, stmt_touches `return true;` after the switches; g++-15 and
  clang++-21 compile both files clean; format --check 122 conform. Edited after frozen/base was cut (so frozen/r7 will
  include it: unreachable code, covered by regen identity; committed separately, src/vir only).
- 13:24 il-analyst report 2 (Task 1, Part L VIR note build/m4.5f3/s4/il-analyst/l-vir-form.md): Function::lemma flag;
  Stmt::Kind::GhostCall (expr = ordinary Call); lemma locals ordinary Decl Vars (pointers needed for fold/unfold);
  check.cpp lemma_rules backstop; cycle of >=2 refused (M8); call() refuses a lemma callee outside GhostCall; lowering via
  the verified-method path, decreases_assumed never set (two guards); one new row: precondition sq_in per sequence
  argument; stmt_holds_fold: GhostCall with an instance-holding callee -> predicate loop; selftest_cases64.inc (~28
  lowering + ~40 rejection cases). Its four decisions, settled by the orchestrator per record 0074 item 16's text (all
  fail closed; for the advisor's batch before Commit 6): (1) method prefix stays f_ (item 19: a lemma's method is an
  ordinary method's); (2) markers on lemma parameters and owning locals refused; (3) GhostDecl/GhostAssign in a lemma body
  refused (not in item 16's list); (4) instance_call_rules not reused; the pointer-variable rule for every pointer
  argument (item 16's text).
- 13:24 il-analyst done at 340k tokens: Task 2 goes to a FRESH il-analyst from its state file and the note (350k rule).
- 13:30 edg-backend-l report 1 (reader note build/m4.5f3/s4/edg-backend-l/l-reader.md): IL shapes ordinary (lemma =
  routine with a copied cerastes::ghost attribute last; body statements unmarked, keyed by enclosing_routine; call =
  marked stmk_expr eok_call; inside a lemma unmarked). Findings: C23 implicit declaration of a later lemma creates a real
  `int b()` beside the lemma (C++: #20) -> name uniqueness over every IL routine/variable; `auto` local = int in the IL
  (owed refusal not buildable; accepted, deviation); prototypes refused by EDG (#3617/#3618/#3629), mutual recursion
  impossible. Today's reverse sweep exempts every node in a contract/check argument: `CERASTES_CHECK((lem(1), y==y))`
  would pass EDG -> new net. Questions Q1-Q5 (defaults): Q1 lemma OUT of is_spec_routine with three nets (EDG #3628, a new
  check_ghost_references net, encoder code-mode branch); Q2 refuse CERASTES_GHOST inside a lemma; Q3 R3 over every IL
  routine and variable; Q4 auto accepted (deviation); Q5 every pointer argument a variable or constant.
- 13:31 advisor (Part L design checkpoint): the 4 il-analyst decisions + edg-backend-l Q1-Q5.
- 13:29 advisor answered (Part L design): decision 4 (instance_call_rules) is NOT fail closed: the fresh il-analyst tables
  each clause and why a lemma call keeps it or not, + must-fail `lem(n, node_values(n))`, named in Audit L; reconcile the
  notes (reader wraps an unbraced if arm in a Block; one pointer-argument rule = 0069 item 4 / instance_call_argument_ok,
  mirrored in check.cpp; lemma pointer locals: initializer a pointer variable, a pointer field read, null; `&x`, `p + 1`
  refused M8; initializer type = variable type with the conversion row); Q1 yes on two conditions (table every
  is_spec_routine call site; a must-fail per position for the new check_ghost_references net: requires, ensures,
  invariant, decreases, check, ghost initializer, a lemma's own contract, a sub-expression in a lemma body), a plan
  deviation; decisions 2, 3, Q2, Q3, Q5 yes (Q3: note in m5.md, pins from pr/s01 and pr/u01); decision 1 yes if the lint
  ties `decreases _` to bodiless methods (check); Q4 auto: no IL marker (il_def.h: only is_auto_param for parameters):
  record amendment striking it, a pinned accepted form, logged in questions.md; extern "C" lemma refused;
  multi-declarator and unnamed parameters refused unless free (each accepted form owes its pair); record items 16 and 18
  amended before Task 2; both Task 2s to fresh instances; gate = round 7's frozen binary + snapshot (src/vir and
  encode.cpp may start; no builds until r7's runs end; annotation_checks.cpp after G8); commit the GCC fix first alone;
  re-run frozen/base over the 20 r7 test files; G8 briefing: the identifier-outer exception, any other empty section
  between two pastes, an empty right operand followed by text.
- 13:30 test-mutator-l report 1: 100 drafts (12 positives, 24 twins, 64 pins) under build/m4.5f3/s4/test-mutator-l/drafts/,
  mv_l.sh; native checks on 4 compilers; items: ghost_e_lemma*.c flips (asked), R11 user predicates (clarify: R11 is the
  cerastes-written list predicate only), auto local pin missing, array parameter must stay rejected.
- 13:31 Q-s4-2 to the owner (push + dialog): the two Part E pins ghost_e_lemma.c, ghost_e_lemma_call.c. ANSWERED 13:32:
  "Retire both (Recommended)" in Commit 6 (as Q-s3-2).
- 13:33 COMMIT eced8001: the GCC 15 fix alone (src/vir/check.cpp, lower.cpp). Not audited by a round: two unreachable
  returns (G8 is told to glance at it).
- 13:34 SendMessage to edg-backend-r7: re-run frozen/base over the 20 r7 test files (base-r7files/); GCC fix in r7's build
  expected. Its report 1: frozen/base sha cerastes 016a2626…, fe 086df47f…, selftest 39e12425… (NOT session 3's g7: the
  "no-op" build rebuilt 19 steps: build/cmake's ninja log is damaged, "premature end of file; recovering"; same source).
  Base: regen 10403/0 missing 84 s; selftest 4410+1114; rejections 3659 runs/5712 lines 0 mismatch; rej-out 3659; walk
  7338; fe sweep 484 + 13884, 46 flagged; attack 242 case-runs 0 fail.
- 13:35 record 0074 item 16 "Settled before Part L's code (session 4)" (a)-(g) and item 18's sentence (lemma references in
  attribute arguments) written BEFORE Part L code; notes/m5.md: the order-dependence of the fork's name rule in C.
- 13:36 spawned il-analyst-l2 (addef00570d729734; briefing il-analyst-l2.md; share 3; report 1 = instance_call_rules table,
  then waits for the gate) and edg-backend-l2 (a248aa0ba4ca83ca5; briefing edg-backend-l2.md; share 1; report 1 = the
  is_spec_routine table + refusal messages, then waits). DEVIATION D2: the lemma stays out of is_spec_routine (plan's
  letter: "is_spec_routine without the exemption in contracts"), with the new check_ghost_references net (advisor yes).
## Agents alive (13:36)
- edg-backend-r7 ac0f1527e7da59afe (round 7 Task 2/3; state build/m4.5f3/s4/edg-backend-r7-state.md)
- test-mutator-r7 a271ec4c0522f143d (DONE Task 1; Task 2 = the run on frozen/r7, resume)
- test-mutator-l a153f81f160082757 (DONE Task 1 at 283k: Task 2 to a fresh instance)
- il-analyst-l2 addef00570d729734; edg-backend-l2 a248aa0ba4ca83ca5
- retired: il-analyst a88df1a0fd5da7c07 (340k), edg-backend-l aaf20d1533b032d9c (317k)
- 13:45 il-analyst-l2 report 1 (instance_call_rules table, build/m4.5f3/s4/il-analyst-l2-report-1.md): kept: the call's
  bookkeeping, list_site_handover_in_loop, position (GhostCall the whole statement, void, directly in a Block; a lemma
  Call elsewhere refused first in call()); pointer args exactly Null or an unmarked pointer Local (stricter than the
  encoder's any constant: fail closed); integer/sequence args NOT under the variable rule (annotation expressions,
  evaluated before the exhale), so `lem(n, drop(s,1))` is writable; `lem(n, node_values(n))`: argument evaluated under its
  held row before the exhale; three self-test cases planned (a STOP + widen if the post-value twin verifies).
  Orchestrator: default accepted (Viper's call semantics evaluate arguments in the pre-state); Audit L reads the table and
  attacks it. Relayed to edg-backend-l2 with the gate.
- 13:41 frozen/r7 cut by edg-backend-r7 (cerastes ff9a7457…, fe a4be80d5…, selftest b6d196df…; includes eced8001).
- 13:42 SNAPSHOT refs/tmp/f3-s4-snap-r7 = e738d62b (HEAD eced8001 + 25 files: record 0074, encoding.md, pp_scan.cpp/.h,
  annotation_checks.cpp, 20 pp_ tests; NOT notes/m5.md). Audit worktree .claude/worktrees/m4.5f3-audit (detached at
  the snapshot; third_party/*, build/edg, build/tools symlinked; frozen/r7 binaries copied; env.sh rewritten, its
  CERASTES_EDG_SRC_ACTIVE kept at the main worktree's third_party/edg, the symlink's real path).
- 13:44 Audit G8 spawned (a026d0fcdc595633a, model fable, briefing audit-g8.md, 30-45 min, share 4, report
  build/m4.5f3/s4/auditor-report-1.md). Gate opened for EDITS: il-analyst-l2 (src/vir, src/viper; resumed) and
  edg-backend-l2 (encode.cpp etc., not annotation_checks.cpp/pp_scan.*); no builds until r7's runs end. edg-backend-r7
  told: format check on its files only, no rebuild. test-mutator-r7 resumed for Task 2 (its 20 files, -j 2, on frozen/r7).
- 13:43 test-mutator-r7 report 2: its 20 files on frozen/r7: 81 passed, 0 failed, 0 skipped (native-ok clang 20, GCC 20),
  6.7 s; every pre-registered line matched (no q160 correction): harmless L7; relex L9 L10 L11; counter_paste_three L10
  L15; chain L9 twice; system ElfW L9; lone_quote_relex.cpp L10 L18 L22. test-mutator-r7 DONE.
- 13:43 orchestrator read round 7's annotation_checks.cpp diff (own-file sites reported where written; reachable
  system macros reported at the earliest own-file spelling, each hazard its own text): as described.
- 13:43 test-mutator-l2 spawned (aa8463e4d1e34fc81; briefing test-mutator-l2.md; Task A: the advisor's added drafts:
  reverse-sweep net per position, lem(n, node_values(n)) pair, implicit declaration pins, auto accepted pair, item 16 (f)
  pins, pointer locals; no runs). test-mutator-l (a153f81f160082757) retired at 283k.
- 13:47 edg-backend-l2 report 1 (is_spec_routine table: 8 sites safe with the three nets; refusal messages; draft diffs:
  auto parameter = EDG #3617, redefinition = #3369 + #3618, later-lemma C23 = R3 at L18 only; missing drafts listed) and
  interim report 2 (encode.cpp ~+690 lines compile-checked clang/gcc15; encoding.md, il-inventory.md, cerastes.h
  comment; annotation_checks.cpp waits for the gate). Q-A (R3 excludes locals and parameters), Q-B (extern "C" via the
  linkage-spec block; stop if unreachable), Q-C (a GNU attribute on a lemma refused): orchestrator yes to all three
  (fail closed or harmless; record 0074 item 16 (b), (f) amended). Relay the draft diffs to test-mutator-l2.
- 13:47 edg-backend-l2 report 1 (is_spec_routine table: 8 sites safe with the three nets; refusal messages; draft diffs:
  auto parameter = EDG #3617, redefinition = #3369 + #3618, later-lemma C23 = R3 at L18 only; missing drafts listed) and
  interim report 2 (encode.cpp ~+690 lines compile-checked clang/gcc15; encoding.md, il-inventory.md, cerastes.h
  comment; annotation_checks.cpp waits for the gate). Q-A (R3 excludes locals and parameters), Q-B (extern "C" via the
  linkage-spec block; stop if unreachable), Q-C (a GNU attribute on a lemma refused): orchestrator yes to all three
  (fail closed or harmless; record 0074 item 16 (b), (f) amended 13:51). edg-backend-l2 at 333k: annotation_checks.cpp
  goes to a fresh instance (edg-backend-l3) from its state file.
- 13:50 test-mutator-l2 report 1 (Task A): 41 drafts added (141 total: 17 positives, 29 twins, 95 pins); validate 0
  problems; native 0 failures; corrections D1-D3 owed in Task B (the reader's lines); files hanging on Q-A/Q-B/Q-C
  (all answered yes: keep them).
- 13:55 edg-backend-r7 report 2 (DONE, 336k): round 7 proved on frozen/r7: regen 10403 written, 10401 identical
  (harmless gone, control identical to base); selftest identical; rejections 3688 runs 0 mismatch, changed rows only the
  18 files; rejtexts 33 bodies in those; walk 19 files; fe sweep part 1 0, part 2 35 runs in those files; 131 audit probe
  files / 789 runs 0 lost refusals, y02/y03 refused (y03 verified on base); attack 185 cases 0 fail (base fails 82);
  fuzz 1166 live 0 misses (base misses all 500 lone-quote); check-headers 9008 ok; format clean on its files. Pinned
  headers: 0 unterminated; `## p ##` outside the exception: link.h _ElfW_1 (pinned), clang freestanding stdint.h
  __stdint_join3 (not defined hosted). Its attack copy: 7 expectations gained the define line. Not probed: __VA_OPT__(..)
  as left operand (recorded open).
- 14:00 record 0074 item 18: round 7's As built + proofs + measured headers + over-refusals + Still open written from
  report 2 (cites internal/pending/m4.5f3/s4/reports/edg-backend-r7-report-2.md: copy at the close).
- 14:01 builds allowed again (r7's runs ended): il-analyst-l2 told.
- 14:00 Audit G8 (Fable) report (build/m4.5f3/s4/auditor-report-1.md): PASS; no A or B finding; Q1-Q4 yes/covered; Q5 not
  determined at its finish (report 2 not yet written) -> settled by edg-backend-r7 report 2's counts (only the 18 files +
  harmless change; orchestrator checked). Notes: (1) pre-existing: CAT(0x1,'a') -> `0x1'a'` accepted by EDG's paste
  rescan, refused natively (#2629): notes/m5.md; (2) frozen/base rebuilt (known); (3) eced8001 benign.
- 14:01 COMMIT 3e70c9cc: round 7 (snapshot tree e738d62b + the record as of 14:00, incl. item 16's Part L amendments
  written before code). encoding.md's round-7 proofs line, written by edg-backend-r7 after the snapshot, rides with
  Commit 6. selftest_cases64.inc `git add -N`. Audit worktree m4.5f3-audit removed (Audit L gets a new one).
- 14:02 edg-backend-l3 spawned (a10fa622ddc2625ec) (briefing edg-backend-l3.md): annotation_checks.cpp, then build when VIR is in, frozen/l1,
  proofs. Agents alive: il-analyst-l2 addef00570d729734 (building VIR), edg-backend-l3, test-mutator-l2 aa8463e4d1e34fc81
  (Task B later). Retired: edg-backend-r7, test-mutator-r7, edg-backend-l2 (333k), auditor G8.
- 14:10 il-analyst-l2 report 2 (DONE, 383k: retired): VIR half built: Function::lemma, GhostCall, ghost_call; check.cpp
  lemma_rules, lemma_decl, ghost_call (pointer args Null or unmarked pointer Local); call() refuses a lemma callee
  outside GhostCall; backstop for cerastes-written predicates; lowering (lemma method, sq_in requires, body as check
  body, call rows: precondition sq_in per sequence argument). Proofs: build clean; 25 lemma programs through Silicon 25
  passed; STOP case not triggered (lemma_arg_value_not_post_value_fail fails its check); regen 10403, 10401 identical
  (only pp_char_sep_harmless.c: round 7's flip); selftest 4435 + 1162, 0 problems, 8820 old files identical, 50 new;
  gcc15/clang clean; format clean. Deviations: lemma_cycles_hook case dropped (check_cycles compares SCCs: a self-call
  cannot differ); one own case corrected. Method comment `// C/C++ function `lem`` (no "lemma").
- 14:11 orchestrator: lint over lemma-vpr: 80 problems in 25 files (Seq[Int] formals, seq local from a parameter,
  requires sq_in on a method). lint-owner spawned (a7da430339528824f; briefing lint-owner-l.md, share 1). edg-backend-l3 told: VIR in, build.
- 14:15 edg-backend-l3 report 1: annotation_checks.cpp built (R1-R9, unnamed param, extern "C" via linkage blocks (no
  STOP), placed call by shape, B5, net 2 check_lemma_references (enk_routine, address constants, class template args;
  skips nodes under refused statements), scan_lemma_roots, sweep's ghost_routines_read); encode.cpp defects fixed from the
  first probe (positions inside a lemma at the macro line; sequence params refused by Part A for lemmas; address-taken
  refusal order; converted argument types refused; double refusal of a local class). 141 drafts probed: draft problems
  listed. Orchestrator: Diag::ghost comment corrected; cut frozen/l1 + proofs over tests/ as is; draft fixes relayed to
  test-mutator-l2 (Task A2, probes one at a time, share 2): unsupported_type tags kept, sequence params on ordinary
  functions -> ghost locals (record item 1), self_comparison contracts, lemma_nodes_* bounds.
- 14:32 edg-backend-l3 report 2 (363k at the end: retired): frozen/l1 cut (cerastes 00796955…, fe 4ca967f2…, selftest
  ef63adbe…; Diag::ghost comment corrected); rejections 3659 runs / 5753 lines: vs r7 only ghost_e_lemma.c and
  ghost_e_lemma_call.c changed (to verified); rejtexts 4 raw files (those two, both modes); cmpwalk 6 differ (4 r7 pp_
  files, 2 retired pins: text only); check-headers 9008 ok; format and gcc15 clean.
- 14:39-14:43 orchestrator on frozen/l1: regen 10403 written, 0 missing (165 s); diff -rq vs base/vpr: only the r7
  pair (harmless gone, control added): every other .vpr/.map byte-identical; VIR self-test 4435 + 1162, 0 problems,
  every base file identical, 50 new (all lemma_*).
- 14:44 SNAPSHOT refs/tmp/f3-s4-snap-l1 = b5a51565 (HEAD 3e70c9cc + src, include, encoding.md, il-inventory.md,
  notes/m5.md; not the lint WIP). Audit worktree m4.5f3-audit at it with frozen/l1 (a rmdir with unguarded variables
  was refused by the safety check; rerun with "${A:?}" guards). Smoke: a lemma program verifies there.
- 14:45 Audit L spawned (a04daa4de60a870bb) (Fable; briefing audit-l.md; 90 min; share 4; report build/m4.5f3/s4/auditor-report-2.md).
- 14:47 Part M briefing build/m4.5f3/s4/briefings/part-m.md (base for F2: l1-orch/vpr; lower.cpp not before Commit 6;
  no build until told). Spawned edg-backend-m (a043f14044180c10a; src/driver silicon_output.cpp, report.cpp; compile-only)
  and test-mutator-m (a7c7722e5d02293a6; harness tables + decreases_tree_swapped.c + viper-smoke pins; no runs).
## Agents alive (14:47)
- test-mutator-l2 aa8463e4d1e34fc81 (Task A2 draft fixes; then Task B run on frozen/l1)
- lint-owner a7da430339528824f (Part L lint rules)
- Audit L a04daa4de60a870bb (Fable, 90 min)
- edg-backend-m a043f14044180c10a, test-mutator-m a7c7722e5d02293a6
- 14:50 edg-backend-m report 1: silicon_output.cpp one kErrorKinds row ("Accessing predicate instance might fail." ->
  predicateinstance.no.access, category termination); report.cpp: that id accepted only with insufficient.permission
  and only by a row of that id (a termination.failed row does not explain it); compile clang/gcc15 clean; scratch probe
  as designed. Relayed the table entry to test-mutator-m; edg-backend-m resumed for driver self-test cases.
- 14:49 edg-backend-m report 2: driver self-test test_instance_measure_row (15 checks; scratch-linked 15/0); compile clang/gcc15 clean. Driver half DONE (waits for build).
- 14:57 test-mutator-m report 1: run_tests.py _VIPER_ERRORS row + test_run_tests.py sample; new
  tests/annotations/negative/decreases_tree_swapped.c (P3, twin of memory/own_tree_rec_both_trees.c; error termination
  @ L35 and @ L29, pre-registered); viper-smoke termination_instance_method.vpr (@ L18; reshaped: the hand-made swapped
  list gave only the ordinary error; the instance error needs a second recursive call on a consumed instance) and
  termination_instance_loop.vpr (@ L21, invariant true), each run on Silicon directly: one error at its line. viper-smoke
  has no map mechanism: the loop row's map is checked by the il-analyst's loop self-test case and the driver self-test
  (record note for As built). No runs of run_tests.py yet.
- 15:01 test-mutator-l2 report 2 (Task A2): 144 drafts agree with frozen/l1 (92/92 verify/error runs, 167/167
  rejected runs, harness's own comparison); tags corrected (unsupported_type, call_in_annotation, already_defined_with_pos
  #3369, spec_only_bad_form); goto pin 2 lines + a label pin; sequence drafts via ghost locals and a new pure countdown;
  nodes lemma contract; repeated errors per form (constexpr 2, consteval 3, = delete 3, noreturn 2) listed; EDG warnings
  listed as frontend-warning (two pins split by mode). Decisions (orchestrator): #550-D "set but never used" on a lemma
  local read only in a check: drafts restructured, KNOWN LIMIT (page + later fix), no harness change; repeated errors
  kept unless Audit L brings a reader fix round. Task B started: mv_l.sh, rm the two retired pins (Q-s4-2), run 144
  files -j 5 on frozen/l1, --check-headers.
- 15:05 test-mutator-l2 report 3 (Task B): 144 Part L files moved in, the two retired pins rm'd; run -j 5 on
  frozen/l1: 773 passed, 0 failed, 0 skipped, native-ok clang 255 GCC 255, 3 min 20 s; no correction after the move;
  --check-headers 9153 ok. tests/README.md:229 is wrong (discretionary warnings are counted by compare_diags): note.
- 15:08 orchestrator regen on frozen/l1 with the Part L tests: build/m4.5f3/s4/l1-orch2/vpr, 10495 written, 0 missing; vs l1-orch: 184 new files (the 92 Part L tests' .vpr+.map), no existing file differs. Relayed to the lint-owner for its final pass.
- 15:26 Audit L (Fable) report (build/m4.5f3/s4/auditor-report-2.md; 443 runs): NOT CLEAN. BLOCKING 1: tokens
  before CERASTES_LEMMA(...) (e.g. __attribute__((constructor)), [[gnu::constructor]], ((mode(QI))), alignas, extern "C")
  bind to the ghost attribute-declaration for cerastes and to the NEXT real declaration natively (the macro and its ; are
  nothing): k01.c verifies, gcc/clang builds exit 2 under ensures r == 0. IL does not record the prefix. Fixes on offer:
  (a) fork rule; (b) header: native expansion static_assert(1, "lemma"); (measured: harmful prefixes become native
  errors; __extension__, extern "C" absorbed harmlessly). Should-fix: 2 lemma local in its own initializer -> internal
  error (encode.cpp:29177); 3 lemma-call arguments not scanned by step 1 (encoder the one net; tags differ); 4 (a) contract
  clause notes at the CERASTES_LEMMA line, (b) record: argument rows at their own line vs precondition at the statement
  line; 5 pins missing (R2 system header, R9, attribute on a local, enum/_BitInt, reserved name, &param, finding 2,
  prefixes). Notes: 6 sweep routine set filled early; 7 sizeof(lem) accepted (harmless); 8 a lemma contract with the
  member atom cerastes_owns(n->value) of an owning-field node, verified correctly, unpinned (accept+pin or refuse M8);
  9 GNU ?: and compound literal in arguments; 10 il-inventory unbraced-arm row wrong; 11 M5: class template friend;
  12 over-refusals (instance-holding lemma calls in some loops; _Alignas local).
- 15:26 advisor (Audit L's blocking finding: the fix's design).
- 15:28 advisor answered (Audit L blocking): take the header fix, symmetric if possible: static_assert(1, "lemma");
  at the head of BOTH expansions, then [[cerastes::ghost(G)]]; under cerastes; any prefix lands on the static assertion
  in both readings (no prefix list, no scan); measure spelling/min language in the harness pedantic probe; harness
  self-test comparing every macro's tokens outside [[...]] both ways; pins = native compiles that must fail (harness
  self-test), one per prefix kind + control; owner question now (UNSOUND first; never reached main); same fix round:
  should-fix 2, 3, 4(a), note 6 (routine set at acceptance); record wording 4(b), note 7; note 8 pinned as accepted
  (l07 + l10 twins), a deviation; note 9 re-probe; finding 5 pins; Part M set aside as a patch before the l2 build;
  lint marker answer first so l2 is cut once; lint rules read before Commit 6; re-read: fresh Fable, 30 min, attacks:
  prefix on the raw attribute spelling, prefix through a wrapper macro or include boundary, a pragma binding to the next
  declaration; another prefix-class route -> stop and ask, no further patch.
- 15:32 orchestrator probes build/m4.5f3/s4/probes/anchor/: the symmetric form written out by hand: cerastes
  (frozen l1) verifies every prefix in C23 and C++20 (EDG accepts a prefix on a file-scope static_assert silently);
  natively g++ refuses __attribute__((constructor)), [[gnu::constructor]], alignas(8) before static_assert (1 error each)
  and absorbs extern "C" (0). The program means the same in both readings; a prefixed lemma no longer builds natively.
- 15:32 lint-owner report 1 (397k: retired): rules built (marker-keyed); NEEDS the marker line
   in lower.cpp function(); proofs 2237+59+118 tests OK, 0 newly refused over 19,275 files;
  deviations: L4 narrowed; assert sq_in rows not given R rules (record 0067 item 3; viper_mutate is their net); four
  amount/temporary shapes admitted from the C tests' Viper (each a killed mutant + twin). 12 of 92 C-test Viper files
  refused by OLDER rules (fail closed): (1) guard-copy count with sq_in(sq_drop(G,1)) (lemma_loop_sum_dispose + twin:
  s9.md's pinned limit); (2) framing row  with a unit in PRIOR
  (lemma_nodes_count_values + 3 twins). Proposed widenings for both (questions).
- 15:29 (see above; a shell quoting slip garbled two words of the 15:28-15:32 entries: the lint marker line is
  "// C/C++ lemma `<c_name>`" and the framing row is "assert PRIOR ==> (perm(P(v)) > none)").
- 15:33 Q-s4-3 to the owner (push + dialog): Audit L's blocking prefix route; ANSWERED 15:35: "Header anchor now
  (Recommended)": CERASTES_LEMMA = static_assert(1, "cerastes lemma"); in both readings, the ghost attribute after it
  under cerastes; pins = native compiles that must fail per prefix kind + control; the fork rule noted for M5b.
- 15:33 Part M SET ASIDE: refs/tmp/f3-s4-partm-wip = ac660dc2 (HEAD + 8 Part M files); copies in
  build/m4.5f3/s4/partm-aside/; working-tree files restored (git checkout HEAD for the 5 modified; the 3 new tests moved
  aside). Re-apply after l2's snapshot (3-way: test_run_tests.py will also change in the fix round).
- 15:33 record 0074 items 13 (the anchor, Q-s4-3; the property: same tokens outside [[...]] in both
  readings) and 18 (argument rows at their own position; "read as its static assertion") amended BEFORE code.
- 15:34 fix round l2 briefing build/m4.5f3/s4/briefings/fix-l2.md. Spawned edg-backend-l4 (aa75152a6c58fe573:
  header anchor, should-fix 2/3/4a, note 6, note 10, optional dedupe; builds l2 after the marker), il-analyst-m
  (a5880060dc46a4278: marker line now; Part M row after Commit 6), test-mutator-l3 (aa1535dd6bd96da7f: prefix pins in the
  harness probe + sibling macro check; finding 5 pins; note 8 accepted pair; run after l2). The lint-owner-2 is spawned
  when l2's regeneration exists. DEVIATIONS: D3 note 8 pinned as accepted (owning-field member atom in a lemma
  contract; advisor); D4 the header anchor changes item 13's "nothing to another compiler" (owner Q-s4-3).
## Agents alive (15:34)
- edg-backend-l4 aa75152a6c58fe573; il-analyst-m a5880060dc46a4278; test-mutator-l3 aa1535dd6bd96da7f
- retired: lint-owner a7da430339528824f (397k), test-mutator-l2 aa8463e4d1e34fc81 (298k), edg-backend-m (done, Part M
  driver set aside), test-mutator-m (done, set aside), Audit L a04daa4de60a870bb
- 15:35 il-analyst-m report 1: marker line in lower.cpp function() (lemma's own method only; __wf comment unchanged and contains 'C/C++ function': the lint matches at line start); compile clean; told edg-backend-l4 to build l2 when ready.
- 15:43 edg-backend-l4 report 1: frozen/l2 cut (after the marker). Header: CERASTES_LEMMA_ANCHOR_ per mode
  (static_assert C++11+/C23; _Static_assert C11/C17; __extension__ _Static_assert C89/C99; a typedef in C++98/03); the
  rest of <cerastes.h> already fails below C23 / C++11 (unchanged). Native: every harmful prefix refused by gcc and clang;
  extern "C" (C++) and __extension__ compile (harmless). Audit L k-set: k01,k02,k04,k06,k01x,k02x verify under cerastes,
  refused natively (fail safe); j-set: of 30 verified, only __extension__ / extern "C"/"C++" forms compile natively.
  Fixes 2, 3, 4(a), note 6, note 10 built; item 7 (dedupe) not done. Told: run the proofs into l2/.
- 15:43 test-mutator-l3 report 1: LemmaAnchorTests (7 tests, green on the anchor header): prefix pins on 4
  compilers (constructor, gnu::constructor, alignas, _Alignas, mode(QI), noreturn, deprecated fail natively; no prefix,
  __extension__, extern "C" compile), a twin with the anchor emptied, the sibling check over 32 macros (allow-list:
  cerastes_unfolding, record 0069 item 9; record item 13 refined); 18 drafts + 2 headers for finding 5 and note 8, all
  agree on l2 (q160: bitint parameter 2 errors; check-address-param unsupported_expression; note 8 twin marker at the
  return); R9 unreachable (R2 first; pragma/linemarker refused earlier): accepted, second net. Told: re-probe note 9,
  rerun the header classes; wait to move drafts until the edg-backend's proofs end.
- 15:43 lint-owner-2 spawned (ac448f05a079d5f47; fix-l2.md lint section: the two approved widenings + final pass on l2/vpr).
- 15:44 test-mutator-l3: note 9 on l2: lem(x ?: 2), lem((int){5}), lem((int){x}) verify (annotation-expression forms, no effect, sound; no pin); header classes 13 OK on the final header (6e1ef351). Waiting to move drafts.
- 15:55 edg-backend-l4 report 2 (proofs on frozen/l2): selftest 25 lemma files differ only in the marker;
  regen 10493: 45 lemma tests x 2 differ (marker line; maps: the clause notes' positions), 2 only in base
  (decreases_tree_swapped.c: Part M set aside, expected); rejections: 2 removed (retired pins), 99 added, 0 existing
  changed, 7 MISMATCH = note 6's regression (lemmas refused by check_signature before function_of now flagged unread);
  rejtexts: seq_macro_define_ghost/lemma.c text "line 218 of cerastes.h" -> 239 (header grew; no golden names a header
  line: checked); cmpwalk 8 differ (4 r7, 2 retired, the 2 shifted texts); check-headers 9150 ok. The C++ anchor became
  static_assert(true, ...) after the cut (1 gave an extra decision-0024 row per method in C++); record item 13 updated.
  Go for l2b (the note-6 fix in source).
- 16:01 edg-backend-l4 report 3 (DONE, 224k): frozen/l2b (cerastes 8f611894…, fe a783f9ea…, selftest
  713f768a… = l2's); selftest identical to l2; regen l2b/vpr 10493 identical to l2/vpr; rejections vs l1: 0 MISMATCH,
  2 removed (retired pins), 99 added, 0 existing changed; rejtexts: 169 added, 4 removed, 4 changed (header line shift);
  gcc15, format, check-headers 9150 ok.
- 16:01 SNAPSHOT refs/tmp/f3-s4-snap-l2b = a1993087 (HEAD 3e70c9cc + src, include, encoding.md,
  il-inventory.md, notes, test_run_tests.py, tests: Part L's 144 + rm of 2 retired pins; not the lint WIP, not the record).
  Audit worktree recreated at it with frozen/l2b. Audit L2 spawned (Fable, 30-45 min, share 3, auditor-report-3.md).
  test-mutator-l3 told: item 4 on l2b (mv_l3.sh, run -j 5, test_run_tests.py whole, check-headers).
- 16:22 test-mutator-l3 report 2 (item 4, on frozen/l2b): 18 tests + 2 headers moved in; run -j 5 over 162
  Part L files: 865 passed, 6 failed (all its own new files) -> q160 corrections (bitint parameter: one error after
  l2b; three files gained a frontend-warning line) -> re-run 22 passed; test_run_tests.py whole (E2E) 1339 OK
  (skipped 1), 1005 s; --check-headers 9168 ok.
- 16:26 Audit L2 (Fable) report (auditor-report-3.md; 328 runs): NO BLOCKING; no prefix-class route; anchor holds
  through wrappers, includes, every mode where a lemma program compiles. Should-fix: 1 a lemma is accepted WITHOUT the
  anchor (file-scope CERASTES_GHOST(G); and the raw [[cerastes::ghost(G)]];): the ; stays in both readings so the
  prefix never reaches the next declaration (dropped-; forms refused by EDG #1835/#2470; accepted ones natively refused
  or unchanged) - not the capped class; 2 [[omp::directive(...)]]; at file scope accepted (base too; decision 0011's
  hole for attribute-declarations; no wrong verdict built); 3 LemmaAnchorTests' must-fail compile uses -Werror (should
  not). Notes 4-8 (pins in tree now; #define static_assert empties the anchor, harmless; #ifdef __CERASTES__ by design;
  a pragma after the lemma; function_of fills the set for a callee).
  Orchestrator: take 3 (test change) + record the ; argument in item 13 for the raw spellings (the record's item 13
  names the raw form as the rule) with must-fail pins of the dropped-; forms; finding 2 to notes/handoff (pre-existing,
  home M5b: the IL keeps no attribute-declaration).
- 16:26 record 0074 item 13: the raw spellings' ; argument; notes/m5.md: attribute-declarations (Audit L2 finding 2) and the precise prefix rule for M5b.
- 16:26 test-mutator-mut spawned (aaaa1ea8ad8a17f12): Part L mutation lane (viper_mutate.py over the new error twins, private vpr-dir, -j 4; hand weakenings; survivors -> drafts or owed). test-mutator-l3 resumed: LemmaAnchorTests without -Werror for must-fail + raw-spelling pins.
- 16:30 test-mutator-l3 report 3: LemmaAnchorTests must-fail without -Werror (hard error required; 2 new tests), 15 OK; 8 raw-spelling files (lemma_raw_spelling.c under #ifdef __CERASTES__ with a plain #else for native-ok; lemma_file_scope_ghost.c; their twins; 4 dropped-; pins frontend-error wrong_entity_for_attribute #1835): run 36 passed; check-headers 9176 ok.
- 17:06 lint-owner-2 report 1 (DONE): widening 1 pure_guard_copy (X any sq_in first argument equal to the pf_
  argument text; battery 17/17 after 5 twins), widening 2 ghost_framing_row (PRIOR of guarded units; battery 23/27, 4
  equivalent by layering); lint over l2/vpr 10493 clean (final tree), over l2 selftest 4435 clean; test_lint_viper 2249
  OK, test_lint_mutate 59 OK, test_viper_tokens 118 OK; testdata/part_l from l2's own output (29 files). s9.md's
  guard-copy limit to narrow (mine). Audit LL spawned (Fable, 45 min; lint sha256 above).
- 17:08 orchestrator: s9.md guard-copy limit narrowed; regen on frozen/l2b (l2b-full/vpr): 10507 written, every l2/vpr file identical, 14 new .vpr (the tests added after l2: raw spelling, file-scope ghost, own header, owning-field member + twins); lint over the 14: clean.
- 17:10 test-mutator-mut report 1: viper_mutate over 29 Part L error tests (334 + 726 mutants); 89 new
  unkilled groups; 10 new must-fail drafts kill the killable rows (lemma token leak, self-call requires, argument
  overflow, drop past end in an argument, arg-through-instance requires, ensures overflow, application precondition in
  ensures, seq_at in contract, getter not held in contract, null pointer local deref); owed: sq_in(arg) rows (redundant:
  EDG #167 forces the exact element type), dead second ensures copy, tautological wf rows, old rules' texts.
  FINDING (diagnostics, not soundness): seq_at/seq_drop rows of a lemma's contract are reported at the CERASTES_LEMMA
  line (macro-generated nodes inside the outer macro take its position); orchestrator: KNOWN LIMIT, pinned
  (lemma_ensures_at_end.c @ L11), recorded, a later fix (session 5 or the handoff). Told: move the 10 in, run -j 4.
- 17:12 test-mutator-mut report 2 (DONE): 10 mutation-lane tests moved in; run 64 passed, 0 failed (native-ok 20/20); check-headers 9186 ok; no q160 correction; lemma_ensures_at_end.c header names the limit.
- 17:14 regen on l2b (l2b-full2): 10527 written, l2b-full identical, 20 new .vpr (the mutation-lane tests); lint clean.
- 17:14 a stray './--help/' (8,870 self-test outputs, 10:43 EST: an agent ran cerastes-vir-selftest --help, which writes there) moved to build/m4.5f3/s4/stray-selftest-help-dir (deleted at cleanup).
- 17:27 Audit LL (Fable) report (auditor-report-4.md; 152 mutated files): NOT CLEAN: BLOCKING 1 a lemma call at
  column 0 is not read by G5 (lint-only, nothing assumed; the d_ row of a cell read in an argument has no Silicon check);
  SF 2 temp pointer argument not tied to its assignment; SF 3 exhale admitted in a lemma body; notes (forged marker gains
  nothing; indented marker; measures Silicon checks; guard copy prefix; framing prior domain fn; older rules).
  lint-owner-2 resumed with 1, 2, 3, note 5. il-analyst-m resumed for Part M Task 2 (edit + compile-check only; Commit 6
  composed from snap-l2b's src).
- 17:27 questions.md 'M4.5f3 session 4' block written (owner answers Q1, Q2 of handoff §8, Q-s4-1..3; settled for review).
- 17:41 il-analyst-m report 2 (Part M VIR, private build, not build/cmake): lowered.h Check decreases_instance
  (method, loop), lower.cpp instance_measure_row (termination, predicateinstance.no.access, the record's text, at the
  measure's position), emit.cpp writes both map rows (.vpr unchanged), selftest.cpp table, selftest_cases65.inc (6 cases;
  git add -N); selftest_cases55.inc listpc_never_opens row count 1U -> 2U (F2: the map row added; verdict and .vpr
  unchanged: accepted under F2). Private self-test 4441 + 1162, 0 problems; 26 maps differ by added rows only (43
  lines, all decreases PL_ with a termination.failed row beside); Silicon: partm_method_tree_both_swapped gives P91 (c)
  exactly. Deviation: a lemma with an instance measure is unreachable (refused by item 16 (f) / record 0073 item 10):
  fail closed, no lemma case; record note.
- 17:52 lint-owner-2 report 2: the 4 fixes built (G5 on every call of a lemma; temp tied to the one assignment in the call's block; exhale refused in a lemma; marker at column 0); 16-mutant battery all killed; test_lint_viper 2253 OK, mutate 59, tokens 118; lint over l2b-full2 10527 clean, l2 selftest clean; Audit LL's probes rerun: every refused stays refused, the blocking ones now refused. Frozen copy build/m4.5f3/s4/lint_viper.ll2.py. Audit LL2 (Fable, 20 min) next.
- 18:08 Audit LL2 (Fable) report (auditor-report-5.md; 81 + 158 probes): the four fixes right, no flip from
  refused to admitted; NOT CLEAN: BLOCKING-class (lint only, older than Part L: the base lint admits a call in a __wf
  body) a lemma call in a __wf method not read by G5; SF a forward goto/label between the temp's assignment and the call;
  SF a call with a v_ target not dispatched to G5; notes (opening-line statements caught by the token check only;
  mut5.out stale but a rerun 16/16 killed; directory mode). lint-owner-2 resumed: three narrowings (no call in a __wf
  body at all; no label/goto between; dispatch whatever the target). Plan: mechanical confirmation (probe sets) and no
  third lint read (pure narrowings; the lint is a second net, nothing assumed) -> advisor checkpoint before Commit 6.
- 18:12 advisor (before Commit 6): probe the cell read in a lemma-call argument first (encoder question);
  compose Commit 6 from snap-l2b for src/include; refresh commit-6.msg (Audits LL, LL2, narrowings, ~180 tests);
  differential for the __wf narrowing over base Viper and selftest; the narrowings' read folds into Audit M's lint read;
  ask for a residue rule (every occurrence of a lemma method's name on a line G5 accepted); stop rule if compacted
  (orchestrator: no compaction observed: the whole session's transcript is in context); Part M: base l2b-full2/l2
  selftest, F2 may reach testdata/part_l maps, fresh lint-owner, list cases55 and the unreachable lemma row as
  deviations, whole test_run_tests.py before Commit 7; at close: copy cited probes/reports to internal/pending, the
  anchorless spellings as an owner question in §8, LemmaAnchorTests' strictness in §2, grep doc/ for "nothing to
  another compiler" claims for Part D.
- 18:12 probe (build/m4.5f3/s4/probes/cellarg/): the encoder writes , ,  before  (c1 verified; c3 precondition fails; c4 uninitialized; c5
  null-deref + permission without owns); the array form loc(...) (c2) is lint-clean; the pointer-cell form v_p.v_int is
  REFUSED by G5 (fail closed lint gap). lint-owner-2: admit it (+ residue rule + differential); test-mutator-l3: tests.
- 18:12 (correction of the entry above, whose backquoted Viper a shell ate): the encoder writes "assert v_p__0 != null",
  "assert perm(v_p__0.v_int) > none", "assert v_p__0.d_int" before "f_lem__0(v_p__0.v_int)".
- 18:15 test-mutator-l3 report 4: 6 cell-argument tests in tests/memory (2 positives: *p, a[0]; 4 twins: not held -> permission, precondition, uninitialized, array precondition), run 40 passed; check-headers 9192 ok. Lint on them: the lint-owner's.
- 18:17 regen l2b-full3/vpr: 10539, identical to l2b-full2 + 24 new files (the 6 cell-argument tests); the lint-owner told to use it.
- 18:48 lint-owner-2 report 3 (DONE, 310k): __wf body call refusal; label/goto between temp and call; dispatch
  whatever the target; pointer-cell argument shape admitted (exact three rows); residue rule; 27 mutants (3 equivalent);
  test_lint_viper 2260 OK, mutate 59, tokens 118; lint over l2b-full3/vpr 10539 clean, l2 selftest clean; differential
  base lint vs new over base vpr + selftest: 14813 files, 0 newly refused; LL and LL2 probe sets: no refused->admitted
  flip, W03/W04/W05/W11/T02/T02b/S13b/X11/Y01/S08/S09 refused. The narrowings' read folds into Audit M (advisor).
- 18:48 COMMIT 879d6f0f = Commit 6 (Part L): tree = HEAD + src/include from snap-l2b (verified identical) +
  internal (record, encoding, il-inventory, notes, questions) + scripts (lint, its tests, testdata/part_l,
  test_run_tests.py) + tests (188 new files, 2 retired pins deleted); 274 files. Index reset; selftest_cases65.inc
  re-added -N. Part M re-applied from refs/tmp/f3-s4-partm-wip (git apply --3way).
- 18:49 Part M whole in the working tree (14 files). edg-backend-m resumed: build m1, freeze, proofs (F2 map check, selftest, rejections, driver selftest, P3, gcc15).
- 18:49 lint-owner-m spawned (a30110a8138a57aab): KIND_IDS second id on instance-measure decreases lines, F2 testdata maps regenerated, lint over m1.
- 18:57 edg-backend-m report 3 (DONE): frozen/m1 (cerastes 0d042f38…); F2: 10541 regen, 10539 .vpr identical,
  538 maps + 782 rows, each on an instance-measure decreases line beside its termination.failed row with the same C
  position; coverage 786 lines (326 method, 460 loop), 0 on 400 getter lines; selftest 4441 + 1162, 0 .vpr differ, 26
  maps + 37 rows, 6 new cases; rejections 0 changed; driver selftest 218 (203 before); P3 both modes exit 1 with both
  errors mapped (L29 measure, L35 call); gcc15 31 ok; format 124 conform.
- 18:57 SNAPSHOT refs/tmp/f3-s4-snap-m1 = b4bef6c5 (HEAD 879d6f0f + Part M's 14 files); audit worktree recreated
  with frozen/m1. Audit M spawned (Fable, 30-45 min, auditor-report-6.md). test-mutator-m resumed: its 3 tests, the whole
  test_run_tests.py (E2E), check-headers.
- 18:58 record 0074 item 20 As built (Part M) written; commit-7.msg drafted.
- 19:10 test-mutator-m report 2 (DONE): 3 Part M tests 4 passed (26 s); test_run_tests.py whole E2E 1341 OK (skipped 1), 667 s; check-headers 9195 ok.
- 19:19 Audit M (Fable) report (auditor-report-6.md): NO BLOCKING; SF1 the record's and the test's account of the
  C witness's measure-line error is wrong (Silicon reports it for the later correct call after the swapped call's check
  failed; the row's named cause is pinned by the .vpr pin): record item 20 corrected (mine), test Pins line to
  test-mutator-m; SF2 lint placeholders __D<k>/__C<k> accepted literally: to lint-owner-m; notes: records 0071/0073
  pointers added (mine), loop row id checked by KIND_IDS, cases55 order-based (left), doc page (Part D), KIND_IDS not
  read (not written at the audit's time: its read folds into the close's advisor review / session 5).
- 19:19 test-mutator-m report 3: decreases_tree_swapped.c Pins line corrected (Audit M SF1); 2 passed. Records 0071/0073 pointers to item 20 (rewrapped).
- 20:41 lint-owner-m report 1 DONE: KIND_IDS (second id only on instance-measure lines filled by the two rules; instance_measure_rows_problem; non-check-line refusal of the id), Audit M SF2 (CELL_PLACEHOLDER_RE), testdata/part_m (6 cases), F2: 22 maps +30 rows by splice (accepted: whole regen would leak worktree paths and churn stale rows of payload_*), second row optional (accepted: driver exit 3 fails closed). Proofs: lint 10541 + 4441 + 135 clean; base lint 786/43/36 lines all "unknown id", new 0; test_lint_viper 2271 OK; test_lint_mutate 59; tokens 118; mutation 34 (5 equivalent).
- 20:42 lint-owner-m resumed for one last batch: `__U<k>` getter placeholder refusal + twin; lintcmp.py sys.modules fix + twin; one proof pass. Report 2.
- 20:45 advisor (before Commit 7): reconcile the message/questions/process note with report 2 (credit __U only as a
  precaution unless shown accepted); D6: a short capped Fable read of the lint's Part M diff beside the box check;
  pre-flight (targeted LemmaAnchorTests/native/Part M tests in the container before check.sh); Commit 7 tree (part_m
  untracked, lintcmp files); item 20 to state the lint rule as built; archive re-cut at close (cellarg .vpr/.map out);
  main still 333bb9f4 (checked: yes); §8 q1 estimate marked as such.
- DEVIATIONS (logged together, 20:45): D5 the lint's last Part L narrowings (Audit LL2's fixes, the residue rule, the
  cell-argument admission) committed in Commit 6 before their re-read; Audit M read them after (clean). D6 Part M's
  lint (KIND_IDS admission of item 20's id, the placeholder refusals) committed in Commit 7; its read: Audit MR (Fable,
  capped) beside the box check. D7 the VIR self-test case `listpc_never_opens` re-expected 1U -> 2U rows at its line
  (F2, the plan's Flip). D8 the loop form of item 20 has no must-fail C test (owner's Q-s1-1; a hand-made .vpr pin and
  the self-tests instead). D9 two existing assertions of test_lint_viper.py moved by one row each (F2 adds a row on
  their fixture's measure line): the node_folders cycle test and TreeRecursionRealTests' measure entry.
- 21:20 lint-owner-m report 2 DONE: UNIT_PLACEHOLDER_RE (`__U<k>` refused before substitution; twin + 4 mutants);
  lintcmp.py load_lint sets aside foreign sibling modules (twin; 4 mutants); lintcmp differential base 879d6f0f vs final:
  14988 files, 0 newly refused (786/43/6 gone, all unknown-id); lint 10541 + 4441 + 135 clean; test_lint_viper 2272 OK;
  test_lintcmp 13 OK; test_lint_mutate 59 OK. (__U credited as a precaution: not shown accepted before.)
- 21:30 record 0074 item 20: the lint's rule as built. commit-7.msg, questions.md reconciled with report 2.
- 21:33 COMMIT 17004054 = Commit 7 (Part M): 56 files; src identical to refs/tmp/f3-s4-snap-m1 (checked).
- 21:33 BOX: bundle c861c6dd..m4.5f3 -> lane ~/cerastes-e1e2/base detached at 17004054 (pins f6ef17b29e, 6b540aa45e,
  1636715fe4, no +); zombies 0; disk 367G free; old s1-s3 logs removed. Container m4.5f3-s4-check (--init true,
  CERASTES_JOBS=48, no-cap window): bootstrap --build-only > build/s4f3-boot.log, then pre-flight (test_run_tests
  LemmaAnchorTests SequenceHeaderPedanticTests; run_tests lemma_* + negative/lemma_* + decreases_tree_swapped + the two
  termination_instance pins) > build/s4f3-pre.log (PRE-OK at its end), then CERASTES_LONG=1 check.sh >
  build/s4f3-check.log; exit in build/s4f3-check.exit.
- 21:34 Audit MR spawned (Fable, briefing audit-mr.md, capped 30-40 min, auditor-report-7.md).
- 21:36 BOX pre-flight PASSED: build ok (incremental); test_run_tests LemmaAnchorTests + SequenceHeaderPedanticTests 15
  OK in the container (gcc and clang of ubuntu 26.04); run_tests lemma_* + negative/lemma_* + Part M pins: 799 passed,
  0 failed, native-ok clang 259, GCC 259. CERASTES_LONG=1 check.sh started (log build/s4f3-check.log).
- 21:52 Audit MR (Fable) report 7: ONE BLOCKING by the cap (lint only; not reachable from the encoder): a LEMMA whose
  requires holds a node unit with `decreases PL_tree__0(p)` and both rows is lint-clean (method-head rule ignores the
  lemma marker; lint_lemmas has no item-16 (f) rule; the lemma text was admitted since Commit 6, the row since Commit 7).
  SF2: mutant I13 tests the `, 0 + 0`, not a formal without a unit. Notes: 3 (method in no cycle, declared limit), 4
  (continuation line after a measure: CLI token check refuses; lint_vpr alone not), 5 (trailing comment), 6 (row
  order, note on first row), 7 (row above a lemma call: argument compared with callee's requires? NOT DETERMINED), 8
  (record 538/782 vs 540/786: the new test's 2 maps/4 rows), 9 (lintcmp's amount class matches `write` in C file names).
  Admission elsewhere tight (68 runs), out-set filled after the checks, placeholders 106/106 refused, lintcmp right.
  DECISION (the cap set at 20:45 with the advisor): fix issue 1 tonight (+ SF2 twin; note 7 determined by one mutant,
  fixed if a wrong argument is admitted); a fresh lint-owner (lint-owner-m was at 305k). The full check runs on
  17004054 meanwhile: the fix is a pure lint narrowing over lemma lines, proved by the lint over the same corpus (m1 =
  Commit 7's src) and test_lint_viper; logged as D10 (a lint change after the full check started).
- 22:20 lint-owner-m2 report 1 (150k): L5 (a lemma names PL_ only in the leak row; corpus 200 lemmas, 4 leak rows);
  witness 22 problems (checked by me: refused; lemma_owning_field_member clean); 8 tests + twins, 12/12 mutants; I13
  fixed; Task 3: the row above a lemma call is NOT compared with the callee's requires (wrong/missing/`assert true`
  admitted): fail closed (Silicon checks the call's precondition, row internal) -> named first step for session 5
  (handoff §3), notes s9.md, record item 19. Proofs: CLI lint m1/vpr 10541 clean, selftest 4441, testdata 135;
  lintcmp vs 17004054: 14982 files 0 newly refused; test_lint_viper 2281 OK; test_lintcmp OK; test_lint_mutate 59.
- 22:26 COMMIT 7e7a5e15 (lint L5 + record item 19/20). D10: a lint narrowing after the full check started (the check
  runs on 17004054); proved by the CLI lint over the same corpus (m1 = Commit 7's encoder) and the lint's self-tests.
- 22:56 FULL CHECK run 1 (box, 17004054, 48 jobs, 21:36-22:56) RED: 25,829 passed, 4 failed, 12 skipped; native-ok
  clang 4964, GCC 4964. All 4 failures one file: tests/annotations/negative/seq_macro_define_lemma.c (Part A, Commit 1),
  native-ok in both modes with gcc and clang: `#define CERASTES_LEMMA(...)` (to nothing) after the include was a benign
  redefinition while the native header defined it as nothing; since the anchor (Q-s4-3) the native header defines it
  as `CERASTES_LEMMA_ANCHOR_`, so -Werror refuses the redefinition. Missed by the session's runs (Part L's runs covered
  the lemma files, not seq_macro_*). Steps after the tests did not run. FIX (the test's body, not its expect lines):
  L10 becomes `#define CERASTES_LEMMA(...) CERASTES_LEMMA_ANCHOR_`, the test's own stated mutation ("what another
  compiler reads, but not what the front end reads") under the new header; test-mutator-fix spawned. Then run 2 of the
  full check at the final tip (also covers 7e7a5e15's lint in check.sh's lint step). D11.
- 22:57 test-mutator-fix report 1: seq_macro_define_lemma.c L10 -> `#define CERASTES_LEMMA(...) CERASTES_LEMMA_ANCHOR_`
  (body and L6 comment only; expect lines unchanged): 10 passed (both modes, native gcc+clang); check-headers 9195 ok;
  no other file redefines the macro. COMMIT 5772b440.
- 22:58 FULL CHECK run 2 started on the box at 5772b440 (bundle 17004054..m4.5f3; same container, 48 jobs):
  build/s4f3b-boot.log, build/s4f3b-check.log, exit build/s4f3b-check.exit; run 1's log kept as s4f3-check-run1.log.
- 01:01 FULL CHECK run 2 GREEN at 5772b440 (box, long tier, 48 jobs, 22:58-01:01 UTC = 17:58-20:01 NY): exit 0;
  25,833 passed, 0 failed, 12 skipped; native-ok clang 4964, GCC 4964; harness self-test 1341 OK; viper lint 10541
  clean; VIR self-test 4441 + lint 4441 clean; token table OK; walker oracle 136 goldens 1924 facts 0 failed; docs OK
  (29 html, 514 blocks, 0 problems). Owner had asked "let it finish".
- 01:05 BOX CLEANUP: container m4.5f3-s4-check removed; bundles m4.5f3-s4.bundle, m4.5f3-s4b.bundle removed; lane refs
  refs/tmp/m4.5f3-s4, refs/tmp/m4.5f3-s4b deleted; logs s4f3-boot, s4f3-check-run1, s4f3-pre, s4f3b-boot, the exit file
  removed (s4f3b-check.log kept, green evidence); lane clean at 5772b440; no process of ours; zombies 0 before, 0 after;
  345 GB free (367 before: the lane's build tree).
- 01:12 status entry inserted in internal/status.md (before session 3's); internal/handoff.md replaced (171 lines);
  close-out commit next.
