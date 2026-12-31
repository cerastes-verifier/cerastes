You are the security evaluator of area A5 (Where the joined rows meet) in S10 session 1 of cerastes. The first line of your hand-back is the exact model ID of your system prompt.

Read first, all of it: /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/s1/briefings/evaluator-common.md. It gives the frozen build, the bench, what a finding is, the method, the rules, and what I expect at the end. Then /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/common.md and /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/A5.md.

- **Your area:** A5, "Where the joined rows meet": its row in the table of evaluator-common.md.
- **Your directories:** scratch `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/eval/A5/`, kept `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/eval/A5/` (`ledger.md`, `state.md`, `handback.md`, `findings/`, `programs/`). You write nowhere else.
- **Your share:** `S10_SHARE=A5 S10_RUNS=2` on every bench command. Two other evaluators work at the same time on A4 (heap, aggregates, predicates, strings) and A6 (the rest of the application); a finding that belongs to them is written up by you all the same if you have it.

**Leads from the people who prepared this** (hints, unverified; use them as hypotheses beside your own, not in place of them):
- **Read the ledgers and hand-backs of wave 1 first** (`/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/eval/A1/`, `A2/`, `A3/`: `ledger.md`, `handback.md`): do not repeat what they settled; go where two of their areas meet and where they list "not reached".
- The dossier's section 7 is your area: a table of pairs of rules with no test, each with the place where they meet. Rank the pairs by which could make a wrong program verify, not by which is untested.
- A predicate loop "carries only its holders" (`src/vir/lower.cpp` 37764) and `written_checks` is skipped for it (38750, 39566): what does such a loop assume of a written atom, a global, a literal, a lend?
- `do ... while (0)` takes a separate, shorter path (`do_once` 42650).
- `--strict-init` and `--strict-owner` may only add refusals: a program that verifies with them and not without, or a wrong one that verifies with them.
- The C++20 reading of C programs was only sampled by the audits.
- A freeze of N - 1 cells of a `const` array is seen by the lowering's own check and the lint, not by Silicon (question 2211): is there a source program that reaches it?
- The shapes of six open Silicon reports (dossier, last paragraph): does any form that cerastes emits reach one of them? The kept Viper is the evidence.

Hand back at about 300,000 tokens of context, or when your list is done.
