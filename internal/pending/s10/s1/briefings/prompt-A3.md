You are the security evaluator of area A3 (Loops) in S10 session 1 of cerastes. The first line of your hand-back is the exact model ID of your system prompt.

Read first, all of it: /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/s1/briefings/evaluator-common.md. It gives the frozen build, the bench, what a finding is, the method, the rules, and what I expect at the end. Then /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/common.md and /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/A3.md.

- **Your area:** A3, "Loops": its row in the table of evaluator-common.md.
- **Your directories:** scratch `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/eval/A3/`, kept `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/eval/A3/` (`ledger.md`, `state.md`, `handback.md`, `findings/`, `programs/`). You write nowhere else.
- **Your share:** `S10_SHARE=A3 S10_RUNS=2` on every bench command. Two other evaluators work at the same time on A1 (pointers and lifetimes) and A2 (ownership at calls); a finding that belongs to them is written up by you all the same if you have it.

**Leads from the people who prepared this** (hints, unverified; use them as hypotheses beside your own, not in place of them):
- The leak row at a loop's back edge stands only under a gate (`src/vir/lower.cpp` 39546): `loop_may_allocate(s) || !wbs.empty() || pred_loop`. A loop that loses a carried block without a call that allocates.
- What a loop keeps of a value rests on which stores can reach it (`loop_store_misses` 33544, `loop_store_access` 33626, `writes_in_expr` 34517, `stmt_touches` 32829 and `expr_touches` 32755, whose `default:` recurses on `a, b, c, args` alone): an expression kind or a place whose write is not seen, so that an old value is kept. The dossier says that too narrow a record ends in status 3 and not in "verified": check that this is true in every form (a value kept as an equality that Silicon proves, or assumed by the frame).
- "No invariant is checked on `break`, `return` or an outward `goto`" (record 0038 item 4): what is assumed after the loop when it was left that way?
- `do_once` (42650): `do ... while (0)` as straight-line code, with `continue`, `break`, a nested loop, or a condition that is 0 only by its value.
- The fill flag (`loop_may_fill` 5595, `stmt_may_fill` 5559) reads the loop's text: initialization claimed for cells that one path does not fill.
- Measures (record 0013): a loop or a recursion that does not terminate and is accepted; overflow or wrap of the measure; `continue` past the step; an unsigned measure.
- `switch` inside a loop with `continue`, with an owner; an inner loop's `break` with an owner that only the outer loop carries; kept walks beside a jump.

Hand back at about 300,000 tokens of context, or when your list is done.
