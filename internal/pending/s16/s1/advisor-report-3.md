# Advisor report 3 (S16 session 1): the checkpoints before Commits 2, 1 and 3; Q6

**Verdict: Commit 2 proceed. Commit 1 proceed after the changes (two blocking, both in the lint). Commit 3 not yet (three
items open). Q6 settled.** Settled: 2 (Q6; the scope of Commit 1). The owner's: 0 now; Commit 1's finding 2 becomes his if
its rule does not fit the lint round now open.
W = the s16 worktree, S = W/build/s16/s1. Read 20:25Z to 20:42Z. In by then: edg-backend-report-8, lint-owner-report-3,
auditor-report-L. Not in: test-mutator-c-report-4.

## Commit 2 (lane B; refs/tmp/s16-s1-c2 = 597cf2af): proceed
1. note. Nothing must change before it lands. Against the audited snapshot 1947c2a8 the object differs under src, tests,
   doc and scripts in two lines only (the floor 4848; one `Pins:` comment). The only `expect:` change is flip F1 (the body
   unchanged but for the `// <- here` mark; its two twins and the new twin of `_nonnull.c` are there). No `inhale` or
   `assume` added, no lint file in the commit, no trailer. Audit B has no blocking item; its three should-fix items are
   closed (106/51/97 in "As built", the floor, the run of p13rok). The battery (lint-owner report 3) is T-L's second row:
   612 mutants clean, no twin verifies, listed.
2. should fix, in Commit 2m. Pin 19a's cell place as the asking place with the cheap form: variant v4 of test-mutator-b
   report 3 (31 s on b1) and a wrong twin (the false check of the auditor's `p13r`). Audit B's finding 3 says no new test
   has that place asking. The 261 s form stays listed, no test.
3. note. The record's "Cost" sentence points at a line of `internal/notes/m8.md` that the commit does not carry, and
   m8.md 786 to 794 still lists 763 as open under the deleted test's path. Documents only: add both to Commit 2, or do
   them at the close as the plan says.
4. note. B before A is a deviation of order (plan §3, "Landing a lane"): list it. It costs A nothing; A waits for the lint.

## Commit 1 (lane A): proceed after the changes
1. **blocking.** Audit L's finding 1 (`scripts/lint_viper.py` 16771: the guard is compared through `norm_viper`; two
   regrouped negations lint clean and `owning_param_nobody_carried_drop` verifies with each). The fix, its mutants as
   `lint_mutate` classes and `S16CoverGuardTests` cases, both test scripts, and a 30-minute re-read of that diff come
   before the commit that carries the lint. Then the lint with the final text over lane A's 112 and lane B's 295 files
   again (edg-backend report 8, §6).
2. **blocking by T-L's third row; the brief does not raise it.** T-L's battery ran on the first build, so the second
   build's rule (Commit R-A2: the routing under the leaf terms only) never went through it. Its mutant is on disk: the
   first build's own text, with the cell's term in the routing condition
   (`S/il-analyst-a3/vpr-a1new/tests/memory/negative/cover_read_nobody_cell_wrong.c.c23.vpr` line 56, against the same
   file under `S/il-analyst-a3/vpr`). The new lint is clean on it: Audit L's 99-file run (`S/audit-l/full-new.out`, 0
   problems) was over `vpr-a1new`, which holds the first build's Viper, not the second's as that report says. Four
   must-fail tests verify with it (Audit A2, note 3). The text stands in the `ensures` of a method without a body, an
   assumed position (record 0067 item 12), and it is the form question 792 had on `main` for six weeks with the lint
   clean. So: a rule, or a stop. The rule is the `routing` kind of `S/tools/classify_va.py` as a lint check: in a routed
   read `(COND ? <leaf chain> : res.f)`, COND holds only equalities of `res` with the chain's own leaves, each under its
   structure's null test. Build it in the round now open for finding 1; the same re-read covers it. If it does not fit
   that round it is a stop and the owner's (I do not settle a gap in an assumed position by tests alone): push, 15
   minutes, default: Commit 1 lands, the four tests carry it, the rule is session 2's first lint item and a tripwire of
   M4.7's Merge M.
3. should fix, in Commit 1m; a condition of Q6. No must-fail test notices the return rows of the `static` carrier under
   `false`, and those rows are all of V-A (2), the only change to existing programs. Under `cover-false-all`,
   `owning_field_cover_fresh_leak` and `owning_field_static_return_free` report their control's error
   (`S/lint-owner-2/a/sil.log`); `owning_field_cover_caller_free` fails in its caller. Add the pair:
   `owning_cover_body_carried.c` and `_carried_freed.c` with a `static struct box s`, returned on one path, in the
   place of the `owning` parameter.
4. should fix. `check_doc_examples.py --html build/doc` on the assembled tree (report 8, §4: not run with `--html`; lane A
   has a paragraph in `memory.adoc`). Audit L's findings 2 and 3 in the same round if the one re-read covers them, else
   lines in `internal/notes/m4.8.md`. Audit A2's notes: the comment at line 5 of
   `owning_param_nobody_route_member_free.c` (never its `expect:` line), the m8.md lines.
5. note. Both audit rounds answered "pairs of files" by argument, not by a run (Audit A, §2 item 3; A2, "Not checked"),
   though the plan's list has it in bold. The halves ran alone. Say so in the status entry.
6. Clean: no existing test is modified in 18ea37d4 (45 files, 40 new tests); no `inhale`, `assume`, axiom or domain
   added; V-A exact on a2 (report 8); the four lint files in W equal snapshot bbccc90b.

**The scope of Commit 1 (the reader of 0054 item 7).**
- Soundness first: the change closes two unsound forms (z1 of the first build; question 792 on `main`); it opens none.
- Ruling: **settled.** The fix is inside the plan, and a deviation of scope that the status entry lists: "the routed read
  of a covered place (0054 item 7) was changed in lane A although §1 names two sites: an audit's finding, fixed in the
  lane's own file, in the record before code, with pairs of tests, re-read by Audit A2."
- Why: plan §2's heading (the rule texts are "revised only by the tables below and the audits"), §3 ("A fix of any audit:
  a re-read scoped to its diff"), §7 (a wrong program that verifies is a stop only if it "has no fix inside its lane").
  T-A's second row fits by analogy only: T-A itself put this reader in its third row; the auditor found the program.
- The alternative: Audit A's fix (b), a rejection of an output that a cell and a leaf cover can both cover. Fail closed,
  but it rejects the correct z2, r1, r3 and h4.
- Owed beyond the handoff's line: (i) question 792 in `internal/questions.md`, soundness first: unsound on `main` from
  2026-11-09 until the owner merges `s16`, on `m4.6` and `m4.7` until their merges; (ii) in `internal/notes/m4.7.md` and
  the handoff's Merge M list, as acceptance of that merge and not as a note: `by_leaf` is collected after `may_cover`'s
  filter (Audit A, finding 7a), the eleven `cover_read_*` and `*_route*` tests pass, and a must-fail test of M4.7's own
  form exists (a handed-out `static` structure with two leaves beside a cell on a method without a body, with a value
  fact of `*r`: finding 7c says the hole reaches further there). Nothing of the two live sessions is touched now.
- Agrees with the caller's recommendation: yes, with (ii) added.

## Commit 3 (lane C): not yet
Audit C passed and the "As built" text is in W. Three items are open, each blocking:
1. test-mutator-c report 4: the 26 tests on c2 in both modes, with warning #550-D gone from the two `kept_loop_abort`
   files by a change of the body (Audit C, finding 1), and the whole sweep (588 runs; 337 claimed at 20:42Z; the four
   differences logged so far are two of the lane's own C2 keeping tests, exit 3 on the base and an error on c2; no
   negative ends in exit 0). What changes the answer: a must-fail program that verifies on c2 is a stop and the owner's
   at once; a program that verifies on the base and not on c2 means, by 790's one round, that lane C's code is not
   landed (C2 parked, C1's rows at the own amount, the owner asked at the close); any other difference that is no built
   row is treated the same. A sweep of one mode is not "the sweep's table" of §7: Commit 3 waits, and is session 2's
   if the split point comes first.
2. The lint: the base lint refuses four of lane C's files (lint-owner report 3, §3). The first fix loosens a boundary
   of a read-only rule: each fix admits exactly the emitted form, with tests and the test scripts, and an auditor
   reads it before Commit 3.
3. edg-backend's own no-Silicon proofs of lane C (its state file lists them as not done; il-analyst-c3's are the
   builder's own), then the assembled proof over Commits 2 and 1 with `build_docs.sh` and
   `check_doc_examples.py --html`. The 26 tests' Viper must come out there byte for byte as c2's, or they run again.
4. should fix. Audit C, note 3: the self-test's check for "older" passes by the absence of one string.

## Q6 (the return rows): settled; no rule in S16, on four conditions
- Soundness first: no soundness content in this build. The lint reads the suite's and the self-test's Viper, never a
  user's program (record 0067, Context); Silicon proves the rows; the build that writes them passed Audits A and A2.
  The choice is between two backstops against a later change.
- Ruling: **settled.** To log: "793 (advisor): no lint rule on the return rows of a covered block site. T-L's 'a rule, or
  a stop' was a stop, taken to the advisor. A checked row of a method with a body is carried by a must-fail test that a
  mutant kills (record 0067 items 1, 2, 12 and 16; return rows are its family R); the assumed clause of a method without
  a body keeps its lint rule. Conditions: (1) the contract rule passes its re-read; (2) each carrier kind has a must-fail
  test that misses its `expect:` line with the rows under `false`: an `owning` parameter by
  `owning_cover_body_carried_freed.c` (measured), the mixed cover by `owning_cover_mixed_body_interior.c` (to confirm:
  Silicon's error moves to the postcondition), the `static` structure by a new pair; (3) `viper_mutate.py` runs on lane
  A's must-fail tests right after Commit 1 and its survivors at these rows are closed in Commit 1m before the close;
  (4) a line in `internal/notes/m4.8.md`, and the deviation from T-L's row in the status entry."
- Why: no rule reads the return rows of any block site today (`S/lint-owner-report-1.md`, table T-L, lane A), so the gap
  is not lane A's; the rule Audit L sketches does not reach the one mutant measured to verify (every term carries, the
  contract states `true`, there is no clause to read C from); every later session's byte-for-byte regeneration stops a
  change of these rows in an existing program.
- The alternative: the rule now: about 30 lines that miss the measured case, a new rule of the family record 0067 item 3
  stops growing, and one more audit round on the commit that closes two unsound holes. Or the owner: both of his answers
  leave every verdict as it is.
- Agrees with the caller's recommendation: yes, with two corrections. The lint would not catch the bug "in a program the
  suite does not have": it reads only the suite. And one test does not carry three carrier kinds (condition 2).

## Checked
In the sources: the plan §1 to §3, §6, §7; the state log; the object 597cf2af and its diffs against 1947c2a8 and
e50c07b8; the diff 700f710c..18ea37d4 (file list; `lower.cpp`'s hunks against record 0055 item 3); records 0055 item 3
(W), 0065 19b to 19d, 0067 whole, 0075's uncommitted text; `internal/questions.md` 31 to 43; handoff §4; Audits A, A2,
B, C, L; edg-backend reports 4, 7, 8; test-mutator-a 5 and 8, -b 3; lint-owner 1 to 3; il-analyst-a3 and -c3; advisor
report 2; `S/lint-owner-2/a/sil.log`; the sweep's worker logs.
Taken from the reports, not verified: every Silicon outcome and timing, the regenerations and their classification, the
self-test counts.

## Needs
(a) One lint run (no verifier) of W's `lint_viper.py` on the first build's file named in Commit 1's finding 2: clean
confirms the finding, a refusal withdraws it. (b) test-mutator-c report 4. (c) The re-read of the lint's fix. (d) At the
close, questions 786 to 793 in `internal/questions.md`.
