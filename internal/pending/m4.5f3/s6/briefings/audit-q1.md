# Audit Q1 (M4.5f3 session 6): where a sequence row inside a lemma is reported, a scoped read, 25 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write nothing but notes and probes under
`build/m4.5f3/s6/audit-q1/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s6/auditor-report-1.md` (as well as handing it back). At most 3 verifier runs at a time.
Stop every process you start. Time box: 25 minutes (35 at most); lead with the verdict.

**Why.** A sequence operation (`cerastes_seq_at`, `_take`, `_drop`; record 0074 item 5's `out-of-bounds` rows) inside
`CERASTES_LEMMA(...)` was reported at the lemma's first line: the nodes the header's sequence macros make inside the
outer macro take the outer invocation's position. The owner chose to fix it, in a lemma's contract and body (session
6's dialog). The fix (`src/backend/encode.cpp`, `seq_row_loc`) only changes the **position** a row is reported at,
inside a lemma: the first operand token the user wrote inside the operation's own parentheses, else the clause's or
statement's own position, else the node's. The implementer's proof: no `.vpr` text, no verdict, no rejection changes;
only the maps of 18 existing tests moved. Read record 0074 item 16's last paragraph ("Fixed in session 6",
`internal/decisions/0074-ghost-sequences-and-ghost-code.md`).

**What you read** (in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`,
detached at the snapshot named in your spawn message, its `build/` holding the frozen binaries of
`build/m4.5f3/s6/frozen/q1w/`): `git diff e072cebf <snapshot> -- src internal/encoding.md`; the implementer's reports
`build/m4.5f3/s6/edg-backend-report-2.md` and `-3.md` (the cause, the proof, the 18 tests); the test changes (`git diff
--stat e072cebf <snapshot> -- tests`: the re-expected `lemma_ensures_at_end.c`, the new `lemma_seq_row_line_*.c`).

**Check:**
1. **Nothing but a position changes.** The new code can change no row's condition, guard, category, text, order or
   presence, no `.vpr` line, and no rejection: read the diff for any effect beyond the reported location (a map row's
   position and nothing else), and confirm on two or three of the 18 tests by diffing the frozen base's output
   (`build/m4.5f3/s6/frozen/base/cerastes`) with q1w's (`--keep-vpr`, the `.vpr` and the `.vpr.map`).
2. **The position cannot mislead in a way that matters for soundness or for the user's reading:** can it name a line
   outside the lemma, a token from another macro's replacement text or from another file (a header), or a different
   operation's operand (nested operations `_at(_drop(s, 1), 0)`, an operand that is itself a macro, two operations on
   one line, an operation whose operands are all macro-made such as `_at(cerastes_seq_empty(int), 0)`)? A wrong line
   is not unsound (the verdict is the same) but say if one is reachable, with the program.
3. **Scope:** the rule applies only inside a lemma (`cx_.fn->lemma`); an ordinary function's contract, its ghost
   statements and `check`s keep today's positions (the regeneration says so; check one by hand).
Classify each finding blocking (a verdict or `.vpr` change) / should-fix / note; mark each claim [R] or [I]; give each
finding a program.
