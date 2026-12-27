# M5b keep-written, half A, session a1: the orchestrator's state log
Plan: W/.claude/plans/m5b-keep-written.md. W = .claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/a1, C = ~/Documents/cerastes/edg-compiler,
F = .claude/worktrees/keep-written-fork (branch cerastes-keep-written from 9a224d16f2). Old computer: mborland@192.168.1.167, lane ~/cerastes-lanes/keep-written.
Fable calls allowed: the advisor's read of §2 + tables before Commit R; Audit M. Questions 2011 to 2059. Stop rule: ~10 h from 01:52Z (11:52Z) or first split point after a compaction.

## Steps (UTC)
- 2026-12-27 01:52 start. Plan, handoff, 0020 amendment, edg_bugs/README read. Upstream main is still 6c9d69db9f. Old computer idle (load 0, only lane `base`), zombies 0. This workstation: load 12-18 from m4.5e1f's session (lint, one verify); s15 session 2's worktrees present.
- 02:00 the pin's front end frozen from m5b's finished build (9a224d16f2, code of 9ee8ac2ba2/53dd9983f8): S/pin/{cerastes-fe,cerastes,cpfe,fe.sh}. cerastes.h must be read by the path baked into the binary (m5b/include).

## Agents
- 02:38 counsel call 1 answered (S/counsel-report-1.md); all wordings taken into S/record-0084-draft.md but its Q5 options: its reading (the operand of sizeof "ab" in a bound is dropped) is not what the front end does (S/orch/o1/s1.il: is_type FALSE; no type operand in the two named tests), so no expect: line changes and no owner question. `char a[sizeof __PRETTY_FUNCTION__]` is refused today (q1..q6).
- 02:27 il-analyst part 1 done (582k tokens: retire it): tv1, to, tu, tn. All five bugs reproduce on upstream. F1-F6, O2, O3 are changes of rule text for 0084. Report S/il-analyst-report-1.md, counsel S/counsel-report-il-analyst-1.md.
- 02:05 test-mutator-A part 1 done: wrong-programs.md (62 = 17 own test + 12 sibling + 33 none; pin refuses the 29, accepts the 33). For half B: (1) 0036 flips two Commit 3 tests (reject_constant_dropped_bound_wrong, ..._sizeof_wrong): expect: question after Step 0; (2) maybe ..._converted_wrong, ..._loop_wrong; (3) an existing encoder fault, fail closed: exit 3 on int b[x] with x = compare (rows 27, 29, 47, 48). Report S/test-mutator-A-report-1.md.
- 01:54 spawned: edg-backend-A (briefings/edg-backend-A-1.md), il-analyst (il-analyst-1.md: T-V, T-O, T-U, T-N), test-mutator-A (test-mutator-A-1.md: wrong-programs.md). State files S/<role>-state.md. clang4 busy with S15's full check: suites go to the old computer.
## Runs
- 02:27 (outside the plan's budget, deviation) one Silicon run: S/orch/o1/p1.cpp VERIFIED r == 18, g++ 16 binary returns 22, clang 21 18. No-prover hook over 27 forms (S/orch/o1/*.cpp).
## Questions
- 2011 ANSWERED by the owner, 02:29Z: "A" = (a): half B closes it with C3 (a type operand whose array has no written bound is refused); handoff §5 states the hole until then.
- 2011 (UNSOUND, older, in main; 02:27): sizeof(__typeof__(__PRETTY_FUNCTION__)); asked by push and text; timer 15 min; recommended (a) half B closes it with C3. Blocks nothing in half A.
## Deviations
- second Silicon run (t2.cpp, the __FILE__ half of 2011), asked for by the advisor.
- 0037-0039 fixed before Commit R (upstream crash fixes, not in the record); a sixth bug file, 0040 (open).
- rule text against the approved §2 (to counsel, then the advisor): value 3 of the field is 'an enumerator as named' (F6), not 'an address as written' (no consumer: every address constant that a test reads keeps its expression).
- one Silicon run to confirm O1 (question 2011).
- il-analyst-2 (T-C) ran beside il-analyst (T-N's end): two instances of one role for a few minutes.
## Fable calls
- 2 of 2: Audit M on kw-snap-3 (04:25Z). None left.
- 1 of 2: advisor, record 0084 before Commit R (02:4xZ to 03:0xZ). Left: Audit M.
- 02:26 spawned il-analyst-2 (T-C, briefings/il-analyst-2.md) beside il-analyst (deviation: two instances of one role overlap; disjoint files).
- 02:31 counsel call 1 spawned (T-O half of the rule text), S/briefings/counsel-1.md -> S/counsel-report-1.md
- 02:32 edg-backend-A part 1 done (F, lane, builds, base suites = M5b s3's known differences: 6 and 5; T-C lists; T-D: 19 tests, printed always). Resumed for 0037-0039 on their branches, before the record (order deviation: they do not depend on it; merged into F in the plan's order).
- 02:42 il-analyst-2 done: S/tables/tc.md; M9 can be built (8 places); report S/il-analyst-2-report-1.md
- 02:43 M9 changed: the operand remembers the literal's range (no IL position moves; strings, nullptr, enumerators covered); counsel call 2 spawned (counsel-2.md -> counsel-report-2.md)
- 02:49 counsel call 2 answered (S/counsel-report-2.md), taken whole but the #embed flag (exclusion dropped: the bytes are literal tokens by the language and cerastes refuses the directive); E22, E23 added. Advisor (Fable) called: advisor-1.md -> advisor-report-1.md
- 02:58 edg-backend-A: 0037 c16e22601a, 0038 dcbb4a95ba, 0039 7f1982a3cb committed on their branches with tests; `changes` equal to upstream's. 0039 changes acceptance at namespace/block scope outside clang mode; at its merge into F re-record GH-pp-events-attributes (one warning, line 53). A sixth upstream bug (0040, open, not fixed: deviation, a document only). edg-backend-A at 443k tokens: retired; next instance edg-backend-A2 from S/edg-backend-A-state.md
- 03:15 advisor (Fable) answered (S/advisor-report-1.md): B1 to B3, S1 to S6 all taken. Two runs beside: t2.cpp VERIFIED (sizeof(__FILE__) in a bound: 115; g++ 115 or 7 by the path's spelling), no-prover hook on t1..t10. **Commit R: 365e4e492e** (record 0084 filed).
- 03:15 spawned edg-backend-A2 (0035, then the field; then 0036, the event, the merges); test-mutator-A resumed for part 2 (fork tests).
- 03:30 0035 committed 53a6d891fb, merged into F 11651d4f94 (report S/edg-backend-A2-report-1.md; K = the whole subtree, also enk_temp_init). Bug 0041 (open, document only). Audit X spawned (Opus) for 0035, 0037-0039; resumed for 0036 later.
- 03:31 test-mutator-A part 2: 8 tests GH-constant-origin-* in F (untracked, for commit 2); names: origin, cno_*; waits for a build (relayed to A2).
- 03:45 the field built (lane label m84, uncommitted); B0/B9 template-argument lists settled at 0 (fail closed); snapshot kw-snap-1 asked for; il-analyst-3 spawned (T-V second pass first, then T-W, T-I), builds cerastes-fe locally (deviation: a fork build on this workstation).
- 03:51 Audit X (Opus) done: APPROVE 0035, 0037-0039, no blocking (S/auditor-report-x1.md); F1, F2 (0035), F5 (0039's merge) taken; F3 (forms that still lose the expression, fail closed) to notes; F4 = the six suites at the final tip. Bug 0042 (open). For half B: a constant can hold a direct expression AND a scope reference (C1 (a) takes both).
- 03:53 T-V finding 1 (fail closed): parenthesized literal operand of sizeof/alignof/typeof loses the mark; relayed to A2 for kw-snap-2.
- 03:56 0035 amended for F1/F2: 8a9b3c6d0b (was 53a6d891fb); F remade on it. Auditor X re-reads the hunk with 0036.
- 03:57 kw-snap-2 = 6903acd70c (field on amended 0035, base 076e847a14; trapped-paren fix); lane label m85 follows.
- 04:00 test-mutator-A2 items 1-4 done: 9 tests pass on m85; m9-bites.md. For record 0084 'As built': the one-macro limit is shown by (L ? L : L), not by a computed condition; without FULLY_RESOLVED_MACRO_POSITIONS M9 is blind inside one macro; a builtin that keeps its range was not kept in any case tried.
- 04:01 six suites on F's snapshot: 0035 aborts cpfe-cp on regressions/gh-725 (4 cases): in_file_scope() asked of a constant on the stack. A2 re-amends 0035 (K only at a constant node in a function's region). Auditor X to re-read the hunk, with this question: can a function-region node point at a stack constant?
- 04:19 question 2012 (M6 for strings, fail closed) settled as (a) by the orchestrator, relayed; record 0084 M6 amended (uncommitted), questions.md.
- 04:22 T-V finding 2 (fail closed, stops commit 2): C23 fixed-type enumerators unmarked (3 verified tests); relayed; kw-snap-3 will hold it, M6-strings and gh-725.
- 04:24 kw-snap-3 = d95d9a74d6 (base af87a2a638; 0035 = fe443d74f1; binary m86). Auditor X resumed for the amended hunk.
- 04:25 T-V second pass on kw-snap-2: no computed value holds a field over 1.9M constants; M4 holds; only the C23 fixed-type enumerators met no clause (fixed in snap-3). Record 0084 reworded: C1 (a) where both an expression and a reference stand, (c) empty bases, M1 elided braces, half B's six files. Audit M (Fable) spawned.
- 04:26 edg-backend-A3 spawned (0036 in its own worktree, the event as a patch; F passes to it after A2's report 2). Deviation: two edg-backend instances overlap, disjoint trees.
- 04:31 il-analyst-3: C3 (ii) read literally refuses every C assert (26 verified files): C3 (v) added to 0084 (gate passes over a decayed string nobody reads).
- 04:32 event line format fixed by A3, relayed; test-mutator-A2 resumed for the event's tests.
- 04:33 Audit X re-read 1: APPROVE fe443d74f1, nothing open. Owed: 0036. For notes (fail closed): an enumerator whose value is a lambda call stays a bare number in a case label and a template argument.
- 04:38 test-mutator-A2: event tests written, match m-ev (27+27+10 lines); C5 tightened in 0084 (operator and invocation positions stay checked). For half B's Step 0: a chain can hold __COUNTER__ 'defined at no position': cerastes refuses it.
- 04:41 the three -written event tests stay out of F (no suite configuration has FULLY_RESOLVED_MACRO_POSITIONS): kept in internal/pending/.../fork-tests-by-hand, run by hand at each upstream merge.
- 04:56 edg-backend-A2 done and retired (864k tokens): commit 2 = 789b19d6a7 on af87a2a638. Six suites on kw-snap-3: no abort, no new failure; differences: 10 new tests, origin: lines in 22 tests, M6: gnats-26294 (IL numbers), gnats-27216 cp (generated ((int)0)): the last is not in the plan's list -> counsel. F passed to A3. test-mutator-A3 spawned for the recordings.
- 04:57 the event committed on F: b44db95e4d (code; recordings to come by amend). Audit P (Opus) spawned.
- 04:57 Audit M F1 (UNSOUND in the rule, not in the fork): an instance's argument constant is the first naming's. 0084 C3, Table O, Not built amended: no template argument accepted by the field. T-V's data asked for verified tests that name such a type.
- 05:03 dry-run finding 3 (fail closed; C++ with libc++ would refuse every ""): static_assert messages and attribute strings share with literals and clear them: fix = not shared (0084 M6 amended); sent to A3 for one amend of commit 2 after Audit M.
- 05:04 test-mutator-A3: the recordings of 789b19d6a7 read line by line: no stop; gnats-26294 and gnats-27216 change as reported. The event's recordings owed when A3 has made them.
- 05:07 0036 = 9e8bb66e3a on its branch; auditor X resumed for it. Event amended bf489aff27 (tests only).
- 05:10 Audit X: 0036 APPROVED (9e8bb66e3a). F6 = bug 0043 (open; wide comparisons' sign), F7 = 0036's text corrected. Audit X closed: 0035 to 0039 all approved.
- 05:15 AUDIT M (Fable) done: FIX FIRST. F3 (UNSOUND, older, in main; confirmed: S/orch/f3/h1.c VERIFIED r == 2, gcc-16 binary 1, clang 2: third Silicon run), F1 (rule closed in 0084), F2 (__generic), N1-N5. Question 2013 pushed; timer.
- 05:16 record 0084 gains D (bug 0044) and the M9/M5 corrections; bug file 0044 (reproduced on upstream by the generated C); A3 has the list (I) 0044, (II) the amend; kw-snap-4 asked for.
- 05:16 T-V second pass on kw-snap-3: EMPTY in the gate (17,344 runs, 9,053 files); 1.93M/2,213/469 fields all true; no test names a type with a constant template argument. T-W first pass: all 62 have a rule. T-I pending; rerun on kw-snap-4.
- 05:17 edg-backend-A3 handed back (context): event a0ccf7ea1a on 789b19d6a7; 0036 9e8bb66e3a (suites owed). Settled by me (fail-closed problem, truthful mark): the string argument of a literal operator's call holds value 1 (0084 M2). edg-backend-A4 spawned: 0044, amend, merges, final tip.
- 05:18 T-I on kw-snap-3 stopped (the build is being replaced): runs once on kw-snap-4.
- 05:19 Audit P (Opus) done: APPROVE the event's code; P1 = upstream bug 0045 (pop_macro's position; reproduced; refused today by program_macro_in_system_file [run]) -> A4 fixes it on a branch; P2 = C5's reason corrected, the driver's check stays; P3 = half B must test the three operand places. 0084 C5 amended.
- 05:30 question 2013: no answer in 15 minutes: (a) taken and logged; (b) left open to the owner in the handoff.
- 05:34 il-analyst-3 done (T-I partial: 6 libc++ files differ by M6 only, the 9 dropped-constant tests as expected). il-analyst-4 briefed for kw-snap-4.
- 05:39 kw-snap-4 = 5c4f87e028: field e22b6a13d3, event 010f341882, 0044 c614f4d7a4. il-analyst-4 and re-read M2 (Opus) spawned. Check: (B) keeps eok_parens.
- 05:52 re-read M2 (Opus): APPROVE amend e22b6a13d3 and 0044 c614f4d7a4; S1 -> 0084 C6 (keyword __generic refused by half B), S2 tests -> A4 (one more amend, tests only).
- 05:52 documents committed: ad34371d50 (0084 as amended, questions 2012/2013, notes, evidence). Bug files, upstream draft, as-built wait for the final hashes.
- 06:0x context compacted (stop rule: close at the first split point after it; half B is not started).
- 07:15 il-analyst-4 done (S/il-analyst-4-report-1.md): T-V gate empty on kw-snap-4, T-I once (24,322 runs), T-W second pass; no unsound finding. (B): no eok_parens in cerastes's configuration, no verified test loses anything. Limit: kw-snap-4 lacks 0036-0039, 0045.
- 07:16 A4's final tip F = 59dcfb6e98 (field a8fafbf1ee, event 8f77e97627, merges 0036..0039, 0044 d864b360cc, 0045 5cc08e6f5c); six suites on it running in the lane since ~07:02 (runs/six-fin). Code changed after re-read M2 (literal operator template's string marked; 0045 never audited) -> re-read M3 (Opus, 45 min). T-V/T-I again at the final tip (plan §6) -> il-analyst-5. Unread recordings -> test-mutator-A4.
- 07:17 spawned: soundness-auditor M3 (Opus), il-analyst-5, test-mutator-A4. Alive: those three and edg-backend-A4 (six-fin).
- 07:19 drafts: S/status-entry.md, P1/handoff-passages.md, S/tools/fill_docs.py (needs S/tv-final.txt and final hashes)
- 07:21 counsel-3 briefing written; goes out when A4, il-analyst-5, test-mutator-A4 and M3 are back
- 07:21 test-mutator-A4 done: no wrong recording at 59dcfb6e98 (S/test-mutator-A4-report-1.md). Its item 1: 0084 M5's sentence on a cleared container's members vs the code (one site).
- 07:21 record 0084 M5/C1 (e) corrected (uncommitted): members of a cleared container keep their field; a member read from a folded list needs the container judged too (N-c of re-read M2). For counsel 3 to read.
- 07:23 re-read M3 (Opus) done: APPROVE all five items (S/auditor-report-m3.md). S1: bug 0045 also gives a wrong VALUE.
- 07:24 S1 confirmed with the pin's verifier (three small Silicon runs, deviation): S/orch/m3/pop.c and .cpp VERIFIED r == 2 (exit 0); pop1.c (r == 1) refused; gcc-16's and clang-21's binaries return 1. UNSOUND, older, in main. Question 2014 pushed 07:25, timer 15 min; recommended (a) half B closes it with the pin.
- 07:29 edg-backend-A4 done (S/edg-backend-A4-report-1.md). FINAL TIP 59dcfb6e98; six suites in both configurations: only the base's differences (checked in the lane's run.log); no trailer; seven bug branches each one commit on 6c9d69db9f; nothing pushed (org: cerastes 9a224d16f2, main 6c9d69db9f; upstream main still 6c9d69db9f at 07:30). All audits passed (M/M2/M3, X, P).
- 07:34 counsel call 3 answered (S/counsel-report-3.md): proceed after changes. B1 (C1 (e): every container out to the root), B2 (2013's hole is any _Generic that selects an enumerator), B3 (T-V on the final tip); S1-S8. All taken. Question 2015 settled by counsel as (a): two old recordings taken; the ten other configurations stated as not run.
- 07:35 edg-backend-A5 spawned (S5: 0035's suites at fe443d74f1; S2: a text-only commit on F). il-analyst-5 asked for S8 (attr_dropped_using_enum_linkage.cpp).
- 07:4x documents changed for B1, B2, S1, S3, S4, S6, S7, counsel's part 4 (0084, questions 2013/2015, notes m5b/m8, passages, status draft, bug 0044); runs of 2014 kept in P1/tables/m3/runs.txt (two more small Silicon runs).
- 07:4x A5: text-only commit 27b2162025 on F (new tip); 0035's suites at fe443d74f1 equal upstream's but for its own recorded ABORT (bug 0041's error).
- 07:40 question 2014: no answer in 15 minutes: (a) taken and logged; (b) left open to the owner.
- 07:4x A5 done (S/edg-backend-A5-report-1.md): tip 27b2162025 builds (m-fin2). fe443d74f1's message says its statement-expression test 'is not run with' the C++ back end; it is run and recorded as ABORT: noted in bug file 0035.
- 07:4x old computer cleaned: lane keep-written (62 GB) and the EDG image removed; containers 0, zombies 0 before and after.
- 07:43 waiting for il-analyst-5 (T-I part 5 of 9). Then: tv-final's @SWEEP@, @FLIPS@, status @FINALSWEEP@/@CLEANUP@, local cleanup, status.md, close-out commit.
- 08:05 il-analyst-5 done (S/il-analyst-5-report-1.md): final tip: T-I 10 runs differ (all 0036, negative tests), T-V gate unchanged, no computed value holds a field; all 62 wrong programs refused at the tip by today's encoder (no prover); 8 tests are expect: candidates for half B. B3 of counsel 3 met.
- 08:1x status entry in internal/status.md; local scratch removed after this line; close-out commit follows. Processes of the session here: none. Zombies here: 1 (the desktop's speech service, older than the session).
