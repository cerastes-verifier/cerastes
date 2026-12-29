# S15's passages for `internal/handoff.md` after its session 5 (2026-12-28)

**"What a user gets":**
- **`const` members of structures** (S15, Part M; the Memory page, "`const` members"): `struct account { const int number; int balance; };` in locals, parameters, globals, and in C in blocks from `malloc`, lists and trees. `cerastes_owns(*a)` lets a function write every member but the `const` ones; a write behind a cast is reported.
- **A pointer with static storage may start at a `const` object** (S15, Part P): `static const int *current = small;`, and a `const` pointer is another name of the object.
- **A tutorial chapter on `const`**, "Constant objects".

**"What a user may have to change":** nothing for S15. New rules only for new forms: a contract without a body over a structure with a `const` member says what happens to it (1547, 1549).

**§1, state:** S15's session 5: record 0078 item 10 `8039875a42`, Commit 7 `76ce1aea34` (Part P), the lint `1dbbd71b66`, Commit 8 `bba5f00e3e` (Part M), Commit 9 `741cdcf216` (the chapter). **Commit 8 needs record 0084's C7 in the same tree** (question 2026: `__typeof__(s.id)` in C).

**§2, owner:** for review when he likes (`internal/questions.md`, "S15 session 5"): **1547** (by the 15-minute rule), **1548**; 1542 to 1544 (Part P). Delete when he likes: the branch `s15-part-p` (landed). Question numbers: S15 used up to 1550; its session 6 has 1551 to 1599.

**§3:**
**S15 `const` objects, session 6** (branch and worktree `s15`; question 1546 (a); record 0078 item 10's "An array of structures with a `const` leaf" and "Limits"). 5 sessions used of the planned 5, likely 6: this is the sixth and closes the row. **Read `internal/notes/s15.md` first,** "What session 5 found" and its "For session 6".
- **Its work:** (i) arrays of structures with a `const` member that are not themselves `const`: a local, a global, a member, `cerastes_owns_range` and `cerastes_reads_range`, a heap view of several: a freeze over a subset of an element's leaves (tried by hand: `internal/pending/s15/s5/hand/d_all.vpr`), the start rows, the ranges' amounts for each leaf at calls, returns and loops (table T-M rows 5, 8, 12), and the rule of questions 1547 and 1549 for a range in a contract without a body; (ii) `cerastes_owns(*c)` over such a structure in a loop invariant (rows 11, 13). It has no plan of its own: a short planning first, or the owner's word that the orchestrator writes the rule text from T-M and the advisor reads it.
- **Order (a proposal, the owner's to change):** M4.5e1f's session 2 first. Both edit the range rows of calls and loops (`range_places`, `call_atoms`); that one is planned, and the amounts for each leaf go on top of its least share. So M4.5e1f's "after S15's close" is read as "after S15's session 5".
- **First steps:** merge `main`; a session directory `build/s15/s6` with the tools of `internal/pending/s15/s5/tools/`; the build, a baseline; hand texts for the ranges before any rule text.
- **Fable** (1401): the advisor's read of the rule for ranges; one audit.
- **At its close:** record 0078 "As built", `plan.md` row 8, `internal/notes/done.md`.
- Command: `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15 && claude --agent orchestrator --model opus --effort xhigh`, first message `S15 session 6`.

**§5:** *What S15's session 5 leaves* (fail closed; record 0078 item 10; `m8.md` and `m4.8.md`, "From S15 session 5"; on the page). *Refused:* the two forms of session 6; `&(struct T){..}`, `must_init` and `ref_to_uninit` over such a structure; an object with a `const` member and an owning one; in C++ such a structure in a block from `malloc`; a contract without a body that does not say what happens to a `const` member (also one that never returns). *A value is forgotten:* across a call that takes `cerastes_owns(*a)` of a local and does not restate the member, and over a loop that holds such a call. *Exit 3 on a wrong program, not on a right one:* a `static const` object of a type whose every member is `const`, lent to `cerastes_owns(*p)`.
*What the lint does not see:* `s9.md`, "Added by S15 session 5"; one row of `m4.8.md` (SF-B).
