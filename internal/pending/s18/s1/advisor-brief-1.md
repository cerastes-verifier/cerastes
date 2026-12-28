# Advisor brief 1 (Fable; the row's one advisor call): the read of S18's two record sections before they are filed (Commit R)

Session: S18 session 1. Worktree W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18 (branch s18 = main fceea164a0 + documents). Plan: W/.claude/plans/s18-header-contracts-and-guarded-links.md (Context, §1, §2, §3). State log: W/build/s18/s1/orchestrator-state.md. Your report: W/build/s18/s1/advisor-report-1.md (you cannot write: hand it back whole; I save it).
Kind of call: design read of a decision record's rule text before it is filed, before any code. It blocks Commit R and so the code of Part H.

## What to read
1. W/build/s18/s1/orch/record-0076-S18.md: Part H (question 842, **unsound today**), items 25 to 30, to be appended to W/internal/decisions/0076-function-pointers.md. **This is the one that matters most.** It is built today (Commits 1 and 2).
2. W/build/s18/s1/orch/record-0073-S18.md: Part U (question 1210, fails closed), item 19, to be appended to W/internal/decisions/0073-owning-trees-and-mutual-cycles.md behind item 18. Built in session 2; its tables run before its code.
Evidence: W/internal/pending/s18/planning/ (survey-842.md; cold-read-1.md to 3: thirteen ways through earlier texts; survey-1210.md; spikes/), and today's tables: W/build/s18/s1/il-analyst-report-1.md (corpus), -2.md (carriers), -3.md (what an accepted define can reach), probes in W/build/s18/s1/il-analyst/probes/. A finished build stands at W/build/cerastes (`--cerastes_verify_selftest=silicon_timeout` stops before Silicon: "Silicon did not finish within 0 seconds" means accepted; otherwise at most 2 runs through W/build/s18/s1/tools/memrun).
Code that exists: src/backend/macro_channel.cpp (records, `root_of`, `seq_is_protected`), src/backend/pp_scan.{h,cpp}, src/driver/two_readings.{h,cpp} (`tokenize`, `Stream`), src/backend/encode.cpp `reject_private_names*` (12154 on) and `verify_encode` (54640 on), src/driver/verify_main.cpp (the order of the gates).

## What changed against the plan's §2 H, and why (please test each)
a. The header's end and "own text" are judged on the front end's own preprocessor output plus the invocation records, not on raw text: §2 H's "balanced brackets, ends behind `;`, `}` or a directive" accepted `ensures(r, r ==` + `#if 0` `3)]];` `#endif`, and `static const int N =` + `#endif`, and refused a verified test (a header that ends in CERASTES_LEMMA(...)).
b. The primary file opened again is refused; `__BASE_FILE__` and `__INCLUDE_LEVEL__` in a user header are refused.
c. A line of ordinary text in a skipped group counts as nothing (§2 H said: as live).
d. Item 27 names every permission atom, `cerastes_live` included (§2 H: "an ownership atom, a range atom or a predicate application").
e. `-D_GNU_SOURCE` is no way out (0011 item 2 refuses it).
f. Items 25 and 26 run in the driver, behind the comparison of the two readings; the back end hands over the records and the list of files.

## Questions
1. Is there a pair of files inside item 29's claim that still verifies one header contract under two meanings? In particular: N1 to N3 (a token or an invocation that crosses a file end; a stream that names a file wrongly; what the output does not show), (i) and (ii), what the primary file writes BELOW the last include (item 27: completions, composite types in C, a tentative definition, a redeclaration, a default argument, an explicit specialization, an attribute behind `}`), and the `Still trusted` list: does it name everything that is left?
2. Item 27: is `cerastes_live` rightly in (recommended: yes, fail closed), and is "only compared, copied or passed on" safe as written? Is "the front end moves `decl_position` to the definition" enough to tell "defined in the primary file" for every kind of type (enumeration, typedef of an unnamed structure, a member structure, a class with a base)?
3. Item 28's order: does "report only in a run that has no other report" leave a run that ends as verified though an item of these would have reported?
4. Part U, item 19: is `C` as defined always weaker than or equal to what a guarded read needs, does its range rule hold for every statement form of item 18, and does "what can newly fail" miss a class that could make a WRONG program verify (not only a correct one fail)?
5. Anything the texts forget to refuse, or claim too much.
Recommended answer: file both, with your changes. Every option of mine above is the fail-closed one. Please order your findings: must change before filing; should change; notes.
