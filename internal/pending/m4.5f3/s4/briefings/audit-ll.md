# Audit LL (M4.5f3 session 4): the lint's Part L rules, 45 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write nothing but notes and probes under
`build/m4.5f3/s4/audit-ll/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s4/auditor-report-4.md` (as well as handing it back). At most 1 verifier run (the lint's
own `java`). Stop every process you start. Time box: 45 minutes; lead with the verdict.

**What the lint is** (record 0067; record 0074 item 19, read both): a second net over every `.vpr` the encoder writes:
`scripts/lint_viper.py` admits exactly the shapes the encoder writes (positive identification), so hand-written Viper
that assumes something (an `inhale`, a bracket, an unchecked row) is refused. **What changed** (Part L, lemmas): a
lemma's method (identified by its marker comment `// C/C++ lemma `<name>``), its `Seq[Int]` formals and `requires
sq_in(...)` lines, its body's assignments and calls, its `decreases sq_len(<formal>)`, a lemma call and the rows before
it; and two widenings of older rules the lemma tests needed: (1) the guard-copy exception for `sq_in(X, lo, hi) ?
pf(X) : d` when `X` is any `pf_` argument text (it was only a getter application), (2) G4 admits `assert PRIOR ==>
(perm(P(a)) > none)` when `PRIOR` is built of guarded getter units and the ghost grammar and the conclusion is the held
row of an instance one of those units reads.

**What you read:** `git diff 3e70c9cc -- scripts/lint_viper.py scripts/test_lint_viper.py scripts/testdata` in the
session worktree (the lint is not frozen in a snapshot: read the working tree, and say the sha256 of
`scripts/lint_viper.py` you read); the lint-owners' reports `build/m4.5f3/s4/lint-owner-report-1.md` and
`build/m4.5f3/s4/lint-owner-2-report-1.md`; the emitted lemma Viper `build/m4.5f3/s4/l2/vpr/tests/**/lemma_*.vpr` and the
self-test's lemma cases (`build/m4.5f3/s4/l2/selftest/` or the directory the report names).

**The question:** can hand-written Viper pass the new rules while it holds something the encoder never writes and that
assumes or skips a check: a method marked as a lemma that writes memory, a parameter or a result, calls a non-lemma,
holds a loop, prints `decreases _` or no `decreases`, inhales, assigns a sequence local twice; a `Seq[Int]` formal or
`requires sq_in` on a method that is not a lemma's (the marker forged on an ordinary method, two markers, a marker on a
`__wf` method); a lemma call whose argument is not the ghost grammar; the two widenings admitting a guard copy or a
framing row whose `PRIOR` or `X` is not what the encoder writes (a quantifier, an `old`, a cell read, a different
instance in the conclusion). Write each attack as a mutated copy of an emitted file (`build/m4.5f3/s4/audit-ll/`) and
run `python3 scripts/lint_viper.py <file>` on it. Classify each finding blocking (a lint-admitted shape that assumes
something or skips a check the encoder always writes) / should-fix / note; mark each claim [R] or [I].
