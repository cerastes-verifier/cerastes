# Re-plan of 2026-12-04: efficient sessions (the consumer rule, M4.5e3 and M4.5e4 to M8, the lint, the session rules, the document budgets)

A planning session, documents only. The owner asked for a post-mortem of M4.5e2 session 3 (17 h 11 min, Part C built
and not committed) and whether development time is used efficiently, then: "Follow your recommendation for each of
the 4 decisions and re-plan. We also need to make sure that the plan and handoff are always being cleaned up at the
end of planning sessions … Once the planning is done provide me the commands that I need to run the newly replanned
session", with new references in `plan.md` to research, and: "we also need to make sure the session ends with cleanup
of all unneeded docker containers and files that were generated here and on any machine we ssh into."

## 1. What the post-mortem measured

From the session transcripts on this workstation (active hours exclude gaps over 15 minutes):
- **Session 3:** 17.2 hours of wall time. The orchestrator was alone for only 41 minutes and agent start-up took 46
  minutes in total over 67 launches; 33.6 agent-hours ran at an average concurrency of about 2. About 80% of agents'
  shell time was running or awaiting checks. Two serial stretches set the length: 10.6 hours of lowering by 16
  back-to-back il-analyst instances (the plan gave all of Part C, audit included, 5 hours), and 5.9 hours of audit,
  fix and re-audit on the joined tree, of which three full Fable re-reads (3.1 hours) chased one rule (question 543,
  Part C's item 10) for findings that all failed closed, and still ended with one open. Nothing could stop it: the
  only split point was Part C's single commit. Question 532 was known at 03:11 UTC and put to the owner as a dialog
  at 13:41; the answer took under a minute.
- **The trend:** M4.5 began on 2026-10-27; since 2026-11-04, 20 execution sessions and about 175 active hours. M4.5e1e2
  (arrays of structures and arrays of arrays) took 6 sessions and 62 hours; no owed port uses either. Agents per
  execution session rose from 5 to 16 (early November) to 11 to 32 (M4.5e1e2) to 67 (session 3). The handoff grew from
  548 to 2,579 lines (260 KB), `plan.md` from 29 KB to 80 KB, a session plan from 30 KB to 146 KB, the questions from
  77 to 544. Session 3's orchestrator read about 225K tokens before its first agent and compacted after six hours.
- **The lint** (record 0067's context): 12,137 lines; its own real catches are in the trust-point family; every row-rule
  refusal of real text found was a false alarm; it narrows the language and pinned encoder text; 8.0 agent-hours in
  session 3 and the commit's blocker.
- **The code's structure:** the survey of 2026-12-01 (`internal/notes/m4.5.md` and `.claude/plans/m4-replan-order-and-homes.md`
  appendix B) counted about 49 per-shape sites in about 65 functions of `lower.cpp`; a cross-cutting form touches
  each. Whether to build new shapes on `vir::LeafPath` (question 421) stays a measured decision; it moves to M8 with
  M4.5e4 (H1 as narrowed adds no array shape).

## 2. The owner's decisions (2026-12-04, each the recommendation)

1. **The consumer rule.** A form is built only when an owed port, an acceptance item, a later session's stated input,
   a tutorial example or an example the owner named needs it; every other form is rejected at its C line with a pin
   (fail closed) and listed in M8. Reverses the "completeness now" default for M4 only. In `plan.md` (M4 and "Against
   depth" rule 4) and `.claude/agents/orchestrator.md`.
2. **M4.5e3 and M4.5e4 move to M8** (reverses question 420 (a) and (b)); about 7 to 9 sessions out of M4; their notes
   are in `internal/notes/m8.md`.
3. **The lint:** record 0067 (trust-point rules stay a gate; row rules freeze behind a Silicon mutation check after
   spike S55; reverses 407 to 409).
4. **A finding that fails closed and is still open after three audit rounds is pinned with a home and committed.**
   Applied at once to session 3's open finding F1 (option (3), record 0065 item 10, "Decided").

And the changes to how sessions run (the post-mortem's list, approved with the decisions): commit each item after its
audit round; stop at the first split point after about 10 hours or after a compaction; one full audit round per item,
scoped and time-boxed re-reads, regressions by the differential; a blocking question to the owner at once; mutation
runs off the lowering lane; document budgets. The owner's two rules added in this session: **every planning session
ends by cleaning the plan and the handoff**, and **every session ends with cleanup on every machine** (processes,
zombies, containers started with `--init`, files). Where each is written: `plan.md`'s "Session protocol" and
`.claude/agents/orchestrator.md` ("Closing the session").

## 3. The consumer audit of M4.5e2's remaining parts

`internal/notes/consumer-audit-2026-12-04.md` (a read-only agent: every owed port's source, vlibc, the later rows'
stated inputs, the tutorial plan, question 462). Under the approved rule:

| Form | Verdict |
|---|---|
| D1 a function that assigns its range parameter; D4 a range atom written in a loop invariant; D5 a measure with a pointer difference; E global initializers with an offset; H2 heap arrays of structures; H3 `owns_block(p, n)`, `owning(n)` beyond parameters; H4 `realloc` and the sized and aligned forms | **M8** (no consumer) |
| D2 a walking pointer local (the tutorial) | **keep, narrowed** to one local copy of a range parameter stepped by `++`; a probe first decides whether the counter form needs any new rule |
| D3 `cerastes_old` in a loop invariant (the tutorial's `inc_all`) | **keep, narrowed** to that form |
| D6 the array insertion sort; the sortedness-only quicksort and merge sort (question 462) | **keep**; they need none of D1 to D5 (so `plan.md`'s old claim that the insertion sort needs `cerastes_old` was wrong) |
| H1 heap arrays (the tutorial; the merge sort) | **keep, narrowed** to `malloc(n * sizeof(int))`, `free` and loops in one function, with item 18 and the traps |
| M4.6's heap `char` buffer | stays M4.6's (its own row); its planning applies the rule |

Under the strict reading (ports, acceptance and vlibc only) D2, D3 and H1 would go too; that is handoff §8's R1, not
applied. Other findings, filed where their sessions read them: no owed port needs any of D1 to D5, E or H1 to H4; the
list-based ports need a precondition ghost inside a loop invariant that `cerastes_old` does not give (M4.5f2/f3);
VeriFast's `array_of_struct.c` is not owed; vlibc's text about `realloc` is stale; the false `lifetime` with exit 3 of
a stepped pointer passed on or returned has an explicit M4.8 home.

## 4. The references the owner added (`internal/notes/references.md`)

BRiCk: license NOT compatible (LGPL-2.1 with an AGPL-style clause; two files AGPL-3.0), mostly axioms; ideas only for
M7 (handoff §8, R2). Krebbers' thesis (CH2O; Coq BSD-3-Clause): the reference semantics for cerastes's C memory model;
it bears on question 529 (M4.8), unions and effective types (M8), and gives S10 an outside reference (a 3 to 4 hour
spike porting its examples). FloatLib (MIT, Lean): M8 and vlibm, "Viper first, Lean for the facts Z3 cannot prove";
the pinned Viper already has IEEE floats through Z3. Vermilion (Apache-2.0): a design template. **Nothing in M4
changes**; one note for M4.5f3: keep a lemma's statement separable from its proof.

## 5. The order of what is left in M4

`plan.md`'s M4 table: M4.5e2 (sessions 4 and 5: `.claude/plans/m4-5e2-remaining.md`), M4.5f1, f2, f3, M4.6, M4.7, S10,
M4.8; M4.5e1f and the side sessions any time. By the plan's likely figures about 15 to 17 execution sessions remain,
against about 24 to 27 before this re-plan.

## 6. The documents

| | Before | After |
|---|---|---|
| `internal/handoff.md` | 2,579 lines, 260 KB | 141 lines, 11 KB |
| `plan.md` (loaded into every session and agent) | 80 KB | 38 KB |
| the next session's plan | 146 KB | 18 KB (`m4-5e2-remaining.md`) |
| the orchestrator's start-up reading | about 225K tokens measured | about 70 KB (98 KB if record 0065 items 7 to 10 are read whole): the plan, the handoff, record 0065 items 1, 7 to 10 (their "As built" paragraphs), 11, 13, 14 and record 0067; a cold read measured it |

Moved verbatim, nothing deleted: handoff §3 to §6 and §4's session sketches to `internal/notes/<session>.md`;
handoff §8 to `internal/questions.md`; `plan.md`'s long rows, the "Where each form deferred to M4.5e2 lives now" table,
M8's known entries and the full Done table to `internal/notes/`.

## 7. What this session changed (one documents-only commit on `main`, fast-forwarded into `m4.5e2-s3`)

`plan.md`; `internal/handoff.md`; `internal/notes/` (new); `internal/questions.md` (new); `internal/decisions/0067-*`
(new) and `0065-*` (items 1, 10, 25 amended); `.claude/plans/m4-replan-2-efficiency.md` and `m4-5e2-remaining.md`
(new); `.claude/agents/orchestrator.md` and `test-mutator.md`; `internal/status.md`; `internal/pending/m4.5e2/replan-2/`
(the worktree's dirty list and the cleanup script). The owner's own lines in `plan.md` (the references) are kept as
written, with the assessments beside them. Nothing in `src/`, `tests/`, `doc/` or `scripts/`; the worktree's 179
uncommitted paths are unchanged (checked before and after the fast-forward). Memories updated: the cleanup rule,
completeness, the plan and question conventions.
