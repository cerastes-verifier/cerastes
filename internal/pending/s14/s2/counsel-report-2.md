**Proceed after the changes.** Do not land 9abec4cc3e. No wrong program that verifies turned up in the sources. 4 questions answered, none sent back.

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14, S = W/build/s14/s2. Line numbers are the cut's.

# Q1. Findings
**Blocking (all fail closed)**
1. **Re-read RF's three should-fix items** (S/audit-rf/report.md; it came in while I read).
   - What is open: `i == 0 || nodes_count(n) / 2 >= 0` is a correct clause and ends in exit 3 (src/vir/lower.cpp:23115, `buries_ghost`). `len / 2`, where C converts the literal, is refused (src/backend/encode.cpp:41858). No must-fail test pins a guarded obligation (invariant 2).
   - Your three assignments (16:01Z) stay inside the plan. Conditions:
     - The lowering leaves out an obligation only if it is closed and evaluates to true. Any node the evaluator does not know keeps the obligation.
     - The reader must replace a folded part by a `Const` node before `ghosts` is collected. `keeps_clause` in check.cpp compares that list, and a part that is still a ghost gives exit 3 again. A fold that overflows stays unfolded.
   - Cheaper way out, if this round fails too: refuse those operators under a ghost guard, pin it, correct question 1424.
2. **A source change voids f2's proof for the cut.** On the new snapshot:
   - self-test, regeneration and rejections against `base`;
   - Viper of the Part F tests against f2's, and a run of each test that differs, plus the new tests;
   - RF's same instance reads the fix's diff.
3. **The lint's evidence is owed.**
   - Audit FL's three fixes with fixtures x1_div, z7_zero, p7_two_good. lint-owner-b's state file (10:45) does not mention them: check that he has the task.
   - Then the three lint suites (plan §6), and the fixed lint over the final regeneration and self-test files. The run now going does not count: `lintf.sh` uses f2's own, old lint.
   - Compare his diff with the auditor's scratch fix, S/audit-fl/fix/scripts/lint_viper.py. A ghost's value must still admit no memory read.
   - `cut3.sh` copies `lint_viper.py` whole from W: Commit E's lint patch must not be in W/scripts when you cut.

**Should fix, in the same cut**
4. **include/cerastes.h:128 is false in this commit:** "Verification of such a walk is not built yet: the front end reads the clause and refuses the program." Users read this header. Keep the line count, so no position moves. src/vir/vir.h:814 says the same.
5. **Audit F note 7:** record 0077 "Not built" says that a step `n = n->next` verifies for K2. No test in the cut has the form. Add S/audit-f/p/h1.c as a must-verify test (one run).
6. **Audit F note 6:** annotations.adoc does not say that an overflow in the clause over a getter's value is reported as `invariant-entry` or `invariant-preserved`, not `overflow`. One sentence.
7. **`build_docs.sh` and `check_doc_examples.py` on the cut itself.** I found one "clean" in the state log (14:55Z). annotations.adoc changed later (question 1424's `take` and `drop`), and the pages without the tutorial were never built together.
8. **internal/notes/m8.md:996** points to `tests/memory/verifast/push_all.c`, which is Commit 4's. Name `pred_walk_push_all.c`.

**Notes**
9. Audit F's five should-fix items: 2 to 5 are closed (4 by its listed reason), 1 is finding 1 above. Notes 5 and 12 (message texts) are open: list them.
10. `run_contracts` level 2 refused all 9 programs, so no postcondition ran as written. With `const` added, 5 ran the same and 4 were refused. State it so.
11. Questions 1423 and 1424 were settled without counsel. I agree with both; both fail closed. 1424's "end in no exit 3 any more" is untrue until finding 1 is closed.
12. Commit message: add memory.adoc's section, RF and the lint fixes; take the counts from the new proof. It has no Claude trailer: keep it so (owner's rule).

# Q2. `expect:` lines
**None changes.** Under `tests/` and `doc/modules/ROOT/examples` the diff only adds files; no golden changes. The self-test case still expects a rejection and only its text changed: it pinned the refusal that Part F lifts. No emitted `inhale` or `assume` is added; the token `lhs` is record 0077 item 13's.

# Q3. Record 0077 in the cut
No contradiction that touches soundness. Seven places to correct:
- **Item 11, "no literal (a constant after folding)":** the code takes only a `Const` node; `/ -2`, `/ (int)2LL` and a converted `2` are refused. Make the text match what finding 1 builds.
- **Item 11, tags:** it gives `unsupported_annotation` for `cerastes_old` and for a side effect. The tests pin `unsupported_expression` with `unsupported_type` (pred_walk_reject_old.c) and `annotation_side_effect` (pred_keeps_reject_side_effect.c).
- **"Not built", `while (n->next != NULL)` "is refused as before":** for K2 it is `permission` (pred_walk_limit_cond_deref.c). m8.md:996 has the same words.
- **Status:** says the test before K2's `else` package was "not run"; four tests now reach it. It also names no revision of this session (items 3, 7, 9, 11, 12).
- **"As built", line 203:** item 11 "is read and checked behind a refusal". True of session 1 only. Add a short "As built (session 2, Part F)" in this commit, not in Commit 4: guards, backstop, two marked rows, proofs.
- **encoding.md:2494** describes only a negated ghost. The code sets every ghost of a guard by itself and has the backstop `buries_ghost`.
- **annotations.adoc `#keeps`:** agrees with the record but for finding 6. Two gaps: memory.adoc says a walk's condition may dereference the walking pointer, so say here that a walk with the clause may not; and "between a getter's value and a local" leaves out the constants that are refused.

# Q4. Three commits
**Settled:** "Commit 3, then Commit E, then Commit 4." No soundness content. E changes the Viper of 70 existing programs and carries the owner's one flip, so it needs its own proof and audit; folding it into 3 or 4 would blur "no existing program changes".
- After E, compare the Viper of Commit 4's 17 files on E's build with f2's, and rerun those that differ: they ran on f2 only.
- If E slips, memory.adoc lacks a limit that still holds (question 1421), and questions.md's "Built as record 0071 item 6" is untrue. Write "to be built" now.

# Checked
- Read: the cut's diff of lower.cpp, encode.cpp, vir.cpp, vir.h, emit.cpp and report.*, most of check.cpp's, the pages, notes and record 0077; the reports of Audit F, FL and RF.
- By git: the cut's `src` and `include` equal f2's; its tests are f2's without the port, with the three repaired positives.
- Every row of items 5 to 7 has a must-fail test, an altered-Viper fixture or a listed reason, by test headers and reports.
- From reports, not checked: the proof counts, 337 passed, the self-test results, the auditors' runs.

# Needs
The new snapshot's proof, the fixed lint's logs, RF's word on the fix, and the docs build's output. With these four and findings 4 to 8 done, Commit 3 can land without another call, unless one of them shows something new.
