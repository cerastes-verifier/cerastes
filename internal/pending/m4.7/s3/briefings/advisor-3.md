# Advisor call 3 (M4.7 session 3): before the close

Session: M4.7 session 3, hour 4.2 (start 15:07Z), no compaction. W, S, plan, record, state log as in call 2 ($S/briefings/advisor-2.md). Your report: $S/advisor-report-3.md as well as handing it back.
**Where things stand.** Landed: `8d1a8f55` (Commit 3, the pin), `b939e061` (Commit 3b, 736), `3bf88bf8` (Commit 4, Part B; your report 2's findings 1 to 8 taken: `$S/lint-owner-b-report-1.md`, `$S/test-mutator-c-report-1.md`, `git show 3bf88bf8 --stat`). The full check of `3bf88bf8` runs on the box since 19:04Z (24 jobs, `CERASTES_LONG=1`), about 3.5 hours; the close waits for it.
Part C's preparation (739) is done: `$S/il-analyst-c-report-1.md` (S62 (b)), `$S/test-mutator-d-report-1.md`; nothing of it is in the tree.

## Q1 (number 742). S62 (b)'s time bound
The plan's row (§2, S62 (b)): "within 10 s → items 9 and 10; the index does not split → the page says to test the index, pinned". Found: 25 positives verify, 41 twins fail at their row, the index splits everywhere. Over 10 s on a loaded machine (load 18 to 27): a **local** `const` table of 16 functions takes 37 s, one of 8 takes 13 s, some cells 10 to 17 s; the same programs as plain `const int` tables cost the same (37.5 s), so it is record 0075's cost, not
this row's. An outcome between the table's rows; fail closed (time, no verdict). **Recommended:** inside the table: items 9 and 10 are built; the page says in Part R that a local `const` table of more than about ten entries is slow and a global or `static` one is not; no test of a local table over 8 (the 120 s rule holds). Alternative: stop and ask the owner.

## Q2 (number 743). Defaults for Part C's briefing (session 4 may still change them; the audit reads them)
(a) `fnptr_fence_global.c` and `fnptr_fence_pointer_to_pointer.c`, fences of this row, become `error` tests (`permission @ L13`, `lifetime @ L11`), not `verified`. (b) A `const` function-pointer local whose address is taken stays refused, by a refusal of its own (S15). (c) Rule (C) reads `int (*)()` as one type with any prototype (C17's compatibility): refused. (d) A predicate's value clause over such a member is `p->cb != NULL` only.
**Recommended:** all four as written.

## Q3. The close-out documents
The status entry `$S/drafts/status-entry.md`, the handoff `$S/drafts/handoff-head.md` + `handoff-rules.md` (session 2's §4, unchanged) + `handoff-tail.md`, `internal/notes/m4.7.md` "Session 3", `process.md`, `plan.md`'s row (the working tree's diff). Capital words (`FULLCHECK`, `MACHINES`, ...) are filled at the close. Is anything missing, wrong, or stated more strongly than its evidence? Is 738 stated fairly to the owner, and 740?
