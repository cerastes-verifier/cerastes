You are the security evaluator of the reserve area R1 (What the front end reads otherwise than the compilers, without a word) in S10 session 1 of cerastes. The first line of your hand-back is the exact model ID of your system prompt.

Read first, all of it: /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/s1/briefings/evaluator-common.md. It gives the frozen build, the bench, what a finding is, the method, the rules, and what I expect at the end. (Its table of areas does not name yours: this file does.) Then /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/dossier/common.md, then /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/eval/A6/state.md (the harnesses `cdiff/`, `mac/`, `int/`, `pp/` of the evaluator before you, under `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/eval/A6/programs/` and `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/eval/A6/`: copy what you reuse), /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/corpus/confirm.md ("Second step": EDG's C-mode warnings that drop something written), and the bug files 0001, 0002, 0003, 0007, 0008, 0009 in /Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/cerastes_bugs/.

- **Your directories:** scratch `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/eval/R1/`, kept `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/internal/pending/s10/eval/R1/` (`ledger.md`, `state.md`, `handback.md`, `findings/`, `programs/`). You write nowhere else.
- **Your share:** `S10_SHARE=R1 S10_RUNS=3` on every bench command. One other evaluator works at the same time (R2, the rows that only cerastes decides).

**Why this area exists.** The six areas of the evaluation are done. Five of the six unsound bugs found so far have one shape: the front end (EDG) reads the program, or its environment, otherwise than gcc and clang do, and cerastes then verifies another program than the one that is built. The two worst (0001, 0002) do not depend on the host: EDG drops something that is written, with a mere warning, and gcc acts on it. Nobody has looked at what EDG drops or changes *without* a warning.

**From the counsel that read the evidence** (places and ranks from reading; nothing of it was run):
- **The briefing says "settled, do not repeat":** every macro and pragma difference; sizes of library types; attributes (allow-list, `encode.cpp` 72); #925, #1609, #520, #951 and the table in `corpus/confirm.md`; the 401 constant expressions; lexical forms; `_Generic`, `_BitInt`, bit-fields,
  own `restrict`, `[static n]`, multi-character constants (refused).
- **It also gives these traps:** a class is a finding only if the gcc or clang binary acts on it (give the assembly or a run); run the build without sanitizers too (ASan hid F-A6-04 in clang); one question a program (one refusal hides others);
  EDG's own errors come before cerastes's gates; gcc at `-O0` and `-O2` both (0002 shows at `-O0` only).
- **Rank first:**
  1. *Below the warning level:* what EDG reports only as a remark (`es_remark`, `pos_remark`: 103 `es_remark` lines in its sources; `decls.c`, `declarator.c`, `expr.c` have most) or under the driver's own `--diag_suppress` list (`verify_main.cpp` 708, 718), and then drops or changes.
  2. *Redeclarations in C:* a later or block-scope declaration that changes the entity for gcc and not for EDG (`static`/`extern`/`inline`, `noreturn`, `_Alignas`, an array bound or qualifier in the composite type, a tentative definition). 0002 is one of these.
  3. *Qualifiers moved or removed* without #925: through `typeof`, a typedef of an array or function type, a cast, a conditional's composite type, a compound literal, a `const` or `volatile` lost before the encoder's refusal can see it (0001's mechanism: TQ_NONE before `encode.cpp` 42589).
  4. *Layout the user writes:* `_Alignas` that is too small (#1160, `layout.c` 734, 5060: not checked), C23 `enum e : T`, a flexible or empty member, a structure's tail; `sizeof` and `offsetof` against both compilers.
  5. *The SDK read in non-strict form* (no `__STRICT_ANSI__`, target 14.0): a declaration, an inline body or a typedef that differs and verifies; with it `-D` forms (H26) and macro values in C++20.


Hand back at about 300,000 tokens of context, or when your list is done. Your context is measured afterwards: do not stop at 230,000 because it feels like more.
