[Read build/m4.5e2/briefings/common.md first: it is the first half of this briefing.]

Your role is test-mutator (instance 1). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/. You hold
scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work.

Read: the plan's sections 3 (item 6), 4, 10, 11 (Flips C) and your column of section 8 for Part C; record 0065
items 1 and 7 to 10 (with their amendment paragraphs); internal/pending/m4.5e2/s2/test-mutator-state.md and
test-mutator-report-2.md; internal/pending/m4.5e2/s2/partC/README.md section 2 and
internal/pending/m4.5e2/s2/partC/tests-c-draft/README.md.

Task 1, Step 0 (plan section 6, item 3), on the frozen build. edg-backend ships the lanes now: wait for the
line "FROZEN READY: <path>" in build/m4.5e2/edg-backend-state.md (look every two or three minutes; meanwhile do
Task 2's reading and desk work). Then, in lane work, both modes:
- R1: today's rows of every pin file the plan's section 11 names under "C:" (the ten files it lists, the three
  that stay rejected included), AND of the four staging pins of session 1 that Part C lifts:
  tests/memory/negative/reject_contract_pointer_add.c, reject_range_at_offset.c,
  reject_range_at_element_address.c and ptr_arith_reject_pure_arg.c. Each must be what section 11 (or the file
  itself) says; a difference goes to the orchestrator before anything is flipped. THE FOUR STAGING PINS ARE THE
  OWNER'S QUESTION 501 (invariant 1): record their rows; do not touch them until the orchestrator gives you the
  owner's answer.
- R3: scripts/rejections.py into build/m4.5e2/s0/rejected-base.txt (the lane's copy and a copy here).
- R2 is not needed (every form has a pin since session 1).
These are the only run_tests.py runs before the first joined proof.

Task 2, Part C's tests brought up to the record as it stands now (desk work: NOTHING of it runs before the
joined build exists, and nothing is copied into tests/ yet; work on copies under build/m4.5e2/partC-tests/).
- Session 2 left 16 files for item 7 (internal/pending/m4.5e2/s2/partC/tests/) and 42 drafts for items 8 to 10
  (tests-c-draft/), with their registered rows. Part C's cap is 44 files (plan section 10), audit-requested
  files on top; 58 is over it. Propose the set of at most 44: one positive and one error twin per rule of items
  7 to 10, one pin row per rejected form of item 1's table (several pin rows may share one file; a pin file
  holds one rejected form per function). Say which files you merge or drop and why. Do not delete session 2's
  copies.
- Settled with the advisor today (questions 508 to 512, each fail closed), each needing its pin row and, where
  named, a positive:
  * `owns_range(k + p, n)` stays rejected (M8).
  * `p - c` as the pointer argument of a quantifier or of a pure application stays rejected; C++'s `&*(p + 1)`
    as such an argument stays rejected (C23 folds it and accepts it: a row per mode); a range or element atom at
    an offset in a `pure` function's own requires stays rejected (M4.5f1).
  * `owns(p[0])` in a requires against `owns_range(p, 1)` in the ensures (and the reverse) is rejected with a
    text of its own; `owns(p[i])` against `owns(p[i])` is a pair and verifies (a positive with a twin).
  * a CONSTANT NEGATIVE offset in an atom's base (`owns_range(&p[-1], n)`, `owns_range(p + -1, n)`,
    `owns(p[-1])`) and in a quantifier's or application's pointer argument is rejected at its C line (M8); the
    value form `result == p + -1` is NOT rejected (item 7: its bound row is an obligation of the position); a
    SYMBOLIC k that may be negative is accepted by the encoder and its caller twin fails at the call's shape row
    (`permission`).
  * Question 510 (a global array plus a constant in a check or invariant, `check(q == g + 1)`,
    `forall(f, g + 1, 3)`) is open: mark its files "waits on 510".
- Flips C (plan section 11): prepare, as a list in your report and NOT yet in the tree, exactly what each
  listed file loses or keeps and the positive with an error twin that each lifted construct gets (name the file
  of your set that is it).
- The compiler cells (clang and GCC, both modes, no flag, -Wall, -Wall -Wextra) for any rejection in your set
  that follows the compilers: list which you need measured; measure them in lane work after R1 and R3.
- Report 1: R1's rows (file, line, tag, as section 11 says or not), R3's counts, the proposed set of at most
  44 with each file's registered `expect:` rows, the rows still marked unsure, the Flips C list, the cells.
  Your state file ready for a fresh instance.
