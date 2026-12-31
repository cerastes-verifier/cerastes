# Counsel (Opus), S20 session 2, report 1: before Commit 3 and Commit 3L (read 15:34Z)

**Commit 3: proceed after the changes 1 to 3 (text only). Commit 3L: proceed when both suites have ended with no failed class. No blocking soundness finding; no stop rule met; nothing for the owner.**

## (1), (2) Findings
1. **Should fix, before Commit 3. "A block of another type does not disturb it" is false for a block of a structure.** `internal/decisions/0085-what-a-loop-keeps.md:65`, `internal/notes/m8.md:1295`. The block site of a call records every leaf type of the block with no target (`src/vir/lower.cpp:33172` and the loop below it: `w.field(cell_suffix(...))`), so `free(n)` of a `struct node { int k; .. }` reaches every `int` and ends the rule [read in the code, not run]. Only a block without a cell of the member's type leaves it alone (`long` was run). Write "a block that holds a value of the leaf's type (of that type, or of a structure with such a member)". Page, `memory.adoc:2785`: the same words in the `free(q)` bracket; a list node freed in the loop is what a user will meet.
2. **Should fix, before Commit 3. `internal/encoding.md:1517` does not have the cap** (question 2267): as written, every leaf at one growing index gets the row. One sentence: more than `loop_below_leaf_cap` (3) stored leaves of one Viper field, no ghost and no row for that field.
3. **Should fix, before Commit 3. Commit message:** "20,007 of the base's 20,011 texts". The base has 20,013 `.vpr` files; 20,011 are left without the retired pin's two. Say "of the 20,011 texts that both trees have". The rest of the message agrees with the sources.
4. **Should fix, before the close. Two new false-alarm pins have no line in `m8.md`:** `loop_below_two_indexes_false_alarm.c`, and the cap's `loop_below_four_members_false_alarm.c` with its range form. `m8.md:1291` is the list ("What a loop still forgets though nothing wrote it"); it names neither.
5. **Should fix, with 1. The page names what ends the rule, not the way out.** The cap and the start are stated and right; that a loop from 0 keeps nothing follows from "before its start". Missing: in those cases state the value in the invariant (`v[0].x == 0`), as the next example of the section does for `havoc`. If you print it as an example it needs its test; as a sentence it does not.
6. **Note.** No test of item 6 has a global array in `main`; record and page both promise it (tests: local arrays, and `owns(ga)` in a helper). Same branch as a local (`ArrayPlace`, `at.global`). One pair would pin it.
7. **Note.** Record 0085 "Tests", item 6 (line 44) does not name the cap's tests or the range form. `questions.md:5034` still says "2266. OPEN": add "settled below".
8. **Note.** The time sentence of "As built" agrees with `time.md`. It rests on e1; for loops within the cap e1's and e2's texts are the same (auditor 3), so it carries over. Session 1's single round of the nest (128 and 178 s) says the opposite of the three paired rounds; the later ones are the better evidence.

After 1, 2 and 5: `build_docs.sh` and `check_doc_examples.py` once more. No tool, test or proof run is made stale by them.

## What the rules ask, checked
- Audits: D (whole rule), 2266, 2267, DL: all pass; D's and auditor 3's missing tests exist; DL's should-fix is in the lint (`c5l`'s `scripts/` = `l2`).
- `src/` of c5 = e2, the source that was proved. All steps rc 0; `vpr.fail` empty; `st.fail` holds the approved flip alone; refusals 11,141 lines on both sides.
- One old `expect:` line goes (the pin's `error check @ L24`, a flip of the plan); no golden file; no `inhale`, `assume` or axiom added in `src/`; no Claude trailer in the message (keep it so).
- Lane: the 18 failures are in seven new files (the brief and the state log say six; `loop_below_three_members_wrong.c` is the seventh, `rt2-c4.log:221`), all seven repaired, 26 passed, range pair 12 passed; the two changed corpus programs and the page example passed on the lane.
- 3L: 301 of 343 classes done, all rc 0, at 15:35Z. Read `lintsuites.sh`'s last lines ("done 343, failed: 0") before the commit. I found no message for 3L.

## (3) Open at the row's close
- **Mutation run** (plan §7; notes item 5): 5 of 55 hand mutants had a result, all killed. Each new row killed by a named test, or listed with its reason. It does not hold Commit 3.
- **Plan §8, "Each row":** met but for the mutation result and 3L; the full check is recorded as owed (branch, last code commit). **"End to end. S20":** `struct_array_loop_cell_store.c`, its `_wrong` twin and `loop_static_struct_array.c` (box_out) are in the tree and their Viper is the base's byte for byte, so session 1's verdicts carry; say that in the status entry, or run the three.
- **Notes item 5:** done: "As built", the page, the owner_beside line, the pointers in 0043, 0044, 0059, 0063, 0064. The modular-type line stands from session 1. Left: the mutation run and finding 4.
- **Documents:** status entry (2 sessions of 2 (3); no Fable call this session; deviations: 2266 by default, 2267 by the owner, the first base timing round discarded, the guessed clock times); handoff: S20's passage and its line in §1, 2266 out of §8, "used up to 2267"; `owner-review.md`: 2266; `plan.md` row 15; `notes/s20.md` still says that Part 3 is not in the tree.
- **For the join:** the lint's functions outside S20's column, with 3L's (`read_trigger_row`, `below_ghost_problems`, `lint_quantified_rows`); the inverse tool `unkeep.py` with the range form.
- **Cleanup, per machine:** container and lane `cerastes-s20` on clang4, the watchdog, the `*-wt` checkouts, `refs/tmp/s20-*` (not s19's or s21's).

## Checked / taken
Read: plan §2, §4, §7, §8; notes; record 0085; the whole diff of `lower.cpp`, page, documents, tests and lint; the four audit reports; logs and `e2/cmp`. Taken from reports, not re-derived: the audits' probe results, the times, the native runs. Nothing was run but reading commands.

## Needs
Nothing for Commit 3. For 3L: the suites' last lines. For the close: the mutation table.
