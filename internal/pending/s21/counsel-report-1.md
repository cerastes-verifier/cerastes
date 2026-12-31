# Counsel report 1, S21 session 1: checkpoint before Commit 1, and Q2 to Q4

**Checkpoint: proceed after the changes** (one blocking item, the re-read; two text fixes). Questions: 3 answered (Q2, Q3, Q4), 1 new item sent back (finding 5, for Commit 1L; it does not hold Commit 1).
W, S as in the brief. C = S/c1src. I ran no build, test or verifier; I ran unlive.py once as a comparison (finding 2).

## Q1. Commit 1
Soundness: no wrong program is let through by the sources I read. The staged src diff only adds `emit_marked_row` assertions of rows the unchanged invariant demands anyway; no `inhale`, `assume` or axiom. No existing file under tests/ is modified, so no `expect:` line and no golden changes.
Ruling: land 1, then 1L, once 1, 3 and 4 below are done. `.claude/agents/orchestrator.md:225-230` says the tool's commit does not wait for the lint.

1. **Blocking.** S/auditor-report-3.md does not exist yet (looked again at the end; S/auditor-III has seven programs, no verdict). Audit I passed c1; c2 changed the liveness row afterwards. No commit until the re-read passes with nothing blocking.
2. Note, now closed. The plan's proof (§2, §7) includes the self-test files. For c2 only the corpus was recorded (S/il-analyst-G3/unlive.txt). I ran `unlive.py S/c2-regen/st S/base/st`: 6216 compared, 6208 identical, 8 restored, 0 failed, 11 only in new (the `loopshare_*` cases). Log it. S/c2/rejections.txt equals the base's byte for byte.
3. **Should fix, before the commit.** memory.adoc (C, "A loop that touches memory after such a call is reported ... whatever memory it touches") claims too much for E21 alone, and it replaces a sentence that did name exit 3. S/auditor-I/table.txt:159: `f04_heap_two_watch_inside.c` on g2a ends in exit 3; Audit I issue 2 is not cured, and E4's shape (a pointer local into a literal or `const` array, in a program with a heap call) is exit 3 with or without a keep. Drop "whatever memory it touches" and say that a program that also uses the heap and reads the object through a pointer local can still end without a verdict (exit status 3). Rebuild the docs.
4. **Should fix, in Commit 1 or as a documents commit beside it.** Record 0087 item 5 no longer says what is built: "its liveness row, as at a call; for a literal the three rows that a `return` checks" is the `perm` comparison; c2 asserts `acc(lvloc(B).lv, share)` because of the two-group case (encoding.md is right). Item 5 also gives E4 as decided: add "held, question 2304". The commit message must say that E4 is not in it.
5. **Sent back, for Commit 1L, not for Commit 1.** The re-emitted fixture snap_mb_range_lit_consume.vpr changes two existing `// expect:` header lines (L170 and L171 become L188 and L189). Kind and reason are the same, they are emitter output, and the text change is within §5's rule for Part 1. But invariant 1 and the plan's stop name `expect:` lines without exception, and I found no earlier commit that changed such a line in scripts/testdata. I may not waive it. Put it to the owner as one more line of 2304, recommended yes; until then 1L's fixture waits, and with it the lint that demands the rows.
6. The brief's reason about red self-tests is wrong, in your favour: between 1 and 1L the committed lint reads the committed fixture, and nothing compares it with a fresh emission (test_lint_viper.py:40138, test_lint_mutate.py:1877), so those suites do not turn red. The three red tests come from the NEW lint with the OLD fixture. What is red between the two commits is lint_viper.py over the newly emitted Viper (G saw 57 findings), which only the joint check runs.
7. Notes, owed later, none before Commit 1: the mutation lane over the new must-fail tests (after the audits); `unlive.py` with its test, and Audit I's report, into internal/pending/s21/ (§2; only the advisor's report is there); "From S21" in m8.md (audit issue 2 and notes 3, 4, 6; the right programs in `main`); `run_contracts.py` level 2 does not build 6 of 8 where §7 says "clean" (known: internal/notes/m4.8.md:601), listed as a deviation; lint-owner-2's report still has the placeholders CORPUS_RESULT and HELD_RESULT, so 1L is not ready.

## Q2. Holding E4 (2304)
Soundness: no soundness content; E4 fails closed today (exit 3).
Ruling: settled, **hold is right**; the change itself is the owner's.
Why: the case text states the thing that changes ("its snapshots are the plain `perm(..)`", selftest_cases72.inc:521-534, with `has`/`lacks` on it). Handoff §4 pre-approves exactly the pins a plan lists. The same plan's §4 (S20) lists its self-test cases as flips by name; §5 lists three pins and no case. "Existing Viper that changes, by rule" is about emitted text, not about assertions. 1532, 1980, 1984 and 1985 each went to the owner for this kind.
Alternative (b), reading §5 as cover: it would settle an invariant 1 matter by interpretation. Do not.
Two things to do:
- I found no sign that 2304 has been asked: the state log records no push and no text to him, and it is not in handoff §8. Ask now. Name everything: `mb_beside_heap_lit`, `mb_beside_heap_ro`, their two `_vacuity` variants, the two lint assertions, fixture snap_mb_beside_heap_ro, and finding 5.
- Tell him that 2304's own option (b) (E4 only for a pointer local that may hold the object's address) needs no expectation change; handoff §4 says "design so that none has to". It costs a may-hold analysis, and a miss stays exit 3.

## Q3. 2303, 2305, 2306
None is unsound and none is the owner's to decide first; all three stay listed for his review. Audit O (running) must pass before Commit 2.

- **2303, root local: fails closed; settled, keep.** The advisor ruled the same (Q6). Counting more writes only takes entry values away; the live places rest on two conjuncts that Silicon proves (wblock_invariants, `lob == on` and `lob ==> p == lpb`). Word it exactly: it also makes a refused right program verify (`v = NULL` under `v->b`), so it is a small widening, with its pair (owning_field_loop_owner_nulled and _leak). Unmeasured: a loop that verifies today and now loses values, `t = v; v = NULL; v = t;` with a member read after the loop; the same for a store of an earlier pointer type of the path, which today's test does not count. The corpus shows none. If a probe flips, it is a §2 stop and comes back.
- **2305, order: fails closed; settled, keep.** The order decides only what is held where a cell is read; a wrong order gives a refusal or exit 3. `wblock_dependent` in S/p2src does what the amended record says, and the wider text changed two must-not-differ programs (O2 report). Alternative: the record's first text, a §2 stop.
- **2306, places only where read: fails closed; settled, with one gap to test.** `reads_family` walks the expression tree (`a`, `b`, `c`, `args`) and counts only `Deref` nodes. An invariant, measure or condition that reads the cell inside a `pure` function or a predicate (`inv(sum(a.b) == 0)`) has no such node, so the site gets no places, though the record says "reads a cell of its block". The base has no places there either, so it is no regression and cannot verify a wrong program, but the outcome may be exit 3 and not a mapped error. No `owning_field_loop_*` test uses a pure function. Probe it; then either count a call whose contract reads a cell of the family, or say so in the record and pin it for M8.

## Q4. The three flips
Soundness: no wrong program involved; the three programs are right.
Ruling: settled, **they follow the plan's rule**, on condition of the final harness run. The flips are §5's three. The bodies are the pins' byte for byte outside the comment lines (compared). Each verified in both listed modes (S/il-analyst-O2/res3: 45.0/45.1 s, 17.9/17.6 s, 13.6/13.5 s), so the long one may move to the default tier (limit 120 s). Must-fail twins: cell_write has three, null_owner has chain_nulled_double_free_mid, struct_copy_int has struct_copy_int_read.
For Commit 2:
- Name the three deletions in the message; stage them in that commit only.
- Point to the new names in record 0056 (:184, :186) and in internal/notes/m4.8.md (:173, :174, :183).
- List the two new right-program pins (given_read_false_alarm, owner_replaced_nonnull_false_alarm) in m8.md: the record says they are there, p2 does not touch the file.
- lower.cpp: `leaves_by_goto` was put between `read_guarded_split` and that function's comment; move it.

## Checked
In the sources: the staged diff of C and that it is c2 plus two tests; record 0087 in both states; plan §2, §4 flips, §5, §7; handoff §4; questions 1532, 1980, 1984 to 1986, 2205, 2207; Audit I, G2, G3, O2, lint-owner-2 and advisor reports; Part 2's lower.cpp diff; harness log (124 passed); the refusal files; the pins against the flips.
From the brief or the state log, unverified: format, headers, docs and run_contracts results (S/orch/docs.log holds one line); that S/frozen/c2 was built from c2's src; that the 11 existing tests are all that differ by name. I did not read the 27 new tests one by one (six read), nor audit Part 2: that is Audit O's.

## Needs
- S/auditor-report-3.md (blocking).
- Two probes for Audit O while it runs, on frozen/p2 and the base, C23: the saved and restored root local (2303); an invariant that reads a written site's cell through a `pure` function (2306).
