You are the security evaluator of area A6 (The rest of the application) in S10 session 1 of cerastes. The first line of your hand-back is the exact model ID of your system prompt.

Read first, all of it: /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/s1/briefings/evaluator-common.md. It gives the frozen build, the bench, what a finding is, the method, the rules, and what I expect at the end. Then /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/common.md and /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/A6.md.

- **Your area:** A6, "The rest of the application": its row in the table of evaluator-common.md.
- **Your directories:** scratch `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/eval/A6/`, kept `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/eval/A6/` (`ledger.md`, `state.md`, `handback.md`, `findings/`, `programs/`). You write nowhere else.
- **Your share:** `S10_SHARE=A6 S10_RUNS=2` on every bench command. Two other evaluators work at the same time on A4 (heap, aggregates, predicates, strings) and A5 (where the joined rows meet); a finding that belongs to them is written up by you all the same if you have it.

**Leads from the people who prepared this** (hints, unverified; use them as hypotheses beside your own, not in place of them):
- The verdict path (`common.md`, "the verdict path" and the "Surprises"): can a crafted program, a file name, an option or a message make the driver print `verified` for something that was not proved (a program text that ends up in Viper, in the position map or in a message that the driver parses; a name with special characters; a function that is not encoded and not mentioned)?
- **"At least one function was encoded" is not "every function was":** a body that the tool skips without a word (a form of definition, an attribute, a `static` function that nothing calls, a function in a header, a `noreturn` one).
- Vacuity: a *reachable* path that the encoding believes unreachable: a `noreturn` library function that can return, `assert` under `NDEBUG`, an `ensures` of a trusted method that is too strong, `ensures false`.
- Integer semantics: compound assignment to a memory place with a narrower or unsigned type (`<<=`, `>>=`, `/=`, `%=`, `|=` on `*p`, `a[i]`, `p->f` are nearly untested), promotions, `long long` and `__int128`, bit masks proved by constants, enumerations with an underlying type, `_Bool` and `bool` conversions, character constants and the sign of `char`.
- Sequencing: C23 against C++20 (`i = i++`, `a[i] = i++`, `f(i++, i)`, shifts, assignment operands), effects inside a guarded operand, a call that writes a global beside a read of it.
- `switch` (fall-through, a declaration that is jumped over, a `case` inside a nested block, no `default`), forward `goto` over an initialization or out of a loop.
- `old` in a postcondition over a parameter that the body changes; a contract that nothing reads.
- The trusted methods without a body and the four axioms (`src/viper/prelude.cpp` 217 to 223): a contradiction among the facts that `alloc_*`, `zero_arr_*`, `copy_arr_*` and `program_start` give in one program makes everything verify: try `check(0 == 1)` after unusual combinations (zero-size, huge or equal-length arrays, the same type twice, globals beside literals).

Hand back at about 300,000 tokens of context, or when your list is done.
