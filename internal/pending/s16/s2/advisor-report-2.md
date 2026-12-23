# Advisor report 2 (S16 session 2): the checkpoint before the close

**Verdict: proceed after the changes (two blocking, both in the documents; nothing in the code). Settled: 2 (Q2, Q3). The owner's: 0 now; a
red check other than timeouts makes one (Q2).** Read 03:47Z to 03:55Z, 2026-12-23, with the check running. W = the s16 worktree, S2 =
W/build/s16/s2, D = S2/drafts. The follow-up on report 1 holds: P1 is what I ruled may land (`1d112605` is P1 byte for byte but for index
lines; Audit L5b: HEAD as the oracle, 0 lost), P2 is saved (sha 982bd05526bb), need (a) is measured and in `internal/pending/s16/s2/audit-probes/`.

## Q1. The drafts and the diff of `internal/`: findings
1. **blocking.** `D/handoff-preview.md` 1, 53 to 54, 70: "M4.7 session 4 ... running" and "its session was told of the list on 2026-12-23".
   Your state log says at 03:47Z that M4.7's process and socket were gone and that the one message sent then was not delivered; I find no line
   that the list ("From S16, for Merge M") reached it; `m4.7` is at `b0b4fb58`, its merge of `ff30f999`, which has neither fix. That branch
   reports wrong programs as verified: write what is known at the close (gone since about 03:4xZ, why not known, told nothing), and make step
   2 stand alone: the owner tells the next M4.7 session.
2. **blocking.** Question 794 is in no file but the handoff this draft replaces (`grep -c 794 internal/questions.md` is 0, on `main` too), and
   `D/handoff-preview.md` 222 to 223 put two settled questions into §8, which holds open ones only. Log 794 under "S16 session 2", soundness
   first (`main` unsound on 727 and 792 until it takes `s16`; (a) taken by his silence, not his answer), then §8 is 789 alone. Number the
   advisor's settlements too (the standing rule: "numbered on"; S16 has up to 799), and fix step 8's range.
3. should fix. Question 795's later landing has three wordings: `internal/questions.md` ("lands when a test needs the form"), `m4.8.md` (f)
   (the same, "after a read of its own"), `m4.7.md` item 8 ("say so to him when one does"). His "A" was to not admitting. Unless option (a)'s
   text as he read it said the rest (then quote it), all three say `m4.7.md`'s: the session that needs the form asks him, then lands it after
   its own read (L5b read P2 at function level only; its sweeps and `lint_mutate --base` have not run).
4. should fix. `D/handoff-preview.md` 129: "2026-12-19 and 12-22: more than 24 ... on a holiday if the load is low" makes a rule for every
   session of one answer about one run ("the 64-job check is fine. It's a holiday week so there should be extra bandwidth"). Quote him, scope
   it to that week, one date in one clock (`questions.md` says 12-23).
5. should fix. `D/status-preview.md` 11 to 12, "it is judged now": true where the cover names two or more leaves (the commit's own message;
   L5b §2 and note 1). Line 22, "Settled without the owner": add that the advisor took as a note, not a rule, a gap in an ASSUMED position
   (the null test of a routed block clause, `m4.8.md` (b), two tests carry it) and ruled what may land without him (P1, by HEAD as the oracle).
   Deviations: add the runs outside §6's table (need (a): direct Silicon runs by the orchestrator; P2's two scripts) and that `main`
   (`6444c041`) is merged after the check: documents only (I checked: `git diff --stat ff30f999 6444c041` touches `internal/`, `plan.md` and
   the M5b plan, nothing else).
6. should fix. With 795 out of §8, §5's lint bullet (193) needs its sentence: the lint refuses a legal member read beside a covered result,
   no test has one, the narrower rule is saved and is his to allow.
7. should fix. `internal/pending/s16/s1/session-2/` still holds `commit1m-final.patch` (lint-owner report 11: superseded, "do not land") and
   the three leak drafts (the landed tests differ): `git rm` them in the close-out commit, or a later session lands the wrong patch.
8. should fix. The merge of `main`: `internal/questions.md` is modified in the tree and changed on `main` (+69), so commit the documents
   first. After it, `git diff 6444c041 HEAD` must delete no line of `main`'s in `questions.md`, `status.md`, `plan.md`, `notes/README.md`,
   `notes/m5b.md`: they are M5b's planning, a live session's.
9. note. CI's counts differ: the draft (38 to 41) has nine Linux and two macOS jobs and WSL failed, five cancelled; your log at 02:35Z has
   ten failed and seven cancelled. Read once more or drop the counts. §2 step 3: `origin` holds `s16` too (`ab26c952`).
10. note. `1d112605`'s message says "a must-fail test verified with such a text" of Audit L3's finding 1; L3 showed it on a hand-edited
    caller, not a test of `tests/`. Do not amend (the check runs at that id); do not repeat it. §3's sentence on S10 and S12 to S15 I did not
    check against `plan.md`.
11. Carried by the evidence, checked: the Merge M numbers (report 13), the mutation counts (report 11), "about 150,000 texts" (L5b: 150,150,
    0 lost), the old computer "not used" (`main`'s line is the later fact), the lists' counts (5, 106, none), report 1's "Owed in documents"
    (all four are in the diff or the status draft), 223 and 35 lines.

## Q2. If the check is red
- Soundness first: a red check is fail closed for S16. The cost is elsewhere: `main` reports 727's and 792's programs as verified until it
  takes `s16`, so each day of red is a day of that. That weighing is the owner's (794 again).
- Ruling: **settled**, by the kind of red:
  - **Timeouts only** (the harness's Silicon timeout, no verdict): plan §3 as written. Each file alone here, in the mode that timed out, at
    its `expect:` line and inside its own `timeout:`; this build serves (`aab829c3` and `1d112605` change tests and scripts only). The stages
    `check.sh` did not reach run on their own at `1d112605`. Then the documents say "red on N timeouts under load, each passed alone" with
    the list, never "all green"; no second run; §2 step 1 stands with that sentence. A file of S16's own that does not pass alone is the next
    case; one over §4's rule is the plan's stop.
  - **A wrong verdict** (a must-fail test verifies or loses an expected error, anywhere): stop; the owner at once, before any fix; §2 step
    1 is withdrawn until it is explained.
  - **S16's own file** (its 92 new tests, V-A, V-B, its self-test cases, its lint), cause read from the log: the plan's one fix and one more
    run. In `tests/` or `scripts/` only: by question 160 or answer 285; a lint change gets its re-read first. Under `src/`: a fresh
    il-analyst, the lane's no-Silicon proofs again, a fresh auditor's 30 minutes; if your context was compacted, or the cause needs a
    diagnosis round, it is a third session: the owner at once (plan §7).
  - **Another session's file:** the owner at once; nothing of it is touched and no `expect:` line moves (invariant 1). For his text, compare
    the file's Viper on the base, on S16's own build and on the merged one (files on disk, no run) and say whether S16 changed it.
  - In every case but the first, the title and §2 step 1 do not promise the fast-forward, and "`main` without a green check?" goes into §8
    in full. Keep `build/s16`, the box lane and the container until that is decided. A second run: tell m5b first (it waits for the box)
    and the owner in text (his 64 jobs were for this run).
- The alternative: fixing any red inside the session by the plan's sentence alone. It would let a wrong verdict or another session's file be
  "fixed" before the owner knows.
- Agrees with the caller: yes; the classes are what I add.

## Q3. The cleanup after a green check: agreed, after these
1. `git branch -d` will refuse both branches: neither is an ancestor of `s16`. I checked that nothing is lost: `git cherry s16 s16-next` marks
   both commits "-"; `s16-c` has no file that `s16` lacks, only older versions of five (handoff, `m8.md`, `plan.md`, the floor line, the
   lint). So `-D` is right, and `origin` keeps both until the owner deletes them.
2. `lane-c` and `lint-wt` are dirty by design (the floor line; P1, landed): take the `third_party` links out first (`git status` fails on
   them in `lane-c`), `git worktree remove --force`, then `git worktree prune`.
3. Copy before `build/s16` goes: the state log, edg-backend report 14 and the last one, the check's log from the box, this report, the log of
   P2's two scripts if `m4.8.md` cites their counts, and `S1/tools` with `S2/tools`: S16's `classify_va.py`, `recvtest_pairs.py`,
   `receiver_count.py`, `va_list.py` proved the V lists and are tracked nowhere (precedent: `internal/pending/s11/s1/tools/`).
4. Only `refs/tmp/s16-*`. The four `refs/tmp/m4.7-*` and M4.7's five worktrees are another session's: left, and named in the Machines line
   with what else it left (no `java` or `z3` ran here at about 03:50Z). `/tmp/cerastes-diag-mGTRRm` (03:11Z today): remove only if it is ours.
5. Tell m5b the check has ended when `full.exit` appears, before the cleanup. On the box count zombies before and after and say that the
   17 `cpfe-cir` ones sit under another container of the same user.
6. Stop the watcher on `full.exit`, the timers and the agents. What stays is named in §1 with path, size and reason: the worktree, its
   `build/` and the branch `s16`, until `main` holds it. Look at `main` once more right before the close-out commit.

## Checked
In the sources: the brief; the state log from 02:56Z; both drafts whole; `git diff -- internal`; `.claude/agents/orchestrator.md`, "Closing
the session"; Audit L5b; lint-owner report 11; edg-backend report 14; `1d112605` (message, files, its diff against P1); `main`'s handoff at
`6444c041` (§1 to §3, §5, §7, §8) and its delta from `ff30f999`; `git worktree list`, the refs, `git cherry` for both branches,
`git diff --numstat s16-c c820ad4f`; `internal/pending/s16/`; plan §3 and §7; `pgrep` for orchestrators and provers.
Taken unverified: every count of a run; the owner's words as the state log quotes them; the text of question 795 as he read it; the box.

## Needs
(a) Option (a) of question 795 as it was put to him, for finding 3. (b) The check's result; in any red case but timeouts, the red files by
owner before anything is changed.
