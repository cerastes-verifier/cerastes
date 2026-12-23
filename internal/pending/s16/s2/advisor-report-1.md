# Advisor report 1 (S16 session 2): Commit 3's clearance, 793's condition (3), Commit 1m, the full check

**Verdict: proceed after the changes. Settled: 3 (Q1, Q2, Q4) and most of Q3. The owner's: 1, the lint's admission in Q3; it blocks nothing
but that one hunk.** Q3 is ruled on Audit L5's report (on disk 02:49Z) and on your follow-up message; my answer to your (a) is in Q3: it
changes in part. Read 02:36Z to 02:55Z, 2026-12-23. W = the s16 worktree, S1 = W/internal/pending/s16/s1, S2 = W/build/s16/s2.

## Q1. Commit 3: cleared
- Soundness first: no soundness content (record 0075 item 9, "Amended in S16": both texts are sound; Audit C §3.2: the older text is the pre-668
  text byte for byte, no wrong program verified). The three items guarded the fail-closed side (a correct program sent to an error); it is closed.
- Ruling: **settled, (a).** To log: "Commit 3 is cleared after the fact: the three open items of advisor report 3 were closed when it landed;
  Audit C's note 3 is a line in `internal/notes/m4.8.md`; landing it before the clearance is a deviation of order."
- Why: item 1, `S1/test-mutator-c-report-4.md` (26 files pass in both modes; 294 pairs = 588 runs, FINDING 0, no negative verifies, nothing that
  verifies on the base fails on c2). Item 2, Audit L3, "The briefing's three items", 2: no wrong text through the two hunks; the lint at
  `d3665a8f`, `c820ad4f` and HEAD is L3's file (sha256 baa871b2ea77). Item 3, edg-backend reports 9 (own proofs, V-C empty), 11 (the 104 new
  files equal c2's, 0 differ; docs and `--html` clean), 12 (0 refused). Checked by me: `c820ad4f` has the patch-id of the audited `492cf54d`;
  `git diff s16-c c820ad4f -- src tests` is empty; no existing test and no `expect:` line touched; no `inhale` or `assume`; no trailer; the
  record's "As built" carries Audit C's note 2; `memory.adoc` names all four conditions (report 9's note).
- Item 4's line (`src/viper/selftest_cases79.inc` 210 to 235): an "older" case passes when no bound line holds `? (write / <share>) : none` for
  the default share "2", so a lend with another share would pass as older; fix: fail on any `: none` group term on a bound line. Not vacuous
  today (Audit C, note 3, replayed); the five `permission` twins in `tests/` and every later regeneration carry the same choice.
- The alternative: (b) is a change under `src/` with no il-analyst in this session, and a new build after Merge M's proof, for a check the tests
  already back. Nothing supports (c).
- Agrees with the caller: yes. Add to the status entry: the sweep ran on c2 (lane C alone), not on the joined build; no `heldgroup` file is in
  `va-list.txt` or `vb-list.txt`, so it stands by inference.

## Q2. Question 793, condition (3): met once Commit 1m carries the six tests
- Soundness first: no soundness content in the build (test and lint layer; Silicon proves the rows; the build passed Audits A and A2).
- Ruling: **settled, (a).** To log: "793's condition (3) is met by record 0067 items 10 and 16: lane A's mutation run ended (group 1: 159 roles,
  65 killed, 94 survivors closed by six new must-fail tests or a stated reason; group 2: 515 survivors of older rows listed for M4.8); the
  reasons marked [I] are listed as inferred."
- Why: record 0067 item 10 ("by a twin or by a stated reason") and item 16 (shadowed rows dropped together: the rows-under-`false` runs, which
  are also condition (2), measured for the three carriers); `S2/test-mutator-a-report-11.md` §3 to §5. The classes are `viper_mutate`'s
  (`mutate_a.py` 27); the Viper mutated is the merged build's (56 of 56). I read the six files: each is a real defect with an existing twin.
- Owed in documents: (1) status entry: the counts, the [I] reasons by role (validity, range and `lvloc` rows; the other apartness rows;
  clause-dropped 2; bound-widened 9; amount-raised 2), mutants in c23 only. (2) `m4.8.md`: the null-test line under (b), marked as an ASSUMED
  position, with the three files, the consequence (two programs verified) and the two tests that now carry it; the two amount-raised survivors
  (`out_0` to `write` in an assumed `ensures`, lint clean) as "older text, inferred". (3) `groups.tsv`, `groups2.tsv`, `groups2-by-test.tsv` to
  `internal/pending/s16/s2/` (`build/` goes at the close). (4) Question 160: the three leak tests' bodies and lines changed after a first run
  (L21/L31/L30 to L22/L32/L31), the two null tests' bodies.
- The null-test gap is in an assumed position, where my predecessor would not settle by tests alone. I settle it as a note because it is the
  gap `m4.8.md` (b) has carried since Commit 1 ("a clause's own null tests are read by no rule"), now with two tests where there were none; the
  rule tried for it refused a legal guard ((e)).
- The alternative: (b), a twin per inferred reason: about 30 roles, and twins bring rows of their own (0067 item 16).
- Agrees with the caller: yes.

## Q3. Commit 1m (on L5's report and your follow-up)
- Soundness first: test and lint layer; no user's verdict changes. The lint's half concerns an ASSUMED position (the `ensures` of a method
  without a body), where the lint and the tests are all that stand behind the lowering; question 792 was a wrong read of `*r` there.
- **The six tests: settled, they land.** L5 does not touch them.
- **The patch as it stands: settled, it does not land** (L5's finding 1; I agree). The first brief did not raise it; report 10 §5 named it.
- **Your (a), the patch plus L5's narrow rule: my ruling changes in part.**
  - Accepted: the fifth round. It is the plan's own path (§3: a fix of an audit, a re-read scoped to its diff); list the count and "the same
    auditor" as deviations. If the build or the re-read fails: (b), no sixth round, as you say.
  - Not accepted: that (a) lands on the re-read alone. Your message does not name what L5's report says under "What no text rule can tell
    apart": with any lint that admits a legal member read, the FULL framing of a member (`G ? Y.f : (res == Y ? Y.f : 0)`) in the place of
    `*r` is clean, where HEAD refuses it. With `s->b`'s it states `v.b == 5`, the very check of `cover_read_nobody_cell_wrong.c` (inferred,
    not run). That is L5's question 1 again, and the kind of 792. The narrow rule does not reach it; no rule can.
  - **Settled: what may land without the owner is what passes L5's question 1 against HEAD**: no text HEAD refuses becomes clean (L5's 57
    texts by 7 covers, its family, the full framing). That is the strengthening alone: Audit L3's finding 1, part 0, the pins of L5's finding
    2, every framing link beside a cover still refused as at HEAD. `m4.8.md` (f) stays, with L5's finding 3.
  - **The owner's: the admission** (framing links admitted, with L5's narrow rule, its class, test and ablation). Put it now by push and
    text; it blocks only that hunk. Recommended default, fail closed: not admitted in S16; that patch, re-read, is saved under
    `internal/pending/s16/s2/` with its line in `m4.8.md` and in `m4.7.md` item 8; landed by the next lint session after his answer (M4.8's
    list, or M4.7's Merge M if its tests have the form). For his text: the admission is needed before any test can hold a legal member read
    beside a covered result; its price is that only must-fail tests then catch a read of `*r` that lands on a member.
  - To get both from the one round: tell lint-owner-5 now to keep the admission a second patch on top of the strengthening, both long scripts
    on each text that may land. If he says that is not a removal-only cut, the whole lint waits for the owner's word; none when the re-read is
    back and 15 minutes have passed: (b). Fix a clock time now after which it is (b) whatever the state, so the check starts in the window.
  - The re-read: for the strengthening the oracle is HEAD (L5's `t1.py` on both lints); for the admission, L5's family refused and the residue
    measured (Needs (a)), stated, not waived.
- The alternative: settling (a) whole myself. It is the better lint on everything a rule can reach, but its residue is an admission in an
  assumed position carried by tests alone, which report 3 (Commit 1, finding 2) kept from the advisor, and HEAD's wide refusal is today the
  only reader that would stop a 792 of that shape in a must-verify test.
- Agrees with the caller: on the tests and on the round, yes; on (a)'s landing condition, no.

## Q4. The full check: proceed after Commit 1m (settled; no soundness content). Findings for Commit 1m and the run:
1. should fix, before the start, only if no rule for L3's finding 1 lands: one must-fail test of its shape, the caller's check
   `if (q == &v.a) CERASTES_CHECK(c == 5);` on `cover_read_nobody_cell.c`'s program (`expect: error check`, twin that file), unless an existing
   test already loses its error with L3's edit. L3 measured it on hand-edited Viper only: run it once in both modes. If it verifies, stop:
   that is the owner's at once.
2. blocking, if a changed lint lands: run that exact text over the Viper it has not read: the 86 entries Merge M adds
   (`S2/edg-backend-6/lint-files.lst`) and the new tests' files. The patch's proofs were over abc1, which holds neither, and
   `owning_param_nobody_route_null.c` reads `s->k` beside a covered result. HEAD's lint has read both sets (reports 13 §5 and 11 §3).
3. note. No full check has run on merged `main` (`git show ff30f999:internal/handoff.md` 40 to 42), and CI is red there with causes unread. A
   red file outside S16's own (its new tests, V-A, V-B) is "anything of another session's" (plan §7): the owner's at once, not the one
   targeted fix. Have S11's seven timeout files at hand for §3's rule on timeouts under load.
4. note. The run will be in flight at 05:00Z above 24 jobs; the handoff (§4, "Tests") reads "24 jobs outside it" and says nothing of a run in
   flight. A rule of the owner's about a shared machine: follow a written precedent if there is one (Needs (b)), and tell him in the text at
   the start. `box_remote.sh` `auto_jobs` gives 48; 64 to 80 is an explicit argument: `uptime` and `free -g` first.
5. note. Stage Commit 1m by path: `internal/notes/m8.md`, `internal/questions.md` and `vc-list.txt` are the close's. Documents may follow the
   run: the lint reads only that a record's file exists (`lint_viper.py` 855).
6. note, not asked. "Nothing pushed" is not what git shows: `origin` has `s16` at `ab26c952`, `s16-next` at `5d1880c9`, `s16-c` at `a51f466b`
   (session 2's commits are local). The remote branches are the owner's to delete, and the main checkout is on `s16-next`, so the close
   cannot delete that branch: two lines in his steps.

## Checked
In the sources: the brief and the follow-up; plan §3, §6, §7; handoff §3, §4, §7, §8; `internal/questions.md` (the standing rule; 786 to
793); record 0075 item 9; record 0067 items 1, 2, 9 to 12, 16; advisor report 3; Audits C, L3 and L5 (whole); test-mutator-c report 4,
test-mutator-a reports 10 and 11; edg-backend reports 9, 11, 12, 13; lint-owner reports 5 and 10; L5's briefing, its probe's log and diff;
the six tests; `selftest_cases79.inc` 196 to 265; commits `c820ad4f`, `6073101b` (patch-ids, file lists; changed `expect:` lines: none;
trailers: none); `commit1m.patch` (it applies; 11 files); `m4.8.md` 399 to 420; `m4.7.md` item 8; `scripts/check.sh`'s steps; both state logs.
Taken unverified: every Silicon outcome and count; the lint's behaviour on each text (L5's and the author's); whether the patch splits
cleanly; the box's state; that no suite test carries L3's finding 1 (inferred from L3's hand edit).

## Needs
(a) One direct Silicon run, for the owner's text and the re-read: `cover_read_nobody_cell_wrong.c.c23.vpr` with `s->b`'s full framing in the
place of the routed read. Verified: the tests do catch that text; an error: nothing but HEAD's refusal does. Either way it is his.
(b) For Q4 note 4: when M4.6's 64-job check ran and whether it passed 05:00Z (`git show ff30f999:internal/status.md`, or its log under
`internal/pending/m4.6/s11/`). (c) lint-owner-5's word on the split, and the clock time you fix.
