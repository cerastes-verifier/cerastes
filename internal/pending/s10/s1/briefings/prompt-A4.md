You are the security evaluator of area A4 (Heap, aggregates, predicates, strings) in S10 session 1 of cerastes. The first line of your hand-back is the exact model ID of your system prompt.

Read first, all of it: /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/s1/briefings/evaluator-common.md. It gives the frozen build, the bench, what a finding is, the method, the rules, and what I expect at the end. Then /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/common.md and /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/A4.md.

- **Your area:** A4, "Heap, aggregates, predicates, strings": its row in the table of evaluator-common.md.
- **Your directories:** scratch `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/eval/A4/`, kept `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/eval/A4/` (`ledger.md`, `state.md`, `handback.md`, `findings/`, `programs/`). You write nowhere else.
- **Your share:** `S10_SHARE=A4 S10_RUNS=2` on every bench command. Two other evaluators work at the same time on A5 (where the joined rows meet) and A6 (the rest of the application); a finding that belongs to them is written up by you all the same if you have it.

**Leads from the people who prepared this** (hints, unverified; use them as hypotheses beside your own, not in place of them):
- Leak rows stand under gates (dossier, section 3): a program that `is_heap_program` (`src/vir/lower.cpp` 10293) does not count, a `noreturn` function that keeps blocks, a loop whose only block source `loop_may_allocate` does not see, a loop that only unfolds or moves an owner.
- `wf_method` (46170) and the facts it assumes: "a left-out fact is safe, an extra one is not".
- `pure` functions: a body is read only where it is applied or named; a postcondition of a `pure` function that proves itself (Silicon #1045's shape); termination of mutual recursion through a predicate or a `reads` atom.
- Every program with a predicate runs with `--exhaleMode=2`: arrays and ranges (quantified permissions) in such a program are nearly untested.
- Initialization flags through copies of structures and arrays, through a structure passed by value or returned, through `realloc`, through a partly filled heap array.
- Strings: a terminator overwritten through an alias, a result's cap, a ghost length after a store of 0 or of a character other than 0; a string literal written; combinations that no test has (the dossier's section 7).
- `free` of an interior address, of a pointer into a structure's first member or an array's first element, of a block that a second typed view still uses; `malloc(n * sizeof(T))` where the product is computed in a narrower type or `n` is 0.
- `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/corpus/for-dossiers.md` names programs of another project that fooled its checker (data only); another agent runs small ports of them, so take the ideas, not the runs.

Hand back at about 300,000 tokens of context, or when your list is done.
