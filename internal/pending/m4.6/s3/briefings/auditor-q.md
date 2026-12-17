# Soundness audit Q: M4.6 Part V's first item, the lift of question 597 (a negated quantifier in a `pure` function's `ensures`), one full round, 90 minutes

You are the soundness-auditor of cerastes M4.6 session 3 (record 0075 "Chars and strings",
`internal/decisions/0075-chars-and-strings.md`; plan `.claude/plans/m4-6-chars-and-strings.md` §4 "Part V"). You read
and probe; you never edit any repository file, and you never call the advisor. **Write your full report to
`build/m4.6/s3/auditor-q/report.md`** (create the directory; it is your only writable place besides scratch under
`build/m4.6/s3/auditor-q/`), and hand back only the verdict line (PASS, or BLOCKING with the count), the blocking list
(one line each) and the report's path. Machine share: **2 verifier runs** at a time (Silicon one or two at a time).

**What to read.**
- The diff: `git diff 31ca9b27 refs/tmp/m4.6-s3-q1 -- src include internal/encoding.md internal/il-inventory.md` in
  `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6` (SNAPBASE = `31ca9b27`, the branch tip; SNAP = `refs/tmp/m4.6-s3-q1` = `3b95c8bb`):
  `encode.cpp` (`forall_negated_`, `negated_forall_context`, `negated_forall_call`, the marking in
  `mark_forall_positions`' `||` branch at the clause root, the test in `forall_site_read`); `vir.h`/`vir.cpp` (the
  shared predicate); `check.cpp` (the acceptance of the one position); `lower.cpp` (form A, the C23 peel, the backstop,
  `__wf`'s `prior`); `selftest_cases67.inc`; `include/cerastes.h:106`.
- The audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s3/audit-q` is checked out at `refs/tmp/m4.6-s3-q1` with the frozen binaries in its `build/` and its own
  `build/env.sh`; the lift's tests are in it (`tests/memory/forall_not_*.c`, `tests/memory/negative/forall_not_*.c`).
- The rule text: record 0075 item 14's block "The negated quantifier, as designed" (and the paragraph before it,
  "The helper's own contract (question 597; S61 (c))"); record 0061 (items 1, 3, 6, 7: the positive quantifier, its
  rows, `f__wf`); the designs `internal/pending/m4.6/s3/part-q-encoder.md` and `part-q-vir.md` (§1.3, §2, §3: the
  argument and the table of rows under `!`); `build/m4.6/s3/GO-Q` (the decisions: the whole clause only).
- The measurements: `build/m4.6/s3/il-analyst-q/runs.log` and its hand-made Viper `build/m4.6/s3/il-analyst-q/Q/`.

**What to decide** (in this order; stop at the time box and say what you did not read):
1. **The position test** (encoder and `check.cpp` alike): exactly `L || !cerastes_forall(...)` as the whole `ensures`
   clause of a `pure`, non-predicate, non-lemma, non-getter function, `L` quantifier-free. Attack it: a `&&` conjunct,
   `c || (r || !F)`, `!F || r`, `!!F`, `!(F && g)`, a cast, `r == F`, a `?:` arm, the shape in a `requires`, an ordinary
   function, a predicate, a lemma, a getter, a loop invariant, a `check`, a `decreases`, under `old`, a macro that
   hides the `!`, C++'s `not`/`or` tokens, `cerastes::forall`. Does any other shape reach the lowering's negated path?
   Do the encoder's and `check.cpp`'s tests accept the same set?
2. **The lowering under `||`'s short circuit and under `!`:** where the negated quantifier's well-formedness and
   permission (framing) rows sit; that every read under the binder is still asked for every index in range (not only
   for a witness, not only where `E` holds), under the guard `!L` and nothing weaker; the default value of an unframed
   read in the `ite` chain cannot become a spurious witness without a failed row; `D` (type range, the multi-class
   slot equalities) inside the negation, every obligation row outside; the C23 peel only for this shape; any other
   `Not` over a `Forall` an internal error.
3. **`__wf`'s `prior`** without the negated clause: no later row assumes it; nothing else changes.
4. **What a caller learns** (the post-axiom of a Viper function whose postcondition holds `!(forall …)`): can a caller
   derive a witness the function never proved, e.g. where the function's precondition does not hold, or across a
   heap change (the function's heap dependence: its precondition's read permissions frame it)?
5. **The helper's termination and a helper with a false converse:** the recursive helper's measure (`decreases n -
   i`) and its recursive call's precondition; write a helper whose converse `ensures` is false and confirm it fails at
   that `ensures` (the twins exist: check them and add your own probes); a converse that holds only through a
   recursive call that does not terminate.
6. **Vacuity:** the helper's contract and a caller with `assert false` after the call fail.
7. Anything that changes an existing program's verdict, Viper or map (the proofs: the orchestrator gives you their
   reports when they are in; the self-test's old outputs are said to be byte-identical).

Each blocking item: a program (in your report) that verifies though wrong, or a rule the design states that the code
does not keep. Should-fix: fail-closed problems and gaps in the tests. Notes: the rest.
