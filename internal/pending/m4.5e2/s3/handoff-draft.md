# DRAFT of the handoff's two blocks for M4.5e2 session 3 (the orchestrator's working draft, 12:13 UTC Dec 4;
# in the form "PART C NOT COMMITTED; FULL CHECK NOT RUN"; bring the [fill] fields up to date from
# build/m4.5e2/orchestrator-state.md, then put block A at the head of internal/handoff.md §1 and §2 and block B
# in place of "### Questions for the owner (after M4.5e2 session 2, 2026-12-03)")

## BLOCK A: state and the next session's first steps

**Read this first (after M4.5e2 session 3, 2026-12-03/04).** Session 3 built ALL of Part C (record 0065 items 7
to 10: pointer arithmetic, differences and orderings in annotations; a range atom at an offset; an atom on one
element; the quantifier's and the `pure` application's pointer argument at a constant offset), proved it,
had it audited in three rounds and three re-reads, and **did not commit it: the full check's Viper lint step
refuses Part C's own emitted text in three older, reserved lint rules, and admitting it is the owner's
decision (question 532, first below). The full check was NOT run** (either answer changes the tree).

- **Git.** Branch `m4.5e2-s3` (worktree `.claude/worktrees/m4.5e2-s3`), base `aeffe16c`. ON THE BRANCH: only
  record 0065's amendments (documents; [fill: the list of commits, `git log --oneline aeffe16c..HEAD`]). **NOT ON
  THE BRANCH, in the working tree and in the ref `refs/tmp/e2-wt<NN>` [fill: the last whole-worktree
  snapshot]:** `src/` (the joined tree of Part C = `refs/tmp/e2-j45` [fill if a later one]), `tests/` (141+ new
  files, 10 removed, 4 modified), `doc/` (pages and 6 examples), `scripts/` (the lint: `refs/tmp/e2-lint50`
  [fill]), `internal/encoding.md`, `internal/handoff.md`, `plan.md`. Nothing is pushed. `refs/tmp/*` are local
  refs: a `git gc` does not remove them, a fresh clone does not have them.
- **What is proved about that tree** (each with its report under `build/m4.5e2/`, to be committed as
  `internal/pending/m4.5e2/s3/`): the joined proof against the base `aeffe16c` ([fill: e59 on `e2-j45`]: the VIR
  self-test's output of the base's 3,738 cases and the regeneration of 7,832 files byte-identical; the
  rejection corpus differs in exactly the 22 runs Flips C and question 501 name); the timed run of all the
  session's new and changed tests through `scripts/run_tests.py` ([fill: the third run's line]); three audit
  rounds and three re-reads ([fill: C-f's result]): no wrong program that the record accepts verifies.
- **What is NOT done:** Part C's commit; the full check (`CERASTES_LONG=1 scripts/check.sh`); the lint's audit
  read of the three patch pairs (held until the owner answers, so that it reads what is applied); Flips X2
  (the owner's 499: after Part C's commit); Parts D, E, H1 to H4.

**The next session's exact first steps** (it is "session 4 of the same plan"; it starts by finishing Part C):
1. Read the owner's answer to question 532 (below). The worktree and the refs above must still exist; if the
   working tree was lost, `git checkout -f refs/tmp/e2-wt<NN> -- .` in a worktree at the branch's tip restores
   it (then `git status` shows the same untracked and modified files).
2. **If the answer is "admit" (the recommended one):** from the worktree root apply the six patch files of
   `build/m4.5e2/lint/amount-patch/` (in the committed copy: `internal/pending/m4.5e2/s3/lint/amount-patch/`) with
   the one `for` loop of lint-owner report 8; run `python3 scripts/test_lint_viper.py`, `test_lint_mutate.py`,
   `test_lintcmp.py`; run check.sh's two lint commands over the tests' kept Viper and the self-test's output
   (0 refused expected: lint-owner report 8's copy `m8/all2` shows it); THEN a soundness-auditor read of the
   lint's whole diff since `aeffe16c` (the session's rules P1 to P3, `lint_offset_calls`, `lint_offset_loops`,
   `quantifier_tie_problem`, the K grammar, the scalar tie's sign, and the three patch pairs: the
   application-guard pair's call-site gate first: it takes the next method call anywhere later in the body);
   fix what it finds; then the preflight and the ONE full check (locally unless the box is clearly faster:
   it was down from 23:18 to 07:45 UTC and rebooted; its lanes hold only early snapshots of session 3 and
   its containers are stopped); then Part C's commit by `git commit-tree` of the joined tree with the
   documents; then advisor checkpoint 3 and Flips X2.
3. **If the answer is "keep the rules":** Part C commits WITHOUT what the three rules refuse; that is new code
   (refusals in the encoder or the checker), a new audit read and a new joined proof: plan it as the first
   part of the session, from lint-owner report 6 item 5 (the exact contract shapes) and report 8 (R1).
4. Before either: re-read `build/m4.5e2/status-draft.md`'s deviations list and this block.

## BLOCK B: Questions for the owner (after M4.5e2 session 3, 2026-12-04)

Each says first whether it is fail closed or unsound, and gives a recommended default.

**1. Question 532 (Part C's commit and the full check wait on it). Fail closed either way: it decides which
emitted Viper the lint refuses, not what `cerastes verify` reports.**
The Viper lint is an allow-list over the text cerastes emits; the full check runs it over every test's Viper
and over the VIR self-test's output. Three of its OLDER rules, of the kinds the plan reserves for you ("any
edit that would loosen an amount, guard, kept-flag or offset-zero rule of the lint"), refuse text that Part C
emits for programs that verify:
- **the amount line** (the amount rule, record 0060 item 6): when code CALLS a function whose `requires` holds
  `reads_range(p + k, n)`, `reads(p[i])` or `reads(*(p + k))`, the share lent to the callee is computed from the
  range's first element, which is now at `offset_of(p) + k`; the rule knows that element only at
  `offset_of(p)`. Refused today: six C programs (the Memory page's example `element_atom.c`,
  `ptr_spec_elem_atom_get_set.c`, `ptr_spec_range_offset_var.c`, `ptr_spec_range_offset_loop.c`,
  `ptr_spec_second_pointer_value.c` and its twin) and 13 self-test cases;
- **the kept-fact intervals** (two guard-interval rules, records 0061 and 0062): a function whose own contract
  holds a `reads` range at an offset beside a `pure` application or a quantifier over that range: the fact
  kept from `requires` to `ensures` is guarded by the range's interval, which now starts at an offset. Refused
  today: 7 self-test cases; no C test has the shape;
- **the application guard** (`app_guard_quantifier_problem`, record 0062): a quantified clause read through a
  second pointer placed with `q == p + 1`, where the elements are held by `p`'s range. Refused today: the test
  of the very workaround the checker's message recommends
  (`ptr_spec_apply_quantified_callee_second_pointer.c`) and its twin.
No `owns` form at an offset produces any of these lines.
*Options.* **(a) Admit a range at an offset in those three rules (recommended).** Each production exists as a
patch pair on a copy, never applied: the old form's branch byte for byte; reachable only for the call or the
function that holds that range at that offset; a mutation class that adds an offset to ordinary lines leaves
no mutant clean, and a deliberately ungated variant admits them; with all six patch files the full check's
two lint commands give 0 refused over the final tree's tests and self-test output, the lint's own suites
pass, and the old corpus (7,832 files) is unchanged. Two things you should know before saying yes: the
application-guard patch's call-site gate is not shown by the old corpus to decide anything (no old line where
only that gate decides), and it reads the atoms of the next method call anywhere later in the body, not of
the call the row belongs to; and no auditor has read the lint's diff yet (it is the next session's first
audit, after your answer). **(b) Keep the rules.** Part C then commits without: a `reads` range or element at
an offset in a function that code calls; a `reads` range at an offset beside a `pure` application or a
quantifier in a function's own contract; a quantifier or an application through a second pointer over
another pointer's range. Each needs a rejection with a diagnostic (new code, a new audit read), the six
programs and the workaround's test leave the set, and the Memory page loses `element_atom.c`. **(c)** another
emitted shape for those lines: a lowering change and a new proof.

**2. Question 529 (audit round C-a, finding 2). NOT "no soundness content": an annotation that C makes false is
reported verified; no code is affected.** An ordering in an annotation is a statement, "both point into one
object and are ordered", and "one object" is one BLOCK of the memory model. Two members of one structure are
two blocks, so `check(!(&s.x < &s.y))` (through pointer variables) verifies, although C says `&s.x < &s.y` is
true. Code is not affected: an ordering in code is a checked operation and is reported. *Recommended:* keep as
built for M4, list it in M8 with the record's wording corrected (done), and decide with M4.8's differential
set whether "one object" should become "one outermost object"; the il-analyst's cost paragraph is in its
report 8. *Alternative:* build the outermost-object meaning now (a change to every ordering statement's
Viper).

**3. Question 506: does the session-length rule stand?** No soundness content. You lifted the twelve-hour cap.
The rule taken: decide only at split points; a part begun runs to its commit; the next part starts only if
the orchestrator's context has not compacted, or once with the state log re-read; never after a second
compaction. This session ran about [fill] hours on one part; the orchestrator's context compacted [fill]
time(s). *Recommended:* keep the rule, and add "a part that has had three audit rounds is closed at the next
clean snapshot even if its commit is blocked" (this session's situation).

**4. The model bound of an object's length (question 528's alternative).** Fail closed today: a pointer
difference used other than as the direct operand of a comparison must fit its type, and cerastes can show
that only where a range bounds both pointers (`return q - p;` under an ordering alone is reported as
`overflow`). *Alternative:* state in the model that no object has more than `PTRDIFF_MAX` elements; it
changes every program's Viper (a flip of its own). *Recommended:* leave it; revisit with H1 (heap arrays),
where the allocation's size gives the bound.

**5. Narrowings of record 0065 taken with the advisor, for your review** (each fail closed; §8's session 3
subsection has them in full): 536 (a quantifier's or application's argument offset is a constant); 541 (a
constants-only offset the checker cannot compute is rejected: **in C++20 no spelling of an enumerator is an
atom's offset any more; `p + (int)N` verified before the rule**); 543 (a `pure` function whose contract holds a
quantifier cannot be applied to a pointer at an offset: rejected after two internal-error findings in one
rule); 539 (`1 + p` accepted as such an argument though an atom's `k + p` is rejected).

**6. Question 501's text was wrong.** It said `ptr_arith_reject_pure_arg.c` kept other rows; the file has one
row. By your answer ("Retire with Part C") all four staging pins are removed with Part C.

**7. Older than this session, found by its audits, each fail closed; recommended home M4.8** (plan.md's M4.8 row
[fill: added]): (a) a `pure` function whose quantified clause has an unindexed read, applied to a bare
argument in a `check`: an internal error (round C-c's N1); (b) a call from code of a function whose `requires`
applies a quantified-clause callee to a pointer parameter that no written quantifier of that `requires`
subscripts, with an argument that is not a variable: an internal error ("the pointer a quantified read
subscripts is not a variable"); (c) a loop invariant with two `pure` applications over one local array does
not finish in 300 s, at offset zero too (N2).

**8. Older than this session, in the lint and the pages** (recommended: S9 for the first, the next docs commit
for the second): the zero-form amount rule accepts the liveness term of ANOTHER variable (48 mutants over the
old corpus; the lint agent's reading, not verified: only a false alarm can follow); the pages render `<=` and
`->` inside a plain code span as arrows (`i ⇐ n`, `p→q`) in older text (this session's new text avoids it).

**9. The cleanup** [fill: the script's path; lane outputs, `build/m4.5e2/lint/m5..m8`, the audit directories'
`regen` and `vir` (about 1.1 GB), the scratchpad's `root`, `hits`, `hits2`, `pr`; the local lane and audit
worktrees; the box's stopped containers are not ours to remove].
