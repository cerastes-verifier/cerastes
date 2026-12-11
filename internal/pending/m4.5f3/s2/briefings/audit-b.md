# Audit B (M4.5f3 session 2): Part B, sequences over predicates, one full round, 90 minutes

You are the soundness-auditor (read-only). A wrong program reported as verified is the worst outcome this project
has. Never call the `advisor` tool. Do not edit any file; write nothing but your probes, under your scratch directory
`build/m4.5f3/s2/audit-b/` of the session worktree (create it; nothing else there is yours). Machine share: at most 4
concurrent verifier runs (a `cerastes verify` or a Silicon `java` each count), batches through `xargs -P` only, none
while a `run_tests.py` or `viper_mutate.py` run is active (`ps -eo args | awk '$1 ~ /python/ &&
/run_tests.py|viper_mutate.py/'`). No-Silicon probes go through the regeneration hook
(`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`). Stop every process you start before you
hand back. Write your report to `build/m4.5f3/s2/auditor-report-1.md` as well as handing it back.

**What you read.** The snapshot `B` = `4d9b1be781e9a22fe3978ba5cb96fa524674df12` (`refs/tmp/f3-b1`) against the base `7deedf9e` (= `main`, Part A
committed and audited in session 1). The audit worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit` is detached at `B` (`git status` there
complains about the symlinked submodule paths: ignore it); its `build/` holds the frozen binaries of `B` (`.
build/env.sh` there). **Caution:** a frozen `cerastes` has its include directory compiled in: it reads the session
worktree's `include/cerastes.h` (the same text as `B`'s; nobody edits it during your audit). The rule text: record 0074
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 3, 4, 6, 8 to 11, and the facts S60 (a), (b), (c),
(e); the records it amends there: 0069 items 8 to 10 and 0070 items 1, 4 and 7 to 12. The authors' reports, all under
`build/m4.5f3/s2/`: the edg-backend's `edg-backend-report-2.md` (the reader: items 3, 8, 9, the refusals S-B1 to
S-B4) and later; the il-analyst's `il-analyst-report-1.md` (F3's list, item 10's rows) and later (the lowering, the
checker); the test-mutator's `test-mutator-report-*.md` and `test-mutator/part-b-tests.md` (the tests and their runs);
the lint-owner's `lint-owner-report-*.md` (the lint's new rules); the proofs: `build/m4.5f3/s2/b1/` (the rejection corpus and its raw texts identical to the base; the VIR self-test, 4382 + 1086 cases, 0 problems, the base outputs byte-identical) and the il-analyst's regeneration (`il-analyst-report-2.md`: 10,164 identical, 10 different = exactly F3's five programs in both modes). The cold read's items on
item 10: `internal/pending/m4.5f3/planning/cold-read.md` B1 and B2.

**Attacks (report each: held / broken, with evidence):**
1. **A getter's implied `ensures`** (item 4: a sequence getter's result holds only values of its element type, as
   `ensures sq_in(result, lo, hi)`, proved from its predicate's cell facts by Silicon's check of the function): is it
   proved and never assumed unproved? A payload of a wider or unsigned type read into `cerastes_seq(int)`, a `char`
   element, a payload with no range fact, a nested getter application, the recursion's base case; a vacuity probe (a
   predicate whose facts are contradictory must not verify a false `check`). Fact (i) for a sequence-valued getter
   application in a `__wf` method (`sq_in(<hva_ ghost>, lo, hi)`): stated only where the definition check proves it.
2. **Entry values against writes between entry and use** (item 8): `cerastes_old_value(g(p))` of a sequence getter
   in an `ensures`, a loop invariant (`old(...)`, `old[lh_k](...)`), as an operand or an argument: is it the value at
   the function's entry in every case (the list written, pushed, popped, freed or relinked before the loop or the
   use; `p` reassigned; the instance unfolded and refolded; two calls)? Can an entry value be read where its
   instance was not held at entry?
3. **Item 10 against Viper's own exhale**, in every case of two instances `P(a)`, `P(b)` of one nullable user
   predicate in one loop invariant: both null and two held; both null and one held; equal and non-null; `a` null and
   `b` not; distinct non-null; at the entry and at the back edge. Does any case let the invariant's exhale fail
   unmapped (exit 3), or verify with too little held? Is the rule limited to exactly two instances of one nullable
   user predicate (three or more, two predicates, a non-nullable predicate, a call, a contract: strict rows, byte for
   byte as before)? Vacuity (a `CERASTES_CHECK(0)` after the rows fails). A stray null instance (a user's extra
   `fold nodes(NULL)` never consumed) is still reported as a `leak`.
4. **The value clause** (item 3): only `cerastes_seq_len(g(p->m))` against an integer and `==`/`!=` of sequence
   expressions without `_at`, `_take`, `_drop`; a clause holds no operation with an obligation (0070 item 1): a
   `_of(T, c)` whose constant does not fit `T`, a constant folded to `size_t` (the reader folds an `int` constant
   that fits), a negative or huge constant, `_concat` of mixed element types, a clause the fold and the unfold read
   differently.
5. **Measures** (item 9): `cerastes_seq_len(g(v))` as a loop's and a function's measure: over an instance of the
   invariant or of the `requires` only; positive identification of the measure's shape (a length of another getter,
   of an entry value, inside arithmetic: refused); the termination rows present; a non-descending twin fails.
6. **The lint's new rules** (`scripts/lint_viper.py` against the base's; the lint-owner's reports): each new admission
   is positive identification of exactly the shape the encoder writes (write hand-made Viper that passes a new rule
   while holding a bracket, an operator, a `Seq` use or a row shape the encoder never writes); no old refusal
   weakened. Give this attack the time left after 1 to 5; what does not fit goes to the fixes' re-read.

Lead with the verdict (blocking / should-fix / notes), mark each claim [R] (read or run, with file:line or the command)
or [I] (inferred), and say which claims you reproduced and which you could not.

**Timing.** A `run_tests.py` run of the first Part B files on this build (the test-mutator's) is starting as you start:
read first, probe after it ends (gate on the `ps` line above). The lint's new rules are still being built: read what
the snapshot holds; later lint changes go to the fixes' re-read. The snapshot holds 15 of Part B's 61 test files (the
rest are drafts under `build/m4.5f3/s2/test-mutator/drafts/`, readable).
