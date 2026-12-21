# auditor-q (M4.6 session 9): question 668's fix (a parameter's place lent beside a held group), one full round, 100 minutes

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9`).
You cannot write files: write your report to a scratch file you can create and hand back its path, the verdict (PASS /
PASS WITH SHOULD-FIX / BLOCKING) and the blocking list. **Machine share: 3 verifier runs** (direct Silicon under
`timeout` in the foreground, or the regeneration hook; no `run_tests.py`). Time box: 100 minutes.

**What to read.** The change: `$S/il-analyst-668b/q0.diff` (`src/vir/lower.cpp`, `src/viper/selftest_cases74.inc`, the
registration), checked out (uncommitted, read only) in `$S/wt-668` (a worktree at question 663's snapshot `47d7fc3a`;
663's checker rule is a separate item under its own audit: not yours). Its binaries: `$S/frozen/q0/`; the tip's:
`$S/frozen/base/`. The rule: record 0075 item 9, the paragraph "Amended in session 9 (question 668 ...)", and decision
0038 item 9's line "Amended by record 0075 item 9 (M4.6 session 9, question 668)", in the session worktree
(`$S/audit-q-record.diff` has the record and page diff against the tip). Background: the design
`$S/668/design-668.md` (§2.3 soundness, §2.2 the sites), the addendum `$S/668/addendum-670.md` (the pointer-local form,
the owner's answer to question 670), the implementer's reports `$S/il-analyst-668b-report-1.md` and `-2.md`, question
657's fix and its audits (`internal/pending/m4.6/s7/l1/design-l1.md`, `auditor-l1-report-1.md`), the tests
`$W/tests/memory/heldgroup_lend_*.c` and `negative/heldgroup_lend_*.c` and their report
`$S/test-mutator-668-report-1.md`.

**The question is soundness: can the smaller lent amount, or the new positive identification, let a wrong program
verify?** Each answer [R] (file:line or a probe's output) or [I].
1. The soundness argument: the own amount is `perm(...)` less one conditional term per held group (and the cell terms
   for a `reads` cell of a group's field). Is it at most what the caller holds outside the groups in every model; can
   a term ever make the lend LARGER (a negative term, a group's share counted that the caller does not hold, two groups
   on one block, the cell's range test wrong); is a non-positive amount always refused (`none < amount`), never
   clamped? Does the callee get back exactly what it was lent?
2. **Real aliases:** `p` really points into the literal or the `const` array (a caller passing the literal, or `K`,
   where the parameter is `reads`; a write through it); the callee keeps or writes the cell; the callee also holds the
   group; two groups on one block; a `reads` cell of the group's field whose cell range test is off by one.
3. **The positive identification** (`formal_param_of_place`): an assigned parameter, a pointer local assigned after its
   initializer, a local whose address is taken, a two-level local, a local initialized from a literal or a `const`
   array, a local initialized from a loaded pointer: each keeps today's text (and its internal check or verdict). Any
   path by which a place that is NOT the parameter's own gets the own amount?
4. **Byte identity:** the regeneration (`$S/il-analyst-668b-report-2.md`): 12376 identical, the 4 differences are 663's.
   Confirm from the code that no other site's text changes (loop snapshots shared with 657's: their text unchanged).
5. Anything in the record's new text or `memory.adoc`'s new paragraph that is not true of the code.
Report: verdict, blocking items (each with its program), should-fix items, what you did not check.
