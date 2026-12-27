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
- rule text against the approved §2 (to counsel, then the advisor): value 3 of the field is 'an enumerator as named' (F6), not 'an address as written' (no consumer: every address constant that a test reads keeps its expression).
- one Silicon run to confirm O1 (question 2011).
- il-analyst-2 (T-C) ran beside il-analyst (T-N's end): two instances of one role for a few minutes.
## Fable calls
- 02:26 spawned il-analyst-2 (T-C, briefings/il-analyst-2.md) beside il-analyst (deviation: two instances of one role overlap; disjoint files).
- 02:31 counsel call 1 spawned (T-O half of the rule text), S/briefings/counsel-1.md -> S/counsel-report-1.md
- 02:32 edg-backend-A part 1 done (F, lane, builds, base suites = M5b s3's known differences: 6 and 5; T-C lists; T-D: 19 tests, printed always). Resumed for 0037-0039 on their branches, before the record (order deviation: they do not depend on it; merged into F in the plan's order).
- 02:42 il-analyst-2 done: S/tables/tc.md; M9 can be built (8 places); report S/il-analyst-2-report-1.md
- 02:43 M9 changed: the operand remembers the literal's range (no IL position moves; strings, nullptr, enumerators covered); counsel call 2 spawned (counsel-2.md -> counsel-report-2.md)
- 02:49 counsel call 2 answered (S/counsel-report-2.md), taken whole but the #embed flag (exclusion dropped: the bytes are literal tokens by the language and cerastes refuses the directive); E22, E23 added. Advisor (Fable) called: advisor-1.md -> advisor-report-1.md
- 02:58 edg-backend-A: 0037 c16e22601a, 0038 dcbb4a95ba, 0039 7f1982a3cb committed on their branches with tests; `changes` equal to upstream's. 0039 changes acceptance at namespace/block scope outside clang mode; at its merge into F re-record GH-pp-events-attributes (one warning, line 53). A sixth upstream bug (0040, open, not fixed: deviation, a document only). edg-backend-A at 443k tokens: retired; next instance edg-backend-A2 from S/edg-backend-A-state.md
