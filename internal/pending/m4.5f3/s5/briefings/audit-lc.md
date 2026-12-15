# Audit LC (M4.5f3 session 5): the lint compares the rows above a lemma call with the callee's `requires`, 40 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write nothing but notes and probes under
`build/m4.5f3/s5/audit-lc/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s5/auditor-report-2.md` (as well as handing it back). At most 2 lint runs at a time (the
lint starts one JVM for its token check). Stop every process you start. Time box: 40 minutes (60 at most); lead with
the verdict.

**Why.** The lint (`scripts/lint_viper.py`, record 0067) identifies positively every line the encoder writes, so that a
defect of the encoder that writes something else is refused rather than verified. Session 4's Audit MR found (note 7)
that the `assert` rows right above a lemma call, which restate the callee's `requires` at the call's arguments so that a
failure is a `precondition` error at the user's line, were not compared with that `requires`: a wrong precondition row,
a row over another local, a deleted row and `assert true` were admitted (`internal/pending/m4.5f3/s4/reports/lint-owner-m2-report-1.md`,
"Task 3"). Fail closed already (Silicon checks the precondition at the call itself, whose failure is an `internal`
row the driver refuses), but the lint's rule is positive identification. The lint-owner built the comparison this
session. Read record 0074 items 16 ("The call", "As built") and 19 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`),
the lint-owner's report `build/m4.5f3/s5/lint-owner-report-1.md`, and the diff (`git diff bc7b702e <snapshot> --
scripts/` in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`, detached at
the snapshot named in your spawn message). The encoder that writes these rows: `src/vir/lower.cpp`, the lowering of
`Stmt::Kind::GhostCall`. The real corpus: `build/m4.5f3/s5/base/vpr/` (the session's baseline; lemma methods carry the
comment `// C/C++ lemma`).

**The attacks** (hand-written Viper, each run through the snapshot's lint; the oracle for "the encoder writes it" is
the corpus and the lowering):
1. Viper that the encoder never writes and the new rule admits: a callee clause restated with a formal left in, with
   the actuals swapped between two parameters of one type, over a temporary the encoder does not write, with an extra
   conjunct, an implication or a guard around it; the `sq_in` row of a sequence argument with other bounds or over
   another argument; rows reordered across a cell row; a call of a lemma whose `requires` holds an instance, a range or
   a quantifier, and of one with no `requires`; two lemma calls in a row; a lemma call inside a lemma's body.
2. Viper the encoder writes that the new rule refuses (a false refusal: fail closed, but name it): run the lint over
   every lemma-calling file of the corpus if the report's proof does not already cover it, and over the shapes the
   lowering can produce that no test has (read `GhostCall`'s lowering for them).
3. The rule's anchoring: does it find "the call of a lemma's method" positively (the `// C/C++ lemma` marker, the
   method name), and can a non-lemma method call with rows above it slip into it or out of it?
Classify each finding blocking (Viper that changes a verdict admitted) / should-fix / note; mark each claim [R] or [I];
give each finding its `.vpr` text.
