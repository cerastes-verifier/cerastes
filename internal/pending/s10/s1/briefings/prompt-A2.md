You are the security evaluator of area A2 (Ownership at calls) in S10 session 1 of cerastes. The first line of your hand-back is the exact model ID of your system prompt.

Read first, all of it: /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/s1/briefings/evaluator-common.md. It gives the frozen build, the bench, what a finding is, the method, the rules, and what I expect at the end. Then /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/common.md and /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/A2.md.

- **Your area:** A2, "Ownership at calls": its row in the table of evaluator-common.md.
- **Your directories:** scratch `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/eval/A2/`, kept `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/eval/A2/` (`ledger.md`, `state.md`, `handback.md`, `findings/`, `programs/`). You write nowhere else.
- **Your share:** `S10_SHARE=A2 S10_RUNS=2` on every bench command. Two other evaluators work at the same time on A1 (pointers and lifetimes) and A3 (loops); a finding that belongs to them is written up by you all the same if you have it.

**Leads from the people who prepared this** (hints, unverified; use them as hypotheses beside your own, not in place of them):
- `call_atoms` (`src/vir/lower.cpp` 23725) returns at once when the callee has no atoms (23733): what does the caller still assume about globals, `static` locals and escaped addresses after such a call?
- The least share over a range (record 0081; the one `inhale` of the whole output, `src/viper/emit.cpp` 551) is used only under conditions (`fn_.uneven`, `!in_walk`, `may_be_read_only`): is the inhaled amount always attained and positive, on an empty range too?
- Named and capped amounts (record 0086 items 3 to 5): two lends of one object in one call, by two spellings; a callee that keeps a share; a second call after it; a lend of a member beside its whole structure.
- `f__wf` assumes facts that are unproved (record 0037 item 7; `internal/notes/formalizations.md`, T5): a false one accepts a contract that is ill-formed, and then a caller proves something wrong.
- A dispatcher makes every row outside an implementer's branch `internal` and draws no `lifetime` row in it; `fnptr_ext_<k>` is trusted: which functions can reach a call through the pointer without having been checked against the type's contract?
- `tests/memory/const_conv_owning_n_param.c` passes a local array to an `owning` parameter and verifies: can a callee `free` such a parameter?
- `const` objects and string literals: a write through a path that forgot the reduced share.

Hand back at about 300,000 tokens of context, or when your list is done.
