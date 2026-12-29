# counsel, call 2 (M4.5e3 session 5, before the close): PROCEED AFTER THE CHANGES (5 questions answered, none sent back)
No wrong program that verifies was found in the sources. H = internal/handoff.md, T = internal/status.md (working tree, 00:05Z).

## Blocking
1. (Q4) H section 3 does not name `m4.5e3-texts`; only section 1 line 34, section 2 steps 9 and 12 and section 7 do. Your log (00:01Z) says that S15 agreed it goes to M4.5e1f's session 2. Put it into H's M4.5e1f paragraph (line 72) as part of Step 0,
   and as the first line of section 3: "Whichever session runs the next full check first merges `m4.5e3-texts`: `git merge m4.5e3-texts`; then the build, the self-test (one changed expectation, selftest_cases37.inc), and the refusal
   texts against `internal/pending/m4.5e3/s5/t-f-commit8.md` (19 texts in 12 files; that file is on the branch only)." A trial merge onto c33f817a17 (S15's tree without Commit 7) is clean.
2. (Q3) The acceptance item "no text names Part F" is met on that branch only, not in what `main` will get. Say so in T's title or Outcome and in H section 7: "one item is met on the branch `m4.5e3-texts` only and is owed to the next full check".
   Closing the row with that item named is fine.
3. (Q3) Still open by design: @CHECK@, the cleanup (one line per machine, clang4 and the old computer included, "not used" if so), the other placeholders. No close-out commit before the check's last line is read.

## Should fix: facts
4. T line 27, "it was ready two minutes after the joined tree was cut": false by git. 0fd04d3a03 is 23:56:09Z, the joined tree b6ab059196 is 23:56:14Z. Write: "the joined tree took Commit 7 alone; S15's check did not wait for the second commit".
5. T line 33 (6), "Eleven agent instances": the log has sixteen Sonnet instances (edg-backend 3, il-analyst-l 2, il-analyst-v 2, test-mutator 6, lint-owner 3), beside four auditors and `counsel`.
6. The lane of Commit 7: mutator-lane2 report 2 has 644 records (181 + 92 + 258 + 18 + 43 + 52); your log says 603. Take the report's number for @LANE@, and say: c23 only; 12 kinds of row that the lint lets drop, 10 of them backed by
   another row by reading, not by a run; one with nothing behind it in these files (a subtraction's `overflow` in a contract).
7. T line 31, session 4's lanes "done (853 mutants, no hole)": true of what ran. Add: c23 only; 252 mutants that the lint refuses were not run (mutator-lane report 2, "Not run"). The same in internal/notes/m4.5e3.md.
8. T line 30: "38,684 Viper files with their maps" counts both (S/asm/verdict.txt lists .vpr and .map): 19,342 programs, each with its map. Commit 7's message and record 0082 have the same words; correct the record.
9. T line 29: `counsel` twice, not once.
10. H line 211, "Of session 4: `const` arrays ... are refused": too wide. Audit P S4: a `const` local array is accepted in a `check` and an invariant. Write "`const` arrays with static storage".
11. H line 211, "Of session 5 (on the page)": the last item (exit 3 beside the right `permission` for an unheld `*n` behind a range) is on no page that I found, only in m4.8.md. Move "(on the page)" to the items it is true of.
12. H section 2 step 12 tests the wrong commit: `fae29c0296` can be in `main` while the closing documents are not. Test the tip: `merge-base --is-ancestor m4.5e3 main`. Two registered worktrees lie inside this one (build/m4.5e3/s3/o2-wt, s4/m3-wt):
    remove them first, or add `git worktree prune`.
13. H line 29 and step 5 are out of date (15:00 New York): "session 4 is closed". M4.5e1f's session 2 has a live session waiting, and S15 has a session 6 after it (S15's log, 22:37Z). If S15's text will replace them, say so.

## Should fix: missing
14. T: record 0082 item 8 was reworded after Audit C (SF1): an index that itself reads memory (`a[a[0]]`) is accepted in a `check` and a loop, where the sentence of that afternoon (27a4e52605) said "holds no load". It was audited and has a pair of tests, but it was settled
    without the owner and stands neither in T nor in internal/questions.md. Log it (1988) and list it in H step 7.
15. T "Not run" or a line of its own: what Audit C did not cover: recursion, a library call that writes the count (`memcpy`), a function with such a contract converted to a function pointer, a quantifier in a predicate. And the VIR refusals were not in its reach
    (closed by il-analyst-v3's two cases).
16. m8.md line 178, "which declarations are emitted was not determined": the sources determine it. A contract is read at the first call or definition; one that names `owns_block` or `zeroed`, or carries a marker, is read in any case (encode.cpp:8131, records 0042 lines 113 to 115, 0052 lines 129 to 130).

## Q2. Open and unsound, not said? None found
- Audit C note 3 and Audit P N7 (contracts of an uncalled function without a body, and of an unused function type): not unsound; record 0052 says "it cannot reach a proof". But "each fails closed" (T line 38) and "all fail closed" (m8.md's title) are the wrong words: the file prints "verified"
  over an ill-formed contract. Write "not reported; no verdict rests on it", and add one line to H section 5, beside the `CERASTES_CHECK` in an unapplied `pure` body (line 185), which is the same kind. A sentence on the page: M4.8.
- Audit C note 4: a wrong line in a diagnostic, no soundness content. Audit P S5: exit 3, fails closed, on the page (memory.adoc 1415 to 1418) and in H.
- The new limit of the lint (the arithmetic of a `check`'s local) stands in record 0082 line 372 with its carrier in line 577: done.

## The draft test for `m4.5e3-texts` (your log, 00:02Z)
Fails closed. Land it as a second commit on 0fd04d3a03, never by amending: the status entry, the handoff and S15's log cite that hash. Then "one commit, texts only" is false in H line 34 and T line 27: name both commits. It needs a positive neighbour (invariant 2), a run in both modes and `--check-headers`.

## Q3, budgets
T's entry is 18 long lines, H 231 lines: within the limits. plan.md's row is out of the table and in done.md. The plan's `merge --ff-only m4.5e3` is replaced by S15's merge: say in H section 1 how the closing commit reaches `main`. The end-to-end commands ran (log, 23:58Z, 23:59Z); the last one's result is in T.

## Q5. Sentences to rewrite
- T 29, "three holes of the net under our own output, closed and read again": "the lint, which checks the Viper that cerastes writes, let three kinds of planted fault through; each is closed, and a second auditor read the repair".
- T 32, "Of committed tests F-4 alone, as approved: two pins are gone": "Two committed tests changed, as you approved with the plan (its flip F-4): both expected a refusal; their programs are accepted now and report `permission` and `check`".
- T 33 (7), "while the last fixtures of table T-S still ran": "before the last hand-written Viper experiments of the plan had finished".
- T 33 (9): "The plan asks that the lint refuse a kept file after one ghost's name is changed by hand. It does at 32 of 57 places; ...".
- T 34, "One limit on my list had no test behind it": "One entry in record 0082's list of what the lint cannot see had no test; it has one now (`forall_argument_reads_two_counts_wrong.c`)".
- T 26, "whose parameter is no pointer": "whose parameter is not a pointer".
- H 34, "Where S15's session keeps a `const` member's array refused as the argument, a `const` member is a count like any other": "An array that is a `const` member is still refused as the quantifier's array; a `const` integer member may be its count, unless the object is `static const`".

## Checked
Read: the diffs of the six documents, the state log to 00:02Z, Audits C, CL, CLR, P, counsel 1, the reports of edg-backend-3, lint-owner3, mutator-tests3, mutator-lane 2, mutator-lane2 1 and 2, S/asm/verdict.txt, both commits, the plan's sections 4 to 8, the pages' changed passages, S15's log. Confirmed: 26 tests and four examples; 23 files
`forall_argument_reads_*`; two tests deleted and no `expect:` line of a kept test changed in Commit 7; Commit 7 is in b6ab059196; Audit P's eight corrections stand in the pages that I read. Taken from the reports: every run, and the comparison of 0fd04d3a03 (S/c8/verdict.txt is no longer on disk).
## Needs
The joint check's last line and commit; the cleanup's report. Copy S/asm/verdict.txt into internal/pending/m4.5e3/s5/ before the cleanup: it is the proof the status entry cites.
