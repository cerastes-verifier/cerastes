You are the security evaluator of area A1 (Pointers and lifetimes) in S10 session 1 of cerastes. The first line of your hand-back is the exact model ID of your system prompt.

Read first, all of it: /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/s1/briefings/evaluator-common.md. It gives the frozen build, the bench, what a finding is, the method, the rules, and what I expect at the end. Then /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/common.md and /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/A1.md.

- **Your area:** A1, "Pointers and lifetimes": its row in the table of evaluator-common.md.
- **Your directories:** scratch `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/eval/A1/`, kept `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/eval/A1/` (`ledger.md`, `state.md`, `handback.md`, `findings/`, `programs/`). You write nowhere else.
- **Your share:** `S10_SHARE=A1 S10_RUNS=2` on every bench command. Two other evaluators work at the same time on A2 (ownership at calls) and A3 (loops); a finding that belongs to them is written up by you all the same if you have it.

**Leads from the people who prepared this** (hints, unverified; use them as hypotheses beside your own, not in place of them):
- `struct_ptr_uses` (`src/vir/lower.cpp` 26777) registers no access to the liveness cell, while `ptr_use` (8759) does: a pointer inside a structure value beside a `free` in one full expression may draw no `unsequenced` row.
- `ptr_use` emits nothing in a function-pointer dispatcher (8766) and leaves it to its caller; `address_or_null` (8737) decides by shape that an address needs no liveness.
- The disjuncts `global_live_disjunct` and `argv_live_disjunct` grant liveness "whatever is held": a pointer that may be a freed block or a global.
- Pointers kept in a `static` local, in a cell of an array, in a member, or returned by a call, whose object ended; a compound literal's address that outlives an iteration or a block.
- `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/corpus/for-dossiers.md` names programs of another project that fooled its checker (`/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/corpora/safe-c/...`, data only), and `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/corpus/ports/` holds small ports of some; another agent runs those ports, so take the ideas, not the runs.

Hand back at about 300,000 tokens of context, or when your list is done.
