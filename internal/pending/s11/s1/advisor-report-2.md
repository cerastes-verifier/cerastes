# Advisor report 2 (S11 session 1): checkpoints before Commits 1 and 2 (the lint excepted)

**Commit 1: proceed after the changes** (the lint fix re-read, its lint proof redone, the message). **Commit 2: stop,
not ready**: its Silicon set holds six pinned false alarms, five of them never run on b1. 5 questions settled, 1 the
owner's. Nothing found that lets a wrong program verify.
W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11, S = W/build/s11/s1, L = W/src/vir/lower.cpp.

## Findings

1. **Blocking, Commit 2.** `S/lists/vb-prediction-2.txt` has 28 `negative/` programs, six of them `*_false_alarm.c`
   with exact error lists (lines 1, 2, 19, 20, 33, 48; e.g. four `permission @ L39` in `heap_loop_replace_false_alarm.c`).
   Only line 33 ran on b1 (`S/il-analyst-b-report-2.md`, "Proofs"). 19b turns token and value places on in more
   states, which is what those back-edge counts depend on. Plan §1, V-B: a pinned false alarm that verifies is a stop
   (invariant 1). Until the set has run, "no `expect:` line changes" is unproved for Commit 2. Lines 1 and 2 are long
   tier (`timeout:` 1080 and 1320).
2. **Blocking, Commit 2.** §5 has no fallback for Part B ("over in Part B: stop and ask"), and two signs of cost are
   on disk: `negative/heap_loop_null_root_two_nulls_dropped.c` 279.5 s (`S/test-mutator-b-report-2.md`);
   `s11a_beside_array_part` at most 26.9 s on a1, 38.6 s on b1 (`S/edg-backend-report-2.md` B6, il-analyst-b report 2
   "Times"). The 15 changed cases were not timed on a1. The pairs' times come before the commit.
3. **Blocking, Commit 2.** `two_nulls_dropped.c`: a mode over 150 s does not stay in the default tier (the driver's
   300 s; standing answer 285: `tests/long/` with a short twin, or the shrink test-mutator-b proposes; a new file, its
   line registered again before its run). If the measurement shows 19b's cost and not the shape, it is finding 2's
   evidence: bring it back before any shrink.
4. **Blocking, Commit 1 (outside this call, stated for the gate).** After the fix of LA's B1 and its re-read: both lint
   commands over a1's regeneration and self-test with the lint text Commit 1 carries, 0 refused
   (`S/edg-backend-report-2.md` B3 ran text `ad05a864`, two texts ago), the lint's tests, the object cut again.
5. **Should fix, `S/c1/msg`.** (a) "Audits A and LA": LA is blocking today; write it once the re-read passes, as
   "Audit LA (one blocking finding in the lint's new rule, fixed and re-read)". (b) "closed by an argument": add "for
   the shapes tried" (`S/tc-report.md`: a global structure's array part was not run). (c) "the apart conjuncts of a
   unit without the array" leaves out conjunct 4 (another root's range place). (d) Missing: the Memory page loses the
   limit; V-A (38 programs, 30 cases change). The rest is carried: 36 new files and F1 (the object's stat), 24 cases,
   3U to 4U (Audit A N2), no trailer.
6. **Should fix, Commit 2 (invariant 2, the part-against-part site).** No committed pair (Audit B F4;
   `S/test-mutator-b-report-1.md` "Corrections"). Commit `S/audit-b/p/w4.c`'s "two roots, one block" function as a
   twin and a `c4` control as its positive (4 runs, new tests once); at the least "As built" says text only.
7. **Should fix, Commit 2.** `internal/encoding.md` has nothing for 19b (`git diff refs/tmp/s11-s1-c1 -- internal doc`
   is empty); line 676 still gives the null test to the range place's guard only.
8. **Note.** Commit R2 was filed with no advisor read. Read now: it agrees with T-B row 3 and question 756. Its "home
   M8" for the receiver residual changes in "As built" if the owner answers otherwise.
9. **Note (split point).** If Commit 1 is not in by 03:48Z, Part B is session 2's, and it exists only in the working
   tree, `S/` and `refs/tmp/`, which the close removes or git ignores. Copy `S/il-analyst-b/partb.patch`,
   `selftest_cases76.inc`, the 21 tests and the lint diff to `internal/pending/s11/s1/` and name them in the handoff.
10. **Note.** No binary was built from Commit 1's exact tree: a1 has the unformatted `selftest_cases75.inc` (sha256
   differs; token-identical by `S/il-analyst-b/tokens.py` and Audit B). `scripts/test_run_tests.py` has not run whole
   with the 57 new files (WiringCheckTests only); if a pin there counts files, the one full check finds it.
11. **Note.** `tests/memory/heap_array_loop_struct_member_ptr.c:4` still calls the `_unit` file "the pin" (a comment).
   The handoff names the re-cut list (52, three outside the planning's 134) and its rule for other sessions' merges.

## Questions

1. **No soundness content. Settled: not a stop.** The count is a text pin on V-A's kind-1 row, not an `expect:` line
   of `tests/` and not a golden. *Why:* `fail_only(category, loc, count, index)` (`src/viper/selftest.cpp:122-129`):
   the failing index 0, the category, the position and the message are unchanged; the fourth row is the cell place's
   back-edge row, which V-A pre-approves with the 30 cases' maps (plan §1); `internal/notes/standing.md:105` says
   these pins break on a row change, not a verdict; Audit A N2 reproduced both maps and Silicon's two errors.
   *Alternative:* a stop asks the owner about a consequence of the Flip he approved. *Agrees:* yes; but "test
   mechanics" is the advisor's before it is accepted, not after. It stays in the status entry and the message.
2. **Fails closed. Settled: inside the plan.** T-B row 3 names the site (plan line 229, `28268`), question 756 put it
   to the owner's review, two correct programs were constructed (`S/il-analyst-b-report-1.md`, "The probe"), R2
   preceded the code, and V-B says "a changed file outside it that meets the rule is listed, not a stop" (96 files, 0
   failing). "Beyond 19b" reads against 19b as the table extends it. *Alternative:* a stop for what 756 pre-registered.
   *Agrees:* yes; the count is a listed deviation.
3. **No soundness content. Settled: accept; say it in "As built".** Under `own_root` the place's guard begins with
   the same root's null test (Audit B F5, `e1e2d_loop_owner_member.vpr:147`), so the bare and the tested conjunct are
   equivalent there; V-B's rule itself says "not the place's own root" and the record says "another root O". It is
   no departure from the record. *Alternative:* the test on the own root: text the rule script refuses, no outcome.
   *Agrees:* yes.
4. **Fails closed (a pinned false alarm). The owner's** (new scope, about 200 programs' Viper outside 19b).
   **Recommended to the owner: a short session of its own before M4.8** (the slot S11's planned second session leaves
   if Commit 2 lands in session 1), built as Part B was: the same premise (read at T-B and Audit B), a rule script,
   the changed programs on the box, one audit, the lint's admission and its read. *Why:* twice the owner made a flat
   row before M4.8 for a loop false alarm on plain C (`plan.md:218-219`), and 751 was "Take all three"; question 499
   ("we are deferring too much to M4.8", `plan.md:224`) speaks against M4.8; M8 leaves the page's own idiom
   `p == NULL || ...` (`memory.adoc:209`) failing in a loop beside another pointer, a parameter too (Audit A N6).
   **If unanswered after 15 minutes:** nothing is built, the pin and the record's "home M8" stand, the question
   stays in handoff §8 with this recommendation. *Agrees:* pinned and asked at the close, yes; M8 only as what stands
   unanswered, not as the recommendation.
5. **No soundness content; invariant 1 and §5. Settled: no, Commit 2 waits** (findings 1 to 3). *The option the brief
   does not list:* the set may run here, one run at a time in edg-backend-b's share, as Part A's 106 comparisons did
   (`S/edg-backend-report-2.md` B6); §5 asks for one machine and the same jobs, not the box. A listed deviation from
   §0's "more than 40 runs go to the box". Either machine settles it; take the earlier. Order: the negatives on b1
   first, the false alarms before the rest, then the pairs for §5. Before the full check in every case. *Agrees:* yes.
6. **No soundness content. Settled: yes, one sentence, in Commit 2 with the pin**, in the page's form for a known
   limit (`memory.adoc:625`, `:1361`), naming no milestone while question 4 is open. A workaround is named only if a
   committed positive shows it: `heap_loop_null_root_receiver_nonnull.c` shows "not null at the loop"; "declared
   after" needs its own new test (run once, in the budget), not a probe. Then `build_docs.sh` and
   `check_doc_examples.py` once more. *Alternative:* silence on a sibling of the limit the page just dropped.
   *Agrees:* yes, with the test in place of the probe.

## Checked
Read: plan §0 to §8; the state log from Commit R; record 0065 lines 1033-1136 at HEAD; `git show refs/tmp/s11-s1-c1`
(stat, `lower.cpp`, F1, the page, `encoding.md`) and `git diff refs/tmp/s11-s1-c1 -- src scripts/check.sh`; the reports
named in the brief, test-mutator-b report 2, lint-owner-b report 2, Audit LA's head; `S/c1/msg`. Confirmed: Commit 1's
`lower.cpp`, `selftest.cpp`, `selftest_cases47.inc`, `check.sh` equal a1's `SRC.SHA256SUMS`, the working tree equals
b1's; its tests equal the working tree's and none is newer than the 23:35Z proof run; no tracked test or golden
changes but F1; no `inhale`, `assume`, axiom or domain in the lowering's diff. Unverified, from the reports: the
classifiers' and `nulltest_pairs.py`'s results, the time rule's numbers beyond the file's "ok" lines, the audits'
runs, T-B's site list, "about 200 programs" for question 4.

## Needs
- Question 4, before it goes to the owner: the count of programs a receiver null test would change, by a script over
  `S/b1/vpr` (no verifier run); "~200+" stands only in the state log.
- Finding 3: the per-mode times of `two_nulls_dropped.c` on a1 and b1 (the measurement under way).

# Follow-up 2a (02:55Z): Audit LA-r's blocking item; the hour-5.5 gate

**Both settled, none the owner's. My ruling on Commit 1 stands (proceed after the changes); the changes are now S1 to
S3 with their re-read.** Read: `S/auditor-report-LA-r.md`, `S/lint-owner-b-report-3.md`, the state log's tail, record
0067 (context, items 1 to 3, 9, 10, 16), handoff §4, the base lint (`S/base-wt/scripts/lint_viper.py`).

1. **Not unsound (no emitted text is wrong: Audit A); a gap in the suite's backstop, older than S11. Settled: (a).**
   Both forms are outside what Part A owes; LA-r then reads "passed with should-fix", as its own text says.
   - *Why.* (i) T-L's rows speak of the battery's mutants, and the plan lists its classes: all four of Part A's are
     edits of the `!tk` conjunct or of a cell-place row (plan §2, T-L). A whole clause turned into its dummy and a
     lost range arm are edits of text Part A did not add: the range arm is H1's. (ii) Handoff §4: "A lint audit's
     oracle is the base lint"; both mutants pass the base lint, which has no rule over a read chain at all (grep: no
     chain rule in the base file). A briefing does not outrank the handoff. (iii) Record 0067 item 10: a part owes
     the shapes new with it, "older shapes ... go to M4.8's list"; `plan.md:224` gives M4.8 that mutation run, so the
     home is a row that covers the form. (iv) For the 38 programs, V-A's proof (every base line kept, in order,
     inside its new line) shows Part A lost no range arm that existed.
   - *Why the first B1 differed:* it was the part's own arm (the cell arm under `!tk`), in the rule T-L's row 3 had
     demanded after `value-flip-tk` verified a twin.
   - *Alternatives.* (b) is a general rule over every unit's read chains, outside the plan, its premise ("every row
     repeats the clause verbatim") not determined, and by record 0067 items 1 and 3 it needs its family settled
     first (a rule that re-derives rows is R, and "no new R rule is written"): a planned piece of work, not two
     hours inside Commit 1. (c) reopens T-L's row 3 for `value-flip-tk`: not allowed.
   - *Conditions.* (1) **S1's fix is owed, not optional:** its second consequence (the cell arm lost on a
     `decreases` line lints clean and `measure_bad` verifies) is a mutant of the part's own arm. No soundness
     content (a misread measure that descends still proves termination), but T-L's row 3 by its letter. After the
     fix: `measure_bad.decreases_arm_removed.vpr` refused, `measure_ok` and `guard_ok` clean, each as a test; S2's
     nested-loop and `decreases` fixtures; S3. (2) The note in `internal/notes/m4.8.md` states the soundness first,
     names both mutants and both proposed rules, and says "not determined" for the verbatim premise; the mutants and
     `range_bad.c` are copied to `internal/pending/s11/s1/` (`S/` is ignored). (3) The rule's own comment, the
     message and "As built" say what it judges: the cell disjuncts of each occurrence, not the range arm, not a
     clause whose chain is gone. (4) The status entry lists it among the questions settled without the owner, and
     the owner is told at the close. (5) Proof for the new text: rule-only runs over base, a1 and b1 are enough
     beside the full a1 lint now running, if the round-3 re-read confirms the diff stays inside the rule's functions.
   - *Should fix, cheap (record 0067 item 2's remedy is a twin):* `S/audit-la-r/src/range_bad.c` and a true-clause
     partner as a pair of tests (token held, the invariant reads through `r`): Part A's list has this pair only
     where no token is held. In Commit 1 if it costs no gate, else Commit 1m.
   - *Agrees:* yes.
2. **No soundness content. Settled: as recommended, with three conditions.** Commit 2 stays session 1's if Commit 1
   lands by 04:30Z and Commit 2 by 06:00Z; else Part B is session 2's. A listed deviation from §3's "hour 5.5".
   - *Why.* The gate rations the session's hours for a Part B still to be built. Part B is built, frozen, proved
     without Silicon and audited at hour 4.6; what is left (the Silicon set, the admission, Audit LB) is shorter than
     a second session's Merge M, baseline, proofs on the merged tree and second full check, and a patch carried to a
     cold session is one more thing to get wrong. The stop list (§8) does not hold the gate; the owner's rule of
     2026-12-03 leaves session length to the orchestrator at split points.
   - *Conditions.* (1) The two times cut one way only: when one passes, Part B goes to session 2. No gate is
     shortened to meet it: Audit LB clean, the lint 0 refused on b1, every program of the set at its `expect:`
     lines, §5's pairs. (2) A compaction of the orchestrator's context before Commit 2 sends Part B to session 2 at
     once (§3, "Never start a part after a compaction"). (3) Commit 1 waits for nothing of Part B: S1 to S3 first,
     the admission after, cut apart; and the full check does not start on Commit 1 while Commit 2 is still expected.
   - *Alternative:* the letter: a second session and a second three-hour check for work already proved.
   - *Agrees:* yes.

**Unverified, from the reports:** LA-r's six Silicon runs and its battery counts; that S1's refusals are the only
correct text the new part refuses; the 356 mutants. **Needs:** nothing.
