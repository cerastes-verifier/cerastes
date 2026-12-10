# Audit AL (M4.5f3 session 1): the lint's sequence rules (record 0074 item 19), one round, 60 minutes

You are the soundness-auditor (read-only). Never call the `advisor` tool. Do not edit any file; write your probes (the
hand-written Viper) only under `/tmp/claude-1000/` scratch, named in your report (the orchestrator copies it into
`build/m4.5f3/s1/audit-al/`). The lint starts one `java` per run (its token check): at most 4 concurrent lint or
Silicon runs, none while a `run_tests.py` or `viper_mutate.py` run is active. Stop every process you start.

**What you read.** The snapshot `AL` = `e6a704bcd532721f3b8299a48a5fe2aeb9588e3d` (refs/tmp/f3-al: the branch's
`8993299d` plus the lint-owner's four files), in the audit worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit-al` (detached at `AL`; `. build/env.sh`
there; the token check's jar is the session worktree's `build/tools/viper-tokens.jar`, symlinked); the lint's diff
`git diff 8993299d AL -- scripts/lint_viper.py scripts/viper_tokens/ scripts/test_lint_viper.py scripts/test_lint_mutate.py
scripts/test_viper_tokens.py scripts/lint_mutate.py`; the lint-owner's reports `build/m4.5f3/s1/lint-owner-report-*.md`
in the session worktree; record 0074 item 19 (the token list gains `Seq`, `|`, `++`, `..`; the bracket gate gains
exactly the type `Seq[Int]` in a declaration and the prelude block, compared with its fixed text, after which the
block is exempt from every other rule; `sq_*` a prelude family; `pf_`, `pg_`, `hva_` rules take `Seq[Int]`) and items
4 and 11 (the emitted shapes of the implied facts; the prelude's text); record 0067 items 1 and 17 (the G rules, the
token check, "a G rule is never weakened"). **A3's emitted text does not exist yet** (the lowering is being built): the lint's rules are written to the record and to
the five emitted shapes the il-analyst fixed (the lint-owner's report 2 lists them); the hand-written fixtures in
the session worktree's `tests/viper-smoke/memory/s60_*.vpr` (51 files, verified by Silicon, not lint-clean: they
are not the encoder's exact text) show the shapes. **The oracle is the base lint** (`git show fff1fa2f:scripts/lint_viper.py`)
plus the record: a file the base lint refused for a reason other than a sequence must still be refused.

**The attack:** write Viper that the new lint ACCEPTS and that holds a bracket, an operator or a `Seq` use the encoder
never writes, or that Silicon reads differently from what the lint's rules assume: an index or slice written
directly (`s[i]`, `s[i..j]`, `s[..n]`) outside the block; `|s|`, `++`, `in` on a sequence outside the block; `Seq[Bool]`,
`Seq[Ref]`, `Seq[Seq[Int]]`, `Seq [Int]`; a second prelude block, a block with one function changed by one token (a
bound, `<=` for `<`, a trigger), a block split by another declaration, an `sq_` function declared elsewhere or
shadowed; `Seq[Int]` as a field, a predicate formal, a binder, a method's result, a ghost local's type before Part G;
an assumed fact (`requires sq_in(…)` in a `__wf` method, an `inhale`) whose bounds differ from the element type's, or
over an expression the rules do not tie to an application; a `pf_` function whose `ensures sq_in(result, …)` claims a
narrower range than its type (assumed at every application); comments, strings, or layout that the token check
(record 0067 item 17) and the rules read differently. For each probe: what the base lint says, what the new lint says,
what Silicon says, and whether a wrong C verdict could follow.

Lead with the verdict (blocking / should-fix / notes), each item with its probe file and [R] or [I].
