# Handoff after S16 session 1 (2026-12-22): two of three lanes are in, the third is ready to land; next: S16 session 2 (short)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**This is the branch `s16`'s handoff** (worktree `.claude/worktrees/s16`). **`main` moved after this session's work:** `ff30f999`
(pushed) holds M4.6 sessions 10 and 11 (`git show main:internal/handoff.md`), so S16 merges `main` first (§3, step 1). **M4.7**
is live on its own branch (`git show m4.7:internal/handoff.md`).

**S16 session 1 was ended by the owner after Commit 1** ("end this session after commit 1 and then pickup later"). Done:
- **Commit 1 (`d3665a8f`), two unsound verdicts closed.** Question 727: a caller that dropped a block handed back by a function
  without a body, beside an `owning` parameter of the same type, was reported as verified. Question 792, found here: since
  2026-11-09 a fact about `*r` in the contract of a function without a body was stated about another variable where the
  result may be one of several `owning` arguments, so a caller's false check verified.
- **Commit 2 (`597cf2af`), question 763:** a loop beside a structure pointer that may be null no longer reports a false
  `permission`.

**Not done: Commit 3 (question 671), ready to land; two follow-up commits; the full check.** §3 has the steps.

**`main` (M4.6 now in it) and `m4.7` carry both unsound forms until they take this branch.**

## 1. State

- **Git.** `s16` = the close (documents) over `d3665a8f` over `597cf2af`; its base is `47dbeef2`; `main` is now `ff30f999`,
  so `main` cannot be fast-forwarded to `s16`.
  **Nothing pushed.** **`s16-next`** (S16's own branch, two commits over `d3665a8f`, never pushed): `492cf54d` **Commit 3** and
  `5d1880c9` **Commit 2m**, both ready to land. `m4.6` and `m4.7` were not touched.
- **The full check has NOT run on this code.** Session 2 runs it once, after its last code change. What ran instead: every
  changed program and every new test through Silicon, the VIR self-test (6,285 cases, 0 problems), a whole regeneration, the whole lint.
- **CI.** The push of `ddc76217` failed only because GitHub gave one macOS job no machine; the run of `119d3d93` was still
  queued when last looked at (16:16Z).
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **What the session left on this workstation for session 2** (5.9 GB, in the worktree, `S = build/s16/s1`): `S/lane-c` (branch
  `s16-c`: `S/frozen/abc1` has its include path compiled in; the joined tree of Commits 1 to 3), `S/frozen/base` with `S/base-wt` and
  `S/base/` (the base's binaries, lint, Viper, self-test and rejections), `S/edg-backend-4/abc1` (the joined regeneration),
  `S/test-mutator-a2` (the mutation lane's state), `S/tools`, `S/lists`, the briefings, state files and reports, the ref
  `refs/tmp/s16-s1-l3`. The close of session 2 removes them all, and `s16-next`, `s16-c`.

## 2. Owner steps

1. **Start S16 session 2 when you like** (short: about 2 hours and the full check): `cd
   /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16 && claude --agent orchestrator --model opus --effort
   xhigh`, first message `S16, session 2, from the handoff's §3`.
2. **Do you want the two unsound fixes on `main` before session 2?** §8, question 794.
3. **Tell the M4.7 session** that its branch carries two unsound forms until it takes S16's fixes; its Merge M has a list of its
   own (`internal/notes/m4.7.md`, "From S16, for Merge M"). M4.6 is in `main`, which has them too.
4. **Review** `internal/questions.md`, "S16 session 1" (786 to 793), above all **789**: a default was taken without you.

## 3. The next session's first steps (S16 session 2)

**Read** this file, the plan's §3 ("Landing a lane", "The full check and the close"), §4, §6, §7
(`.claude/plans/s16-leak-receiver-lend.md`), record 0075 item 9 "Amended in S16" on the branch `s16-c`,
`internal/pending/s16/s1/advisor-report-3.md` ("Commit 3"). Rules texts: the records win over the plan.

1. **Who else is live** (`pgrep -af 'agent orchestrator'`, each `/proc/<pid>/cwd`), then **Merge M** (the plan's §0: a merge, a
   commit of its own): `main` = `ff30f999` or later. Tried without committing at 22:37Z: only `internal/handoff.md` and
   `internal/status.md` conflict (`internal/questions.md`, `plan.md`, `internal/notes/m8.md`, record 0075 and `internal/encoding.md`
   join by themselves: read them); no code conflicts; `s16-next` conflicts nowhere. By M4.6's session: it changes no Viper but refuses
   more (`config_macro_read`, `ambiguous_source_text`), a text search of S16's new tests found nothing of the kind, and no full check
   has run on the merged `main`. After the merge: the build; a regeneration that differs from S16's (`S/edg-backend-4/abc1` once
   Commit 3 is in) by nothing; the rejections; S16's new tests. **A test of S16's that is newly refused is a question for the owner**
   (fail closed), not an edit of its `expect:` line. Best after step 2, so that one regeneration serves both.
2. **Land Commit 3, then Commit 2m**, from `s16-next`. The close-out commit is on `s16` after `d3665a8f`, so cherry-pick them (they
   share no file with the close), then `run_tests.py --check-headers` and `scripts/format.sh --check`. Everything the advisor asked for before Commit 3 is in:
   Audit C passed, the sweep is clean (294 pairs), the assembled proof passed on the joined tree (`edg-backend-report-11.md`), the
   lint's two hunks were read (Audit L3) and landed with Commit 1. Check: `git diff s16-c 492cf54d -- src tests` is empty (it was at
   the close). The advisor's report 3 ends with "Commit 3: not yet": those three items are the ones above.
3. **Commit 1m** (the advisor's condition for question 793 is **not met yet**):
   (a) **lane A's mutation lane**, stopped at 255 of 645 mutants of the changed rows: `. build/env.sh && python3 -I
   build/s16/s1/test-mutator-a2/mutate_a.py run1 6000` in this worktree skips what is done (about 1.5 hours); 547 of older rows not
   run. **Open:** no test expects a leak inside a body whose result can be covered (the leak row's exemption): three drafts,
   `internal/pending/s16/s1/session-2/owning_cover_*_other_leak.c`, not run (`test-mutator-a-report-10.md`).
   (b) **a lint patch**, `internal/pending/s16/s1/session-2/commit1m-final.patch` (over `refs/tmp/s16-s1-l3`, which equals Commit 1's
   scripts): Audit L3's finding 1, a routed read whose then-arm reads a cell that is no leaf is not judged. 32 of its tests ran; the
   two long scripts, `lint_mutate --base` and an auditor's read did not. The auditor read an earlier text that crashed (a variable
   used after its removal); the saved text has it back.
   (c) worth doing with (b): Commit 1's `lint_routed_reads` refuses some legal contracts (`internal/notes/m4.8.md`, "From S16's lint
   rounds", (f)): the verifier is not affected; the first test of that form turns `check.sh` red.
4. **The full check**, once, after the last code change: on the box, which was free of other sessions' checks at 22:31Z (the recipe:
   `internal/pending/m4.6/s6/briefings/full-check.md`; `S/edg-backend-5-state.md` has the steps; our lane `~/cerastes-s16/base` does
   not exist yet). Nothing of ours starts there while another session's check runs.
5. **The close:** the notes' last words for lane C, `plan.md`'s row and `done.md`, `vc-list.txt` (empty) for M4.7's merge, the
   cleanup of what §1 names.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **The owner's 15-minute rule (2026-12-09):** "In the future if it's more than 15 minutes waiting on me for an answer
  just proceed with the recommended one and log it": a question that waits on the owner more than 15 minutes gets its
  recommended (fail-closed) answer, built and logged in `internal/questions.md` and the status entry for review; a
  stop with no fail-closed option still waits.
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier runs
  across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker each
  count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; the orchestrator gives
  each agent its share in every briefing and watches `pgrep -c java`. **One `run_tests.py` runner at a time.** A
  mutation lane keeps its Viper in a private `--vpr-dir`. **Run every lint with `CERASTES_JOBS=1`.** **No-Silicon
  probes go through the regeneration hook** (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`).
  If the desktop dies, resume with `--resume`. **The owner's rule (2026-12-16): "if you kill a run make sure that you
  cleanup everything"**: after any stopped or timed-out run, check `ps` for its z3/java and kill the process group; run
  direct Silicon under `setsid` or GNU `timeout`; budget by memory too (about five `strcmp`-heavy runs at once on 29
  GB). The watchdog in `internal/pending/m4.6/s3/` (`watchdog.sh`) kills orphaned provers: start one per session
  (its argument is its life in seconds: a session that spans days restarts it; session 9's ended unnoticed),
  stop it at the close.
- **The machines since 2026-12-22 (the owner moved the work to a new workstation; this bullet wins over every older number, in this
  file and in the plans):** *this workstation* (32 threads, 58 GB, `/home/matt`; read `/home/mborland` as `/home/matt`): at most
  **20 concurrent verifier runs across all sessions and agents together, or 10 `strcmp`-heavy ones**; where a plan says "12 minus
  `pgrep -c java`", read 20. *The old computer* (`mborland@192.168.1.167`, 16 threads, 31 GB) is a permanent test machine: the
  bullet above holds there (12, or 5 heavy), in a lane of our own, never in the owner's checkouts. *The box* as before.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` per worktree; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint). Only the orchestrator calls the advisor. Agents write reports to `build/<session>/<role>-report-<n>.md` too.
  Replace an agent at about 350k tokens of context, from its state file; brief a fresh instance per phase of a large
  part. Auditors cannot write files: they write their report to a scratch file and hand back its path, the verdict and
  the blocking list. **Give each pin set to one agent** (session 5 asked two test-mutators for the same re-read pins and
  got an exact duplicate).
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks;
  the rest at the close, each in full: whether it is fail closed or unsound first, the facts, every option with its
  consequence, a recommended default. **Never the question dialog (`AskUserQuestion`): it blocks the whole session
  until answered** (session 7 lost seven hours to one at 05:43Z while the owner slept). Always, present or away: a push
  notification, the question in text in the session, a 15-minute background timer (`sleep 900` with
  `run_in_background`), work on meanwhile; at the timer, build the recommended fail-closed answer and log it (the owner,
  2026-12-19: "I still like the push notifications ... I just want them to expire after 15 minutes").
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it) and is shared with others'
  CI (its load reached 1,300 on 2026-12-17/18 and 1,500 to 2,600 on 2026-12-19 from 29 drone containers: choose the
  machine by load, not cores; check `uptime` and `free -g` first; the owner, 2026-12-18: in the uncapped window use as
  many jobs as memory allows, not just 24, always under `docker run --init --memory <n>g`: S11 filled the box once; 2026-12-19: more than 24 at the weekend if the load is low; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s); the recipe:
  `internal/pending/m4.6/s6/briefings/full-check.md` (a bundle into the session's own lane, never another's; `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`);
  clean up wherever it ran.
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own; the EDG suites on the box by
  `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never rebase or force-push; the
  upstream merge is M5b's (question 579); the owner pushes. An EDG change in a side session is a stop.
- **vlibc:** edited only in its working clone `/home/mborland/Documents/cerastes/vlibc`, by one owner at a time; a
  build against an unpinned vlibc with `CERASTES_VLIBC_SRC` only in a cerastes worktree of its own; commits local and
  without attribution; the owner pushes vlibc before a cerastes commit that pins it (`scripts/vlibc_tree.py check`).
- **Audits and commits by snapshot** (`internal/notes/process.md`): each item's snapshot cut through a temporary
  index, its audit on an audit worktree (`git worktree add --detach`, `third_party/*` and `build/edg`, `build/tools`
  symlinked to the main worktree's, the frozen binaries and a `build/env.sh` pointing at them). A lint audit's oracle
  is the base lint. Audits first, the mutation lane after. A cut script builds the commit object, the assembled tree is
  checked in a detached checkout (`scripts/format.sh --check`, `run_tests.py --check-headers`), then it lands.
- **Proofs of a reworded refusal:** `rejections.py --base` sees tag and line only; compare the raw outputs of every
  rejection run (`internal/pending/m4.5f5/s4/tools/rejtexts.py`; `internal/notes/process.md`).
- **Worktrees and builds:** each execution session works in its row's worktree, serializes builds with `flock
  build/<row>/build.lock cmake --build build/cmake`, and freezes binaries per proof.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes; a
  retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature; a new
  `.inc` under `src/` keeps its `git add -N`.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` (its last block, "From S16", the newest), `internal/notes/s14.md`, `s15.md`, `m4.8.md`, `m4.7.md`, `s12.md`,
`s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. M4.6's "Not built" list with its homes is record 0075's; what M4.6's sessions 10 and 11 and
M4.7 carry is in their branches' handoffs. On this branch's code:
- **Question 671** (fail closed) until Commit 3 lands: some wrong programs outside the suite end in the internal check.
- **Unsound in principle, stated:** two files can hold one `static` structure (question 726, found by M4.7: the page is M4.7
  session 3's, the fix M6's contract manifest); a program's own text that reads a configuration macro (question 667: built in
  M4.6, in `main` since `ff30f999`, here after Merge M).
- **What S16's lanes leave** (fail closed; `m8.md`, "From S16"): two arguments that can each cover one result end in the internal
  check; three calls of a function without a body on real cells take two minutes (789).
- **Rule P's homes** (fail closed, M8): a `pure` application mapped to its callee's atoms; the stated forms `n >= 1` and
  `owns(**pp)`; an ordering stated by atoms; a designation through a loaded pointer whose links are tied.
- **Question 668's listed limits** (exit 3, fail closed; record 0075 item 9): a pointer-local copy that is assigned, has its address
  taken or is copied again; a place through a loaded or global pointer; a structure with an array member lent whole; an owned range
  lent to a `reads_range` callee beside another read of the field; a `cerastes_live` site; a callee that keeps a read cell; two
  places lent in one call with no group; a slow wrong `strcpy` pair.
- **S11's false alarms left with M8** (`m8.md`, "From S11").
- **The lint** (lint layer only; `m4.8.md`): Audit QL2's D1, D2, N1; two parked tests; the grouping pass (your answer 659); the read
  chains' range arms and the `offset_of == 0` terms (S11); S16's list.
- **Part M:** `argv[i]` outside `main` fails `lifetime`; the argument strings are not modelled (581).
- **The checker crashes** on an `ensures` nested about 205 levels deep in an ordinary function.

## 6. Process notes

`internal/notes/process.md`. From this session: [a rule that drops something on the caller's side needs one question before code:
who holds it where the drop's reason is TRUE? It found the plan's rule unsound]; [an audit of a changed rule must also attack the
older readers the rule now leans on: that found a six-week-old unsound form]; [a new category rule needs the correct program whose
callee is right to keep, and the one whose path does not return]; [never export `GIT_INDEX_FILE` around a `git diff` of another tree:
new files vanish from it; compare the result with the proved tree]; [a mutation battery is run again when the audited build is
replaced].

## 7. Acceptance

By the plan's §7: Commits R, 1 and 2 done with their audits passed. **Open for session 2:** Commit 3; 793's condition (lane A's
mutation survivors at the changed rows closed); the full check green once after the last code change; the close.

## 8. Questions for the owner

**794. Do you want the two unsound fixes on `main` before session 2?** *Soundness:* `main` today reports some wrong programs as
verified (questions 727 and 792: only contracts of functions without a body, with an `owning` argument the result may be). `s16` has
both fixes. *What is not done:* the full check has not run on `s16`. What ran: every changed program and new test, a whole
regeneration that changes nothing outside the lists, the self-test and the lint. The options:
- **(a) Wait for session 2 (recommended, and the default):** `main` takes `s16` after a green full check, a day or so later (session 2
  merges `main` into `s16` first).
- **(b) Take it now:** `main` moved to `ff30f999`, so this is a merge, not a fast-forward: two documents conflict, no code. Say so
  and session 2 does the merge first; you then fast-forward `main` to `s16` and push. The holes close sooner; no full check has run on
  either side of that merge, so if it finds a red test, `main` is red until session 2 fixes it.

**789 is taken by default, yours to change** (`internal/questions.md`): three calls, in one caller, of a function without a body on real
cells take 121 s against the plan's 60 s limit. (a), taken: the fix stays, the program is parked and listed for M8. (b): refuse such
declarations; sound, but it rejects every correct program of that shape.
