# counsel, call 4 of M4.8 session 2: before the close

**Proceed after the changes.** No soundness finding: none of the 6 "verified" tests in G and H is a wrong program. Four must-fix items, all in test headers or documents. No `expect:` line of an older test, no golden file and no `src/` file changed since `ae00c4b00f`.
This is the review of the state at `9d41cdf0d1`. The night's results and their commit are not covered.

## Must fix before the close
1. **`tests/memory/negative/heap_struct_array_member_moved_read_wrong.c` is a right program with a header that says it is wrong** (lines 4, 32-39). Four iterations move `q` p, r, p, r, p. So `x = p->v[0] = 2`, and the `ensures` holds. The error comes only from the weak invariant (`q == p || q == r`), not from the value read.
   Fix: three iterations (`i <= 3`, `3 - i`, `i < 3`). `q` then ends at `r`, the result is 3, and the header is true. By reading, the `expect:` line stays (`postcondition @ L39`). One run of this file in both modes. If you leave the loop alone, the header must say "the invariant does not exclude".
2. **Two false alarms are pinned as if they were right rejections:** `owning_field_global_main_alias_store_leak_wrong.c` (line 4) and `owning_field_global_pointer_main_alias_leak_wrong.c` (line 4). When `main` ends, the owning static member `g.data` holds the start of the block. The same store by name verifies (`owning_field_global_main.c`), and `memory.adoc`, "The end of `main`", says an owner with static storage may keep its block. "`g` does not own it" is the tool's ghost, not C.
   The older sibling says it honestly (`heap_array_alias_global_main_leak.c`: the alias store does not update the held ghost). Add "PIN OF A FALSE ALARM: the program is right; fails closed (0054 item 5, 0055 item 4)" and the way out (store by name). They remain good tests of the guard. Comment text only; keep the line count. I found no M8 entry for this form in `m8.md`; add a line.
3. **The published list does not exist.** `internal/pending/m4.8/mutation/` is not there, but `s10.md` (last section) and record 0067 item 20 point to it. `units.tsv`, `open.txt` and `forms.tsv`, on which 2348's number rests, are only in `build/m4.8/s2/lane-m/` (ignored by git; `s22.md` cites `forms.tsv` without a path). So are `v/owed.md`, `v2/fa.owed.md`, `v2/surv.owed.md` and `v2/wa.owed.md`, the only full lists of the owed groups.
   Copy them in with a line "state at 65,555 of 95,825, open", or say in both places that the last session writes them. The copy is safer: cleanup would lose them.
4. **The debt of this session's own tests is understated, and the record says it cannot exist.** Record 0067 item 20, as you amended it, says a new part's debt "still closes before that part's commit". F, G and H were committed with debt open. The status entry says nothing of it, and `m4.8-s2.md` section 1 (last bullet) lists only 14 + 6. Missing there:
   - F's 9 new groups (V report 1) and one more in G's `surv` run (V report 2): reasons by reading only;
   - H's 10 must-fail files: `viper_mutate.py` was not run on them (V report 3, "Not run"; plan section 7 asks for it). Only the hand mutants were.
   Put both in the note, and one line in the status entry's deviations. It is owed, not waived.

## Should fix
5. **`questions.md`, 2348: "at four fifths of phase 1" is wrong.** 65,555 of 95,825 is 68 %, about two thirds. (Status and `s22.md` give the raw numbers correctly.)
6. **`plan.md` line 138 still says "1 used"** and describes session 2 as to come. It is 2 used.
7. **`handoff.md` section 1, "Git", your line:** `m4.8` is still "the planning of M4.8, documents only". It now holds `efde8c268a`, `692dcdc525`, `3ec5331046`, `e9bda2bc15` and the tests.
8. **`m4.8-s2.md` section 1, "Read with the run ... are read (`-report-5.md`)".** Report 5 covers three entries (439 (b), read chain, `offset_of`). Question 1116, the `break` of an array of structures, record 0038's four lines and the T5 programs are in `s2/mutation-tools/method.md` section 5, at 58,829 mutants. Name both files. T5 had 4 programs not yet run and 1116 had 596 mutants to come: say "to be read again at phase 1's end".
9. **Who does the rest of the run?** The note's "When phase 1 has ended: fetch, renew, peel" names nobody; status says the results are S22's; plan step 4 has the last session publish the state. Write one line: the last session (or tonight's commit) fetches and publishes; the peel is S22's, or yours if it runs before the close.
10. **Three hints were dropped from `m4.8-s2.md` in the rewrite and stand nowhere else in it:** `base_differs.txt`, `failed_tests.txt` and `not_measured.txt` are read by hand; the 12 tests without a mutant (`s1/test-mutator-M-report-1.md`); what is unfinished is listed as not measured. Put them in `s22.md`.
11. **Your readings of 2348 are not in `owner-review.md`.** Its first entry covers 2347 only. Add: the four reasons stay; the rows' own new debt still closes with M4.8; phase 2 still runs.
12. **Status, "The mutation run (173,794 mutants; it drops or weakens one check at a time ...)".** 66,873 of those make a check stronger, and 11,096 are `tests/long`, which is not run whole. Phase 1 is 95,825.

## Notes
13. Status gives "11 of 28" and, under Surprises, "11 of 30". Both are right (before and after the literal fold); say so once.
14. Status, "for 11 Silicon refuses the program all the same": add "one program and one form each, one debatable" (M report 6b).
15. `s22.md` does not mention phase 2 or the function-pointer form (about 175 open units), the two points the owner left unanswered. The state log contradicts itself on phase 2 (17:55 "not run here", 17:57 "runs"); `questions.md` has the second, which is right.
16. Handoff section 8 says "None is open". Once stage 2 has run, the word on `--exhaleMode=2` is an open owner question, because adopting it changes two `expect:` headers. It belongs there, in full, in the night's commit.
17. Handoff section 2 step 6 still gives "M4.8 session 1" as the first message for `m4.8`. The line for the last session is there and right.

## The questions
**1. The 21 programs.** The 6 positives are right programs. Of the 15 must-fail files:
- 11 are wrong programs (or a wrong annotation) reported for the reason in the header. For H's ten, the hand mutant loses the error in both modes (V report 3), so the `Pins:` lines are shown, not only read.
- `heap_struct_array_member_moved_read_false_alarm.c` is named well: "PIN OF A FALSE ALARM", both programs right, a way out.
- Items 1 and 2 above are the other three.
- The two `past_end` tests are strict rather than wrong at run time, and their headers give the rule (0059 item 10). Fine.

**2. 2348: applied faithfully** in record 0067 item 20, the three places of the plan, `plan.md` (acceptance and the S22 paragraph), `s22.md` and `s10.md`. Your three readings:
- *The four reasons stay:* supported. (a) was put to him as today's rule, and its size (four to ten sessions) was computed on the 590 left after the hidden ones are explained.
- *The rows' own debt closes with M4.8:* the stricter reading, right. His words release the corpus list only. Item 4 is where practice differs from it.
- *Phase 2 still runs:* right, since he did not answer; it covers nothing and blocks nothing.
None has soundness content; all three belong in his review list (item 11).

**3. Cold read.** The last session can start from these texts once 3, 4, 8 and 9 are mended. The join section is good. Claims without a source: "four fifths" (5) and the pointer in 8. The test counts, 1,735, 408, 144, 16,805 (16,791 + 14), 1,099, 590 and the commit hashes agree with the reports.

**4. Section 6, neither done nor listed as not done:** the published survivor list (3); `viper_mutate.py` over H's tests and F's 9 groups (4); the second reading of 1116 and T5 at phase 1's end (8). Listed properly: lane F stage 2, `mutate.py` over doc examples and masks, `tests/memory`, `tests/long`, 2343's class, F18 (iv-a), the lint-held pair.

## Checked
- Read: both commits' diffs, all 21 programs and the five older partners; D2 and D3; V reports 1 to 3, M reports 4, 5, 6 and 6b, counsel report 3, `method.md`; `fa.owed.md`, `wa.owed.md`; record 0067 items 2 to 20, 0054 item 5, 0055 item 4; plan sections 6 to 8.
- By command: every new `expect:` line stands on the marked line or the right `return`; every `twin:` exists; `git diff ae00c4b00f..HEAD` removes no `expect:` line and modifies no older test or page; `s22.md`'s "1 to 6 rows" agrees with the pilot's table (report 6's "2 to 7" counts the row itself).
- From reports, unverified: that the runs passed, that the lint is clean, the hand mutants' results. I started no prover.

## Needs
- One run of `heap_struct_array_member_moved_read_wrong.c` after item 1, and `run_tests.py --check-headers` after items 1 and 2.
- The night's two results, which this review does not cover.
