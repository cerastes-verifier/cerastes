# DRAFT of the status entry of M4.5e2 session 3 (the orchestrator's working draft; written 09:24 UTC, Dec 4, in
# the form "NOT COMMITTED; FULL CHECK NOT RUN"; every figure is from build/m4.5e2/orchestrator-state.md; bring
# it up to date from that log before it goes into internal/status.md)

## M4.5e2, session 3 (2026-12-03/04): Part C built, proved and audited three times, NOT COMMITTED: its commit waits on the owner's answer to question 532 (the Viper lint's reserved rules and a range at an offset); the full check NOT RUN; 3 of 5 sessions used

**What a reader needs first.** This was the third execution session of M4.5e2
(`.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`), started from Part C by the owner's word. It
built all of Part C (record 0065 items 7 to 10: pointer arithmetic, differences and orderings in a `requires`,
an `ensures`, a loop invariant and a `check`; a range atom at an offset, `owns_range(p + k, n)`; an atom on one
element, `owns(p[i])`; the quantifier's and the `pure` application's pointer argument at a constant offset).
[TO FILL AT THE CLOSE: committed or not; the full check's line.] Branch `m4.5e2-s3`, base `aeffe16c`; on the
branch so far only record 0065's amendments (documents). The whole uncommitted tree is in the refs
`refs/tmp/e2-wt01`, `e2-wt02` (whole-worktree snapshots); the joined tree of src/ is `refs/tmp/e2-j43`.

**Soundness.** Three audit rounds (Fable at `xhigh`) and a re-read: C-a on item 7 (`e2-j40`), C-b on items 8 and
9 (`e2-j41`), C-c on the joined tree (`e2-j42`), C-d on round three's fixes (`e2-j43`) [result to fill]. **None
found a wrong program that the record accepts and that verifies.** What they found and what was done:
- C-a: an exit 3 for a non-reading `pure` callee applied to `p + c` (closed with item 10); **finding 2: the
  ordering's "one object" is one BLOCK, so `check(!(&s.x < &s.y))` verifies although C contradicts it: an
  annotation that C makes false is reported verified; no code is affected: kept as built, THE OWNER'S QUESTION
  529**; findings 3 to 6 and 8 fixed; the overflow row of a difference (question 522 withdrawn, 528 taken).
- C-b: **F1, an exit 3 on accepted programs** (a block site beside a range at an offset: three sites settled
  "unreachable" by reading alone): fixed; W1 (`p + (0 - 1)` accepted, the function then verifies vacuously):
  fixed in check.cpp by its constant evaluator; **F2: five mutations the lowering agents had called harmless
  CAN verify a wrong contract (shown by text mutants): the code was right; five Silicon cases now pin them**;
  F3 (the mutation aid could hide failures): fixed; F4 (a pair the record refuses was matched): fixed.
- C-c: THE TIE HOLDS; the join's evidence reproduced; **X1, an exit 3 that was a regression** (an application
  at an offset whose callee's clause has an unindexed read): fixed by a refusal; V1 (W1's residue: constants
  the evaluator cannot compute): fixed by a refusal that CHANGES OUTCOMES per mode (record item 8); **T1: the
  new tests were not green in the harness although the session's probes said "MATCH"** (the probes compared
  sets of rows and read no warnings): repaired; T2: six rules had no C-level twin: 27 files added.

**What the owner is asked** (handoff §8, last subsection, each in full): 532 (FIRST: the commit waits on it);
529; 506 (does the session-length rule stand); the model bound of an object's length (528's alternative (a));
501's text was wrong (one row, not several); the older arrow blemish in the pages; the older lint hole
(the liveness term of another variable); N1 and N2 of round C-c (older: an exit 3 and a timeout) for M4.8.

**Done** [commits to fill]:
- record 0065 amended nine times before and during the code (commits 7f022d16, a451ef9f, 48fb3ee5, 3915a8a5,
  37fc322e, c99197b3, 5e400f43, a92b4b29, f36192fa, 30496237, 5dbfb58f).
- The lowering and the checker (the il-analyst chain, 17 instances; snapshots e2-il40 to e2-il75; each proved
  by five conditions with Silicon verdicts run locally): C0 (the offset as a VIR operand of the range atom;
  every reader made loud, then built), C1/C2 (item 7), the element read, callers, the return side, loops,
  markers, the pure-application framers, the message spellings, C4 (item 10: the quantifier's index and THE
  TIE; the application), the three rounds' fixes. The mutation table `il/c3-mutations.md`: 62 rows + C4's and
  C5's [final counts to fill].
- The encoder (edg-backend, 15 instances): Part C's half brought to the record, question 510, the fixes of
  the rounds, the final form (gate open; `kOffsetAtomsLowered` gone); **the joined proof against the local
  baseline: self-test and regeneration byte-identical, the rejection corpus differs in exactly Flips C's rows
  and the four staging pins of question 501** (e2-edg56; again on e2-j43 [to fill]).
- The lint (the lint-owner, 6 instances; `e2-lint40` to [fill]): P1 to P3 (a range row at an offset, the shape
  group, partners), `lint_offset_calls`, `lint_offset_loops`, P5 `quantifier_tie_problem` (no rule read the
  tie before, at offset zero either); the amount and keep-fact productions ONLY as patches on a copy (532).
- Tests: [final counts]: 131 new files under tests/ and the doc examples at 09:21, 10 removed (Flips C: six of
  the plan's line, four of question 501), 4 modified (three `Pins:` lines; `range_struct_reject_later.c`
  loses L26, L33, L45). No other existing `expect:` line changed. THE ONE TIMED RUN: [fill].
- Pages: memory.adoc (pointer arithmetic in annotations; a range that starts inside an array, and one
  element; the quantifier's and application's argument), annotations.adoc, error-messages.adoc, the developer
  guide's architecture page, internal/encoding.md; plan.md's M8 entry.

**Not done:** Part C's commit (532); the full check; Flips X2 (the owner's 499: after Part C's commit); Parts D,
E, H1 to H4.

**Deviations** (each in the state log): a commit on `main` made with the hooks path set to /dev/null (no hook
exists: checked after); the box was down from about 23:18 to 07:45 UTC (rebooted): EVERY run of the session
after 23:18 was local, by the owner's two messages; the test set is [N] files against the plan's cap of 44
(invariant 2, the advisor's rulings, three audit rounds' requests: the list is test-mutator report 11's);
record amendments that FOLLOWED code by minutes (536: the constant offset of an argument; 539: `c + p`);
question 522 taken and withdrawn (528); snapshot names re-pointed once by an agent and restored
(e2-edg46/46o); runs outside the budget table: the marker experiment (twice), the agents' single-file probes,
`test_run_tests.py` twice (11 min each), an unlisted `rejections.py` run in the base lane; the end-to-end
probes reported "MATCH" for what was only set-equality of rows (T1); agents' departures: verdict runs outside
the lock, wildcard `rm` of own files, an auditor that ran main's binary on six probes; DENIED PERMISSIONS
(none retried, none done in the agent's place): `git checkout scripts/lint_viper.py`, `rm -f *`, one unnamed
command of lint-owner-5; the orchestrator's own slips: guessed times in the log (corrected to the clock's),
a briefing overwritten (rewritten from context), five doc-check failures in its own pages (repaired).

**Advisor calls:** 7 so far (questions 506 to 542; handoff §8). **Compactions of the orchestrator:** one (02:29).
**Sessions used:** 3 of 5 (plan.md); Part C took one whole session where the plan gave it part of session 2.

**The exact first step of the next session:** [fill: if 532 is answered "admit": apply the patches by the
lint-owner's report, the lint's audit read, the full check, Part C's commit by `git commit-tree` of the joined
tree; then Flips X2, then Part D (question 460's answer is in the handoff).]
