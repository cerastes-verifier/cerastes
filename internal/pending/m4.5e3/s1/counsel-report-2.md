**Counsel, call 2: proceed after the changes.** 4 questions answered, none sent back, nothing for the owner before the commit. No finding is unsound: Part K opens no gate and the diff adds no `inhale`, `assume` or axiom.

**What must change first**
1. **Blocking (evidence still open).** `S/k2/READY` and `S/auditor-report-3.md` did not exist at 06:32Z. For k2 I saw 0 differ for Viper and maps, and its `rejections.txt` equals the base's; its raw texts were still being written. The commit waits for both.
2. **Blocking by item 11's own sentence ("a limit without a carrier blocks the commit"). The "cannot check" list is not complete:**
   - **An `old` dropped from a class read in a method.** Not on the list, not in the battery. I took `old(..)` off the read in 6 lines (`ensures` and `assert`; `forall_old.c`, `forall_set_one_old.c`, `forall_set_one_old_second_write.c`): all 6 lint clean. The `__wf` state entry does not cover it. Carrier by reading: `negative/forall_set_one_old_second_write.c` (c23 Viper L56 and L90; its `postcondition @ L21` should be lost). Not planted: one Silicon run.
   - **The constant of a class's tie, and the index's constant changed everywhere.** The lint's tests pin both as admitted (`test_lint_viper.py` 21598, 21608). Carriers: self-test `e2c4_two_args_p_p1_false_fail` (named there) and, by reading, `negative/ptr_spec_forall_offset_index_wrong.c`: one run for the second.
   Add the three to item 11 and to the table, and log the runs under deviation 2.
3. **Should fix: false sentences in "As built".**
   - "A `false` that a program writes (three forms) ... rule (5) refuses that text": true of `false && a[i]` only. I ran the lint's functions over edg-backend's probe files: `a[i] && false` is clean in both languages (the `false` is in the consequent); `(i < n && false) && a[i]` is refused in C++20 and clean in C23 (a conversion hides it).
   - "The encoder's count of indexed reads and its walkers must agree, else an internal error": the test sees a total loss only (its own comment in `encode.cpp`; Audit K, note 6).
   - "The private copies are gone": `fq_base_formals` (`lower.cpp` 15958) keeps one. Not key walkers, but also shape tests of their own: `encode.cpp` 28207 and 29062, `check.cpp` 7532 and 12434. Name them.
   - "One parser of a ghost's name behind every rule": `_framing_slot` and `over` in `quantifier_tie_problem` compare name tails. Harmless (a formal's number is unique), but not the parser.
   - "Each fault planted in a test's Viper": three were not planted so. The tie rows were planted in a four-function draft. The loop root was planted in a variant whose text the base lint refuses, never in the landed file. For `forall_sorted_loop_reversed.c` only L81 was planted, which the lint refuses; L81 with L82 lints clean and was not run. Say so. No limit loses its carrier: each has a contract one that was run.
4. **Should fix: the commit message.**
   - "What the lint cannot see is listed in the record": false until 2 is done.
   - "Refuses what it cannot read": a tie over an undeclared ghost is still not judged (`test_lint_viper.py` 21449; Silicon's type check stops it). Write "a trigger or an index it cannot read".
   - "Every address over a binder is a trigger term": add "or, in `f__wf`, the framing slot".
   - "No program is accepted or refused that was not before": the evidence is the corpus and the audit's probes. Write "no program of the corpus".
5. **Note.** `@V0@` should say that k2 has 1,795 rejection cases and no new lint; the commit adds the `ru` twin (1,796) and the lint. Item 11 (2) still says "`computed_loc_problem` reads every argument"; that function is gone (`address_term_problem`).

**Questions**
1. **No soundness content. Settled:** apart from 1 and 2, items 3, 5 and 11 (1), (2), (4), (5) are met by the tree. The four new cases are deviation 5, no stop: no old expectation changed. One gap I closed: no log showed the hardened lint over the five new tests; their 10 files in `S/k2/vpr` give 0 problems.
2. Yes: findings 3 and 4.
3. **No soundness content. Settled here, not the owner's to decide first:** the lint is the second net, and all three changes follow the evidence. The advisor's finding 7 set the terms for a longer list: log it in `internal/questions.md` (it ends at 1976, so 1977, with finding 2's entries) and as a deviation, and move the record's "1972 to 1976". Put the trigger's state into item 11 itself: today only "As built" exempts it, against the blocking sentence. Alternative, asking him first: it delays the commit and changes no verdict.
4. **Fails closed. Yes, four things on the merged tree, before the full check:**
   - **The merged compiler's Viper:** both branches edit `lower.cpp`, and no one has generated from the join. Self-test and regeneration compared with M4.5e1f's `g1` (17,894 files and `g1/st`): expect 0 differ and only our 10 files new. Then the clean lint of `g1` carries over; any other file is linted anew. (k2's regeneration took 1,096 s at 4 jobs.)
   - **The merged lint's three test scripts:** only the merged `lint_viper.py` was run, over corpora. Both sides add tests and mutation classes, and M4.5e1f changes `allowed.txt`.
   - **Conflicts in `check.sh` and `selftest.cpp`:** floors 5691 and 1796, both `define_` calls and includes (108 and 109).
   - **Audit L's question on `loop_framing_runs`, again on the join:** M4.5e1f's lint blanks its `inhale` lines, and the entry run walks over blank lines.
   Merge M4.5e1f's close, not `87a88f54dc` alone: its record 0081, handoff and notes are uncommitted.

**Checked:** the diff of `src`, `lint_viper.py`, `check.sh` and the five tests; record, plan §4 and §8, reports, battery, carriers; W equals l1 in `src`, `tests`, `scripts`; the lint-owner's merged lint equals git's merge. No existing `expect:` line or golden changes; no Claude trailer in the message. Beyond reading, I called the lint's functions on about 80 existing files, nothing written. **Unverified:** Silicon verdicts, suite results, Audit K's runs.
**Needs:** `S/k2/READY`; Audit L's report; the two Silicon runs of finding 2.
