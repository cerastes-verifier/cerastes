# Audit A (M4.5f3 session 1): Part A, sequences without predicates, one full round, 90 minutes

You are the soundness-auditor (read-only). A wrong program reported as verified is the worst outcome this project
has. Never call the `advisor` tool. Do not edit any file; write nothing but your probes, under `/tmp/claude-1000/`
scratch (name the directory in your report; the orchestrator copies it into `build/m4.5f3/s1/audit-a/`). Machine share:
at most 4 concurrent verifier runs (a `cerastes verify` or a Silicon `java` each count), batches through `xargs -P`
only, none while a `run_tests.py` or `viper_mutate.py` run is active (`ps -eo args | awk '$1 ~ /python/ &&
/run_tests.py|viper_mutate.py/'`). No-Silicon probes go through the regeneration hook
(`--cerastes_verify_selftest=silicon_timeout`). Stop every process you start before you hand back.

**What you read.** The snapshot `A` = `8166480c4a26ef9e59b99d4ef5c13185a31c398b` (refs/tmp/f3-a) against `A1` = `edaad65c` (refs/tmp/f3-a1, audited in
Audit A1) and the base `fff1fa2f`. The audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`
is detached at `A` (`git status` there complains about the symlinked submodule paths: ignore it); its `build/` holds the frozen binaries of `A` (`. build/env.sh` there). **Caution:** a frozen
`cerastes` has its include directory compiled in: the audit copies read `the session worktree's `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/include/cerastes.h` (the same text as `A`'s at the freeze; nobody edits it during your audit)`. The rule text: record 0074
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`), items 1 to 7, 11 and 21, and its facts (P91, the
`typeof` experiment, S60). The authors' reports: the edg-backend's `build/m4.5f3/s1/edg-backend-report-5.md` (A2, the
reader), the il-analyst's `il-analyst-report-3.md` and later (A3, the lowering), the test-mutator's
`test-mutator-report-*.md` (Part A's tests and their run), the proofs in `build/m4.5f3/s1/a/` (the edg-backend's `edg-backend-report-7.md`: regeneration 9,974 identical and 130
new, the self-test, the rejection corpus and its raw texts; the test-mutator's Part A run, `test-mutator-report-10.md`,
is in progress while you start: it holds the run's verdicts per file when it lands). Part A's run holds `run_tests.py`
for its first minutes: read first, probe after (gate on it). The earlier cold reads
the plan cites: `internal/pending/m4.5f3/planning/cold-read.md` and `cold-read-2.md` (their items on Part A).

**Attacks (report each: held / broken, with evidence):**
1. **Nothing is assumed about a sequence beyond item 4.** At every producer of a sequence value (`_of`, `_empty`,
   `_concat`, `_take`, `_drop`, `?:`, a `pure` function's result, a parameter, a `pf_` application in a contract, in
   a `pure` body, in a loop invariant, in a `check`, in `f__wf` and `pf__wf`): what is assumed, and is it exactly the
   element range of the static type, proved where it is assumed (Silicon's check of the implied `ensures`; the
   definition check)? Vacuity probes: a program whose assumptions are contradictory must not verify a false `check`.
   Fact (i) for a sequence-valued application (S60 (a)'s argument, `wf_application_facts`), and the fact (ii) skip
   list (`has_forall` does not see a Viper-only `sq_in`: is a callee whose `ensures` is `sq_in(result, …)` given fact
   (ii) under a guard that holds?).
2. **Every place that assumes or asserts a type's range** (grep `range_check(app`, "by type", the `cerastes:result`
   tag, `element_range`, `is_unsigned`, the unsigned operators) against items 2 and 6: can a `SeqLen` with
   `len_exact` set reach one? Is the flag set only by the reader at a direct comparison operand or a whole measure
   component, and is `check.cpp`'s test structural (the immediate parent)? A length in arithmetic, a `return`, an
   argument, a conversion: does each get the `conversion` row "the length fits `size_t`" at the node, before its
   value is used?
3. **Every partial operation has its row** (item 5): `_at`'s `0 <= i && i < len`, `_take`'s and `_drop`'s `0 <= n &&
   n <= len`, at the C position, before the operation, in every position a sequence may stand (contract, `pure` body,
   invariant, `check`, `__wf`); the prelude functions total (an out-of-range `sq_at` is 0, slices clamp), so a missing
   row would silently verify: find one. `_of`'s element conversion rows.
4. **The reader's positive identification** (items 1 to 3): the type only with the header's own tag (a user's `struct
   cerastes_seq_tag_`, a lookalike pointer to a function, a typedef chain, a cast from another function pointer, C++
   overloads); each operation by its routine and constant (a user's call of `cerastes_seq_op_(7, …)`, a forged first
   operand, a call through a pointer); every operand typed by the reader (mixed element types, a sequence as an index,
   a pointer as an element, a `bool` or enumeration element); a sequence anywhere item 3 does not list (code, memory,
   a member, a global, an ordinary function's parameter or result, a local, behind a pointer or a cast, a `sizeof`, a
   `_Generic`, a template argument in C++).
5. **The `typeof` excusal** (item 2, "The `typeof` copies"; the analogue of 0069 item 11, whose audit took five
   rounds: read its account in `internal/decisions/0069-predicates.md` item 11 for the routes that were found then):
   can a specification call reach code, a type in code, or any position outside an annotation or a `pure` body,
   through the excusal (a declaration's `typeof` named in an annotation, a typedef, `decltype`, a user macro pasting
   an operand twice, two calls at one position, `-D` macros, a hand-written cast that mimics a shape, the re-scan's
   transitive step)? An over-excusal that only hides a call inside an annotation is a note; one that lets a call
   stand in code is blocking.
6. **A sequence cannot reach code, memory or an integer place:** no Viper method body, field, heap location or
   integer-typed VIR node holds a sequence value; `inv_dummy`, the guard defaults and `ltype` give the right type.

Lead with the verdict (blocking / should-fix / notes), mark each claim [R] (read or run, with file:line or the command)
or [I] (inferred), and say which claims you reproduced and which you could not.
