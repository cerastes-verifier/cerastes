# Handoff after M4.6 session 6 (2026-12-18/19): Commits 6, 7 and 8 (Parts C2, P and H), the nightly CI split, the macOS harness fix, question 649's pins, the side session merged; next: M4.6 session 7 (Part M, Commit 9)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.6 Chars and strings** (`.claude/plans/m4-6-chars-and-strings.md`, approved 2026-12-15; record 0075 wins over the
plan) builds the string atoms, string literals and `const` arrays as read-only storage, vlibc's `<string.h>`, heap
`char` buffers, `main(argc, argv)`, three VeriFast ports and the tutorial chapter "Strings". **Session 6** committed,
on the branch `m4.6`:
- `0190b331`: the harness self-test on macOS (CI run 50332903393: `NothingLeftBehindTests` read a zombie as alive
  without `/proc`).
- `b0c98f71`: the nightly full check in parts (your answer 650; decision 0016 item 15): `CERASTES_CHECK_PART`
  (`static`, `tests-K-of-8`, `long`), 9 jobs per macOS and Linux profile at night, the default `check.sh` unchanged.
- `5d548ed7`, **Commit 6** (Part C2, record 0075 item 11): `const` arrays; a global or `static` one is a read-only
  block held at `write / 2`, with per-holder groups; the lint's read-only rules (Audit CL3's blocking item fixed).
- `47b187d3`: question 649 (an element atom `s[k]` is a range of one cell: a literal argument for it is accepted; no
  encoder change; record 0075 item 10 (m)), its 36 pins, the one-past literal, two slow forall twins to the long tier.
- `ae5359e0`, **Commit 7** (Part P): the ports of VeriFast's `strlen.c`, `memcpy.c`, `memcmp.c`.
- `b6950935`, **Commit 8** (Part H, record 0075 item 16): heap `char` buffers, `calloc`'s zero row, literal counts
  (your 652), a string root; `own_payload_reject_string.c` re-expected (your 651); the lint's grouping fix.
- `f052b35b`: `string_memcpy_string_wrong.c` to the long tier (it timed out twice; 98 s on a quiet machine).
- `881d78ed`: two `strcmp` long-tier twins get `// timeout: 1800` (your answer 653).
- `54621782`: the merge of `main` (your side session of 2026-12-18, `9453aa23` to `6379a84b`: every file query the
  program steers refused, handoff §8 question 2 of session 5 closed without an EDG change).
**6 of 10 sessions used** (question 627: ten accepted). Session 7 is Part M (Commit 9), session 8 Part D (Commit 10)
and the row's close, as the plan's §6 has them.

## 1. State

- **Git.** Branch `m4.6` (worktree `.claude/worktrees/m4.6`) = `main` (`6379a84b`, pushed by you with the side
  session) + session 6's eight commits and the merge, `54621782` at the code's end, then the close. Nothing of session 6
  is pushed. `main` has moved, so `merge --ff-only m4.6` works only because `m4.6` now contains `main` (the merge).
  The side session's branch `side-has-include` and its worktree `.claude/worktrees/side-has-include` are yours: not
  deleted (merged into `m4.6`; delete them when you like).
- **The full check** at `54621782` on the box (`CERASTES_LONG=1`, 80 jobs, 1 h 38 min): red only on three Silicon
  timeouts at 900 s of Part V's `strcmp` long-tier twins (`string_cxx_strcmp_wrong.cpp` [c++20],
  `string_strcmp_equal_wrong.c` [c23, c++20]); 29,631 passed, 3 failed, 12 skipped. Your answer 653: their timeouts
  raised to 1800 s (`881d78ed`), no rerun. `check.sh` stopped after the tests step, so the VIR self-test, the corpus
  lint, the token table, the walker oracle and the docs did not run in it (each ran elsewhere this session on the
  merged or the H build, but for the token table and the walker oracle: `internal/pending/m4.6/s6/status-details.md`).
  **So the last green full check is session 5's at `dc7d606b`**; the next session's full check is the first over all of
  session 6. A local run of the three on the merged build after the raise (`--long`, quiet workstation) passed all three within 459 s. Your side session works on the merged tree: its 58 test runs and `SystemFixtureTests` passed in
  that check; its refusal refuses none of this session's tests.
- **CI.** Run 50332903393 (your push of `cfe85aa1`): macOS failed in the harness self-test (fixed by `0190b331`, not
  yet run there); Windows green; Linux (the PR tier) red after **5 h 57 min of the 6 h job limit**, on one 300 s
  timeout (`tests/memory/negative/forall_not_loop_allsame_inverted.c` [c23], Commit Q's, unchanged since): §8 question 3. Run 50396755079 (your push of `6379a84b`) will fail on macOS the same
  way (`0190b331` is not on `main`). **None of sessions 3 to 6's tests has run on macOS yet.** The nightly split has
  never run on GitHub: its part durations are estimates (each test part about 2.5 h of a 6 h limit).
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged (the side session needed no EDG change).
- **Machines.** This workstation: the session's worktrees, freezes, refs, scratch and scratchpad deleted; no process,
  no container of the session's; zombies 0; disk used/free 258/176 GB before, 264/170 GB after. The box: `m4.6-s6-check` removed, no other of ours; the
  bundles, ref and logs deleted; the lane `~/cerastes-e1e2/base` at `54621782`; zombies 0; 346 GB free.
- **What session 6 left:** record 0075 items 10 ((l) the side session's, (m) question 649's), 11, 16 amended; record
  0016 item 15; `internal/questions.md` 647 to 653 (647 and 648 the side session's; 651 and 652 were session 6's 647
  and 648, cited so in some comments: the concordance line there); `internal/notes/m4.6.md` "Session 6";
  `internal/pending/m4.6/s6/` (`c2/`, `649/`, `p/`, `h/`, `ci/`: designs, every audit report, proofs, reports;
  `status-details.md`).

## 2. Owner steps

1. **Merge and push:** on `main`, `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.6`, then push
   `main`. If the main checkout has an uncommitted edit, put it aside first (`git -C ... checkout -- <file>`).
2. **Review** `internal/questions.md` 649 to 653 ("M4.6 session 6"): 650 to 653 are your answers; 649 was settled with
   the advisor.
3. **Answer §8** (or let each default stand).
4. **Start M4.6 session 7:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M4.6, session 7, Part M (.claude/plans/m4-6-chars-and-strings.md
   §6; internal/handoff.md §3)`.

## 3. The next session's first steps

- **CI first:** the run of your push (`gh run list --branch main`). It is the first macOS run of sessions 3 to 6's
  tests and of `0190b331`, and the nightly after it is the first run of the split (decision 0016 item 15). Watch: the
  harness self-test on macOS; every part's duration (a part over 4 h: raise N in `scripts/ci_toolchains.toml`'s
  `[parts]`; over 6 h it is cancelled, reporting nothing); the `static` part's token table (its corpus is a
  Silicon-free regeneration, run here once by hand); C1's `lit_*` and Part H's `heap_char_*` tests on macOS; vlibc's
  `<string.h>` through the driver. A red job is fixed first.
- **Read:** the plan's §6 (Part M), record 0075 item 17 with "The load of `argv[i]`" (question 596, `ARGV_LIVE`), item
  18, `internal/notes/m4.6.md` "Session 6", this file.
- **Part M's audit comes first:** record 0075 item 17 says the auditor reads its soundness argument (`ARGV_LIVE`: an
  uninterpreted function, one `program_start` row, a disjunct in the load row of a loaded pointer, only in a program
  with this entry) and the lint rows that pin `ARGV_LIVE` to `program_start` and the load row, before the code.
- **The baseline** at the branch tip into `build/m4.6/s7/base`, from a side worktree of the tip (session 6's recipe:
  `internal/pending/m4.6/s6/briefings/edg-backend-base.md`).
- **Then Part M** as the plan's §6 says (edg-backend, il-analyst, lint-owner, test-mutator; Audit M, 45 minutes; Commit
  9), and S61 (e)'s fixtures `s61_e_*` with it.
- **The lint's grouping hole (§8 question 1)** if you answer (a): a lint-owner closes it before Part M's lint rows.
- **Before every commit, lint the VIR self-test's Viper** (`build/cerastes-vir-selftest <dir>`, then `lint_viper.py
  <dir>/*.vpr`) and the regenerated corpus (`lint_viper.py <regen dir>`), as `check.sh` does; **never pass `--help` to
  `cerastes-vir-selftest`** (it takes any first argument as its output directory: two agents wrote 9,200 files into
  `./--help` in session 6).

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
  GB). The watchdog in `internal/pending/m4.6/s3/` (`watchdog.sh`) kills orphaned provers: start one per session,
  stop it at the close.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` at a time; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint). Only the orchestrator calls the advisor. Agents write reports to `build/<session>/<role>-report-<n>.md` too.
  Replace an agent at about 350k tokens of context, from its state file; brief a fresh instance per phase of a large
  part. Auditors cannot write files: they write their report to a scratch file and hand back its path, the verdict and
  the blocking list. **Give each pin set to one agent** (session 5 asked two test-mutators for the same re-read pins and
  got an exact duplicate).
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (a push notification, then the question, as above); the rest at the close, each in full: whether it is fail closed or
  unsound first, the facts, every option with its consequence, a recommended default.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it) and is shared with others'
  CI (its load reached 1,300 on 2026-12-17/18; check `uptime` and `free -g` first; the owner, 2026-12-18: in the uncapped
  window use as many jobs as memory allows, not just 24; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s); the recipe:
  `internal/pending/m4.6/s6/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`);
  clean up wherever it ran.
- **The EDG fork:** edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the owner's); a
  build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own; the EDG suites on the box by
  `internal/notes/side-sessions.md` lines 59 to 125, never beside a box full check; never rebase or force-push; the
  upstream merge is M5b's (question 579); the owner pushes. An EDG change in an M4.6 part is a stop (the plan's §9).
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

`internal/notes/m8.md` (its last blocks), `internal/notes/s14.md`, `internal/notes/s15.md`, `internal/notes/m4.8.md`,
`internal/notes/s12.md`, `internal/notes/s13.md`, `internal/notes/s9.md`, `internal/notes/m5.md`,
`internal/notes/m4.5f3.md`. M4.6's own "Not built" list with its homes is record 0075's. `internal/notes/m4.6.md`
"Session 2" to "Session 6" hold what later parts must know. From session 6 (all fail closed but the first;
`internal/pending/m4.6/s6/status-details.md`, "Limits listed"):
- **The lint compares some trusted rows with their grouping parentheses dropped** (§8 question 1): fixed for every
  counted heap view in Commit 8 (it was open in the `int` views since M4.5e2); still open for the `alloc_struct`
  views' two-binder rows (204 regrouped mutants accepted), `copy_arr_<t>` (169, by design `norm_viper` there) and the
  one-cell views' first clause; about 55 other `norm_viper` comparisons not probed. Not a wrong verdict: the encoder
  writes the right rows; the lint, which is there to catch an encoder that does not, would miss a regrouping.
- **Internal errors (exit 3):** a literal lent past its extent to a callee that itself holds a literal (Audit 649); a
  group kept inside a loop body (M8); a pointer local tied to a `const` array passed to a function that holds it (M8).
  With three literals held a past-extent lend can time out (Audit 649).
- **Part H:** a zero row needs a ground term after a store (`calloc` then `p[0] = 'a'; strlen(p)` fails `out-of-bounds`:
  an over-rejection); under `--strict-init` a counted character `malloc` cannot be received (as for `int`); the calloc
  guard checks the size parameters' positions, not the routine's parameter count (no such routine exists).
- **The lint, listed:** a group's bytes trusted (the encoder's); a loop that must carry a group not pinned; the lend
  row's `assert false` placement; a malloc view's lead sentence before `; typed view:` not read; the empty-`if` rule
  accepts two other whitespace spellings (no soundness weight); views of `short` and `unsigned` have no test.
- **Older (sessions 3 to 5):** `__has_embed("f" limit(M))` with `M` a macro hangs the front end (the side session; not
  chased); `my_strlen("abc" + 4294967296)` hangs it too; long literals are slow (256 bytes: 30 to 41 s); a folded
  `K[c]` only at a single integer constant; the lint's limits in record 0075 item 14's 597 block; two branches of the
  macro channel's classifier without self-test cases; Audit V2's notes N2 and N8; `walker_oracle.py:1921` can orphan a
  front-end child; question 628's positions in some linemarker shapes; V2's five unevaluated positions;
  `/usr/local/include` is read only through containers here.

## 6. Process notes

`internal/notes/process.md`. From M4.6 session 6: [an audit that finds a lint hole should check whether the same hole
is older than the part (re-read HL found the `int` heap views open since M4.5e2)]; [a resumed agent's second
hand-back can be refused: read its report file, or rerun the one probe yourself]; [cut each commit from a snapshot
ref with a tree-id guard and land it through a detached checkout (`format.sh --check`, `--check-headers`,
`check_parts.py verify`): six commits landed this way without a stray file]; [a merge of `main` after a side session:
both sides numbered questions 647 and 648 and an amendment (l); the side whose number is in a diagnostic keeps it;
count every citation (`src`, `tests`, `scripts`, diagnostics) before choosing]; [the box's state before a full check:
the owner's side session may hold it]. **For the owner to confirm (from session 5):** questions asked in text after a
push notification, with a 15-minute timer, instead of the dialog (651 and 652 this session; you answered in minutes).

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`. The plan's
Parts M and D each run one session later than its §6 says (question 645): session 7's acceptance is Commit 9 (Part M), session 8's
Commit 10 (Part D) with record 0075 accepted and the row closed.

## 8. Questions for the owner

1. **Close the lint's grouping hole in the rule families it still has?** **Not fail closed at the lint layer** (no
   wrong verdict: the encoder writes the right rows), on pushed `main`.
   - *The facts.* The lint (record 0067) identifies each trusted row the encoder writes. Several rules compare rows
     through `norm_viper`, which drops grouping parentheses, so a row that keeps the encoder's tokens and moves a
     parenthesis compares equal. Re-read HL showed it on the counted heap views (a regrouped zero row let a false
     assertion verify in Silicon); Commit 8 fixed every counted view (character and `int`). lint-owner-h2's survey
     (`internal/pending/m4.6/s6/h/lint-owner-h2-report-1.md`, last section): 204 regrouped mutants accepted in the
     `alloc_struct` views' two-binder rows (a regrouped `ensures` there would be false for every index), 169 in
     `copy_arr_<t>`, and the one-cell views' first clause; about 55 other comparisons not probed.
   - *Options.* (a) **Recommended:** a lint-owner closes them at the start of session 7, before Part M's lint rows
     (the fix is the exact comparison Commit 8 uses; regenerate the 373 mutants with `scripts/lint_mutate.py`'s
     `clause-regrouped` class over `scripts/testdata`, as that report's last section did; about 1 to 2 hours with a 30-minute
     audit read). (b) M4.8, with the lint's other listed limits. (c) Leave it.
   - *Recommendation:* (a): the lint is the only check of a trusted row. *If you say nothing:* (a), fail closed.
2. **Is a nightly of about 56 jobs right?** Not a soundness matter.
   - *The facts.* The split (`b0c98f71`) runs 9 jobs per macOS and Linux profile (8 test slices and `static`) on 5 Linux
     profiles, macOS and Windows: about 56 jobs a night, run in waves on a plan's concurrency limit. Each part is
     estimated at 2.5 h against the 6 h limit; nothing has run on GitHub yet.
   - *Options.* (a) **Recommended:** keep it and read the first nightly; lower or raise N in `scripts/ci_toolchains.toml`'s
     `[parts]` from what it shows. (b) Split only the reference profiles (`macos-27`, `ubuntu-26.04`) and run the other
     Linux profiles at the PR tier at night.
   - *Recommendation:* (a). *If you say nothing:* (a).
3. **The push tier nearly fills GitHub's six-hour job limit on Linux.** Not a soundness matter: a cancelled job reports
   nothing, so it cannot report a false green.
   - *The facts.* CI run 50332903393 (your push of `cfe85aa1`): the Linux job, which runs the PR tier
     (`CERASTES_CHECK_BASE`, a 1-in-8 sample of the Silicon runs), took 5 h 57 min of 360 minutes and failed on one
     300 s Silicon timeout (`forall_not_loop_allsame_inverted.c` [c23]). The nightly split (`b0c98f71`) covers only
     `schedule` and `workflow_dispatch`; a push of `m4.6` runs this tier and may be cancelled.
   - *Options.* (a) **Recommended:** give the push and pull-request jobs the same parts (`tests-K-of-N` of the PR tier
     beside `static`), a small change to `scripts/ci_profile.py` and the workflow, early in session 7; and move
     `forall_not_loop_allsame_inverted.c` to the long tier if it times out again. (b) Raise the PR tier's sample from 1
     in 8 to 1 in 16. (c) Leave it and dispatch the workflow by hand after a push.
   - *Recommendation:* (a). *If you say nothing:* (a), as a short first item of session 7.
