**Commit E: proceed after the changes. Commit 4: proceed after the changes.** 5 questions answered, none sent back. No wrong program that verifies turned up in the sources.

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14, S = W/build/s14/s2.

# Commit E

**Q1. Yes, when findings 1 to 4 are done.** Fails closed. The seven items of my call 1 and Audit E's two should-fix are closed:
- Audit E 1: `own_block_site_rest_dropped.c`, `own_block_site_tree_right_dropped.c` (`leak`) and three `s1421_*` self-test cases. Audit E 2: eleven C tests, green in both modes on e2 (run9, run10).
- Call 1: items 1 to 5 are in the cut. Of item 6, the handoff is left for the close; item 7 (deviations) stands in the status draft.
- The cut's `src/`, `include/` and `scripts/` equal e2's, so e2's proof and tests hold for it. A change under `src/` voids them.

1. (blocking) **The lint evidence is not complete.**
   - When I looked: `S/lint-owner-b/e/corpus.log` was empty, 178 of 250 `test_lint_viper` classes had passed (the two non-zero ones, `Check` and `Row`, are helper classes), no `test_lint_mutate` class of this round had run, and `READY-E` did not exist. The mutants are done: 0 clean, 0 regressions.
   - Run the four suites of Commit 3 on the cut itself. Include the `KeptSweep` classes, which his list leaves out: the patch changes the text that every rule reads (`read_return_unfolds`, `without_lines`), and the full check is owed, so nothing else would run them soon.
   - Then `chkcut.sh` on the cut with the patch in it.
2. (should fix) **No page tells the user (invariant 8).** `memory.adoc`, `#owning-lists`, says that cerastes opens a node "where the program dereferences it" and closes open nodes "at a `return`". For `h != NULL && cerastes_owns_block(h)` it now does the opposite at the `return`. Add to the first bullet, for example: "It also opens the first node before a `return`, and at the end of the body, where the `ensures` hands that node over by its block (`h != NULL && cerastes_owns_block(h)`, or the result): a function may walk such a list, or lend it to a call, and return." `cute.sh` takes `memory.adoc`. Build the docs on the cut.
3. (should fix) **The message (`S/rec/msg-e.txt`) leaves out** the page, the 52 test files, and the three older lint fixtures that change (`scripts/testdata/predicates/{node_folders,node_item_site,tree_site}.vpr` with their maps). Give the reason for those: the rule refuses the old text.
4. (should fix) **`internal/notes/s9.md`:** lint-owner-b's report says its sentences are owed. They are in neither the cut nor his patch.

**Q2. Yes to both.** No soundness content.
- The pin is the only existing `expect:` line that changes. No golden under `tests/` changes.
- Every new must-fail test names a `twin:` that exists and expects `verified` (checked by script). The one test that named the pin, `own_walk_block_site_contract_list.c`, has a new exemption text. `own_walk_block_site_contract_unfold.c` is now the twin of `..._handed_away.c`.
5. (note) The twin of `holder_first`, `holder_last` and `holder_after_push` is `own_block_site_two_nodes_pair.c`, which has no holder. `tests/memory/own_deep_call_site_beside.c` promises a stack and a node together, verifies, and is among the 23 changed positives: a better twin. Comment lines only.

**Q3. Yes.** I compared the texts with `block_returns`, `postconditions`, the emitted Viper (`own_walk_block_site_contract_unfold.c`, lines 127 to 130) and the lint patch.
- 0071 item 6: place, guard, order, internal error and "no row" are as built. Item 14 and 0038 item 9a(4) match the patch. 0077 item 8 is right.
- `internal/encoding.md` describes the lint rule, so it is true only with the patch in the same commit.

# Commit 4

**Q4. Nothing of the acceptance is missing in the files.** The port and its four twins ran in both modes, `native-ok` with clang and GCC. The files in W equal the ones that ran, and their Viper on e2 equals f3's (from the report).

6. (should fix) **`tutorial/sequences.adoc`, last section: "A loop that walks such a list" points at the wrong list.** The sentence before it ends with the nodes cerastes writes for owning fields, and there the clause is rejected. Write "A loop that walks a list over a predicate of your own and keeps it says with ...".
7. (should fix) **`internal/notes/m4.8-triage.md`:** A1 still says 25 files; there are 26. A2 now gives a VeriFast run of this machine and still says "(not run here)".
8. (should fix) **`chkcut.sh` on Commit 4's own cut** (`build_docs.sh`, `check_doc_examples.py --html`). The tutorial changed after Audit P, and I found no docs build after that.
9. (note) `run_contracts.py`: level 1 gave the same result; at level 2 no postcondition of `push_all.c` ran (the cast of `cerastes_old_value`). Say so in the status entry.
10. (note) `tutorial/lists.adoc`, "What is next", names three ports; `push_all.c` fits there.

`internal/differential.md`: settled: "the outcome stands in m4.8-triage.md, A2, until M4.8 writes the file; a deviation". The alternative, a file with one row now, would settle M4.8's format early for no reader.

# Q5. The close

**Of §1's forms, all are delivered:** K, N and C in session 1; F, P and D with these commits. Two parts are narrower than planned, both fail closed and are listed: `cerastes_old` in the clause, and question 1424's operators. What is left is documents and the check:

11. (should fix) **`internal/pending/s14/s2/` does not exist,** and record 0077 "As built (session 2)", already landed, names it. File the reports there.
12. (should fix) **Stale after Commit E:** `internal/handoff.md` (1421 is still an open question in §8, with (a) as its default; also §2, §3, §5) and `internal/notes/s14.md` ("session 2 next", the old floors, next question 1423). Also owed: `plan.md`'s row, `done.md`, 0077's status line with the hashes and Commit E.
13. (should fix) **A lint limit without a home:** lint-owner-b's false refusal of a function that holds a string literal and hands back a list node's block (his report 1, "Found, not fixed"). I found it in neither `m4.8.md` nor `m8.md`. It fails closed, but it turns `check.sh` red for a test of that form.
14. (should fix) **The status draft lists four corrected `expect:` lines of new tests.** Add the eight of Commit E (test-mutator-c report 3) and the two of his report 2 (`guarded_when_overflow`, `folded_constant_false`).
15. (note) **The full check.** The plan allows "recorded as owed", and S15 runs the joint one. Say in the handoff that `main` with session 1 has had no full check since the merge, so this is the first for all of S14; that a red result reopens the row; and that nothing should be pushed before it. S15 also asked for the open findings of Audits E and F by name.

# Checked
- Read: the cut's diff outside the new self-test file; the code of `block_returns` and `guarded_unfold`; the lint patch's rule (it applies to W's scripts); the port, its twins' headers, the tutorial's diff and new examples; the reports of Audits E and P, il-analyst-l-b, il-analyst-l-c 3, lint-owner-b 1, test-mutator-c 1 to 3; the state log.
- From reports, not checked: the proof counts (140 files, 172 blocks, 0 rejections differ), the 46 equal outputs, the VeriFast run, Audit P's line-map check, S15's agreement.

# Needs
The corpus lint's log, the four suites on Commit E's cut, and `chkcut.sh` on both cuts. With these green and the changes above made, both commits can land without another call, unless one of them shows something new.
