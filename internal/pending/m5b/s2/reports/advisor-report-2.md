# Advisor report 2 (M5b session 2): the landing and the close

## Q1. The fork's local `cerastes` to `707518db46` by fast-forward: PROCEED
(written first, 2026-12-23; Q2 follows below when it is done)

- **Soundness:** fails closed. No cerastes tree pins the tip. The two pins (`602e10f496`, `c8a18a5c47`) hold none of
  the three unread code fix-ups (`git merge-base --is-ancestor`, run for each), and every commit they do hold was read
  by an auditor (`4af5462523` by Audit I; `57b3da70b7`, `602e10f496` by Audit 1020's second read, its line 4).
- **Ruling: settled, yes.** Move it (`fetch . m5b-asm:cerastes`), and move `cerastes-m5b` to the same commit (the
  plan's Landing names that branch as the tip; session 3 starts from it). The full check may start.
- **Why.** Plan §3 "Landing": after Run T, the audits and this checkpoint; no pin moves. On disk:
  - fast-forward: `088182e8b1` (= `cerastes` = `cerastes-verifier/cerastes`) is an ancestor of the tip; so are
    `602e10f496`, `c8a18a5c47`, `76cfd06573`, `23c58997bf`, `f6ef17b29e`, `0fb5ec0fc8`;
  - no trailer in `088182e8b1..707518db46`; `src/il.h`, `src/il_def.h` untouched;
  - run T6 (changes, at the tip): 0 differences, both configurations (`m/edg-suites/runs/T6/cmp.txt`); run T2
    (`645ed75862`): 48,994 and 48,731 cases equal to run J's but the two below (`runs/T2/boxcmp-J.txt`);
  - the check of cerastes cannot run without it: the guard wants the gitlink in the fork's `cerastes` (record 0009;
    `build/m5b/s2/check.log`).
- **The alternative:** hold the landing for a Fable read of the fix-ups. It buys nothing today (nothing pins them),
  blocks the check of two fixes for forms that are unsound on `main`, and the owner's budget rule keeps re-reads for
  blocking fixes.
- **Agrees with the caller:** yes, with findings 1 to 4.

Findings:
1. **should fix (notes, before the close).** The three code fix-ups have no auditor's read. I read them:
   `4091c42a36` computes each chain in full and shares storage only when the last chain is a prefix; that holds
   because nodes are only appended and the table is dropped where they are discarded (`macro.c` 1502-1504, 1555-1563,
   1654-1694 at the tip); `c96b514556` and `63e45670a4` only refuse more. That is my reading, not an audit. Write into
   "Owed by the pin move" (item 14): the audit of the events' reader reads `edb71fd4c7..67a4eb8498` with it; the tip
   is not called eligible for the pin without that (§8's stop rule, by analogy).
2. **note (status entry).** The only older recordings that change: four `.4.*` files of `GH-first-decl-ok` and
   `GH-first-decl-clang-ok` and their two FAIL lines in `edg_x86_64_cp/changes.log` (FAIL to PASS, commit
   `9d5ba17d6e`). That is question 1017's planned end ("until then two new tests are recorded as failures"), not §8's
   owner case. List it with that reason. One older test changed, `GH-incomplete-place-c-ok` (a condition widened to
   clang mode; Audit I read it).
3. **note.** The five other suites were not run after `645ed75862`. Later: no `src/` change; `util/eccp.sh` gains two
   option names in three lists (diff read). Session 3's suites at the final tip cover it; say so in the status entry.
4. **for the close, not the landing.** Part E at this session's tip has no result (pass 1 died with the old
   computer). §7 and §5 make it part of the session's acceptance. Either the rehearsal here finishes and its lists are
   in the notes, or the status entry lists it as moved to session 3's start (§4: "a part that does not fit moves"),
   and nothing in the notes cites it as seen (see Q2 (d)).

## Verdict (whole call)
**Landing: proceed. Close: proceed after the changes below.** Settled 2 (Q1; question 1022 ratified), the owner's 0.
One owner step needs full wording (Q2 (c)). Nothing found that lets a wrong program verify.

## Q2. Closed too early, or worded wrongly for the owner?
**(a) 1020 by the comparison (1022): stands. I change my report 1 on one point.**
- **Soundness:** fails closed; it closes more than my rule of forms, which I could not call closed (report 1, Q2).
- **Ruling: settled.** Report 1 said the comparison's home was the owner's. On your spike, two audit rounds and the
  owner's (a) "fix now", that is superseded: it was a choice between two fail-closed fixes, and the one built refuses
  less and closes the class. Log 1022 as ratified by the advisor. Not closed too early: Audit 1020's blocking item is
  repaired and read again (`auditor-report-1020b.md`, none open).
- Checked on `a2c6abbe31..958fdcbb11`: no `expect:` line of an existing test changes, no golden, no new `inhale` or
  `assume`, no trailer, both pages changed, records 0001, 0008, 0011, 0022 amended. The two corrected `expect:` lines
  are new tests whose marked line moved with a rewrite (`native_unfolding` L30, `char_product` L10: each is its
  "<- here" line). List them in the status entry.
- **should fix (record, documents only, after the check):** 0011 item 4, "What it closes", says gcc and clang refuse a
  `#pragma` line inside an annotation's argument. Audit P+A note 11 ran it: gcc 15.2 processes it, clang 21 refuses.
  Correct the sentence; whether cerastes and gcc then agree is one probe (see Needs).
- **For the owner, in the status entry and handoff §5:** the price (two more preprocessor runs, a 300 s limit that
  ends as exit 3, the header's guard now a static assertion); what it does not close (`#ifdef __CERASTES__`); **nothing
  of 1020 or 1021 has run on macOS**, and if an SDK header defines `_Static_assert` every program that includes it is
  refused (1020b note 3; fail closed; the first CI run is the test); "killed by a signal" and the time limit have no
  test (1020b note 5): give it a home.

**(b) 1021 and the pin's three commits: stands.** Fails closed. `cerastes-1021` is `76cfd06573` plus exactly
`4af5462523`, `57b3da70b7`, `602e10f496`; each was read (Q1). The owner's words cover all three (1021, 1027).
- **note:** Audit I item 1 (an EDG `#pragma diag_*` in a system header silences `pp_value_wraps`) asked for a
  sentence in the record; it is only in notes item 17. Add it to 0011 (k) with its home (the pin move).
- **note:** the commit message says `cerastes-1021` is pushed before `main`. After the landing the one step is
  `git -C ~/Documents/compiler push cerastes-verifier cerastes`. Say whether the two named branches go too (record
  0001 names them; harmless).

**(c) The merge with `m4.7` before the check: acceptable, with three conditions.** No soundness content.
1. **should fix (wording, owner steps).** The check proves the tree of `edf6ca39f9` only. `958fdcbb11` alone has the
   differential and 267 targeted runs, no full check. Write the owner step in full: push the fork first; then
   `q1020-m47` (it fast-forwards `main` and brings `m4.7` at `892100ad4a`: only if M4.7's own check is green and its
   session agrees); or `q1020-main` alone, which needs its own check first. Do not let him merge `q1020-main` alone
   on the strength of the merged check.
2. **should fix, before the check starts.** State log 20:04Z: three long-tier `merge_sort` tests take about 7 GB
   each and spoiled a 50 GB slice at 14 jobs. The check was started with 14 jobs, 40 GB and `CERASTES_LONG=1` on a
   tree that holds those tests. Lower the jobs or raise the slice; a spoiled run costs five hours.
3. **note.** If M4.7's check goes red after ours has started, ours is void for the merge: stop it at once and start
   `q1020-main`'s (your own rule; the 04:00Z split point then barely holds).

**(d) The notes.** No soundness content; four should-fix, all wording.
1. `internal/notes/m5b.md:302-311`: items 14 to 18 stand under the heading "F-E" (line 296), after the list they
   belong to. Move them above it.
2. `m5b.md:255`: "eligible for the pin only with item 1" is no longer true. Items 14 and 15 are each unsound if left
   out; name them there, with Q1's finding 1.
3. `m5b.md:305-306` (item 15): "seen in cerastes's configuration in Part E: below". There is no Part E result at
   this tip and nothing below. Audit P+A note 9 calls it not determined. Write that, unless the rehearsal reports it.
4. `m5b.md:396`: "one too few is not known" is false for Microsoft mode (Audit P+A item 4; line 389 says so). Add
   "in the modes cerastes uses".

## The close (no further call: check these yourself)
- §9: Part E's lists or the listed move (Q1 finding 4); Part U's files committed; `record-drafts.md` 6 to 9.
- Deviations to add to the four in the state log: the old computer died, suites and rehearsal on this workstation;
  the assembly on `m5b-asm`; P and A in one audit round; no audit of the fix-ups; no advisor checkpoint before
  `958fdcbb11`; the merge with `m4.7` and the one check; the five suites not rerun at the tip.
- Cleanup per machine: the old computer is unreachable, so say "not done" and list what is on it (the lane, the
  bundle, unit `m5b-s2-tip2`) with an explicit-path script.
- `check.sh` green once, on the commit the handoff names; a time-limit red under load is rerun alone, not waved.

## Checked
- Read: the brief; the state log; plan §2, §3 "Landing", §4, §5, §7, §8, §9; report 1; the four audit reports;
  `edg-fork-m-fix.md`; edg-fork-m reports 3 and 4; edg-box report 2; `questions.md` 1015 to 1027 and the standing
  rule; record 0011 item 4 on `q1020-main` (the two last bullets, (k)); `m5b.md` 253-311 and 386-416.
- Ran (read only): the fork's ancestry, log, trailers and diffs; the diffs of `4091c42a36`, `c96b514556`,
  `63e45670a4`, `util/eccp.sh`, `changes.log`; `runs/T2` and `runs/T6` results; the gitlinks of `main`, `m4.7`,
  `q1020-main`, `q1020-m47`; the diff of `958fdcbb11` against its base.
- Unverified, from the brief or the log: the owner's words; the fuzzer and listing counts; the differential; M4.7's
  agreement to the merge and its warning; that Part U's bugs reproduce on upstream. The final handoff and status
  entry do not exist yet: not reviewed.

## Needs
1. One probe, after the check, no prover: `CERASTES_CHECK(` / `#pragma pack(1)` / `1)` over three lines, built with
   gcc and read by `scripts/cerastes-fe.sh` (is the pragma refused, or honoured as gcc honours it?).
