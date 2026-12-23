# Advisor call 1 (M4.7 session 5): record 0076 items 10 and 11 as amended, before Part R's code

Session: M4.7 session 5, started 2026-12-23T13:27Z, no compaction. `W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, `S=$W/build/m4.7/s5`. Plan `$W/.claude/plans/m4-7-function-pointers.md` (§1, §2 items 10 and 11, §5 "Part R", §9); record `$W/internal/decisions/0076-function-pointers.md` (items 8 to 11; this session's changes: `git -C $W diff 58d8bcb6 -- internal/decisions/0076-function-pointers.md`); state log `$S/orchestrator-state.md`. Your report: `$S/advisor-report-1.md` as well as handing it back. The kind of call: a record before its code (invariant 6).

**Where things stand.** Merge M of S16 is open in `$W` (conflicts resolved, being built and checked; its audit is briefed: `$S/briefings/auditor-m.md`). Part R's rule in short: `$S/briefings/part-r.md`; the reader's probes and plan: `$S/edg-backend-report-0.md`; no code of Part R exists.

## Q1. The amended item 10: is it right and complete?
Settled by me from the two models (each fail closed where a model refuses): matrices and array compound literals open (the plan's table names only "an array in each storage"; answer 700 is "every position"); quantifiers over a table in a loop invariant and in a `check` too (the record had only a contract; question 259's reason, rows that read integers and booleans, does not hold for an `Int` element); a predicate over a structure with an array member stays refused; no designator in a quantifier's function.
**Recommended:** as written.
## Q2. The folded element of a `const` table (C)
The front end folds `table[1]` to the routine's address with the subscript as the source tree. The reader takes it as the element, checks that constant and initializer agree, and counts no conversion site; a null constant with such a tree is read the same way. Is "agree, else an internal error" enough against a wrong reading (two tables of one shape, a table shadowed in an inner scope, a fold through `*(t + 1)` or a comma)? **Recommended:** as written; any other tree is refused.
## Q3. The grants walk over tables (item 8, last sub-bullets)
A range atom over a `K **` or over structures with a callback, a table in a granted object: each counts its K; a `const` table with an external name is stated on the page only, as the calls by name are. **Recommended:** as written. Is there a third way a foreign function reaches a table that no atom shows (a `static` local table handed out is refused by (C))?
## Q4. Question 749 (`K *const *`), the owner's (a)
Record item 10's last point, built as a commit of its own after Commit 6. Is the list of positions (a parameter, a local whose address is not taken; no member, global, result, element, further pointer) the right fence? **Recommended:** yes.
Look past the questions: what does Part R open that no question above names? Which test must exist before Commit 6 that `part-r.md` does not ask for?
