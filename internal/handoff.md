# Handoff after M4.5e2 session 2 (2026-12-03) — session 3 of M4.5e2 is next (Step 0, then Part C)

The next session reads this file after `CLAUDE.md`. **It is an execution session**, started with
`claude --agent orchestrator --model opus --effort xhigh` (the orchestrator is Opus at `xhigh`: the owner, 2026-12-04;
the soundness-auditor Fable at `xhigh`: the owner, 2026-12-03) in the worktree `.claude/worktrees/m4.5e2-s3`, and the
first message `M4.5e2, session 3, from Part C (.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md)`. The plan
holds everything specific to the row: the ensemble, the method, the box rule and the test budget, the survey facts,
the parts with their owners and proofs, the Flips and each agent's briefing. **Record 0065**
(`internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md`) is the rule text and is newer than the plan's
section 7: accepted for items 2 to 6 (session 1) and for item 11 as built (session 2, Part X); items 1, 7 to 10 and 14
were amended in session 2 (the edges of Part C, spike S52's facts) and stay filed; item 18 is amended and stays filed
(Part H1's). `internal/status.md` has session 2's entry first. This file adds what a cold start would otherwise have
to rediscover, and holds only what is live (owner, 2026-10-26).

**Session 2 did not do what the plan expected of it.** The plan put Parts X and C in session 2; session 2 built
Part X and closed there by the plan's split rule, so **Part C moved whole to session 3** and every later part is one
session later than the plan's section 9 says (D and E: session 4; H1: 5; H2 and H3: 6; H4: 7). The row stands at 2 of
5 sessions used.

**What session 3 needs here:** §1, §2, the rules of §4 and §6, §3's first two blocks ("M4.5e2's later sessions",
from session 2 and from session 1), and §8's standing answers, its subsections of questions settled in sessions 1
and 2 (468 to 505) and its last subsection. Before it briefs anyone it reads
`internal/pending/m4.5e2/s2/partC/README.md`.

**Consolidated on 2026-12-02, at M4.5e2's planning and at the owner's request** (it had grown to 3,059 lines):
§3 was regrouped by the session that consumes each note; §8's answered questions 287 to 443 became a digest.
**The file as it stood before that is `git show 9b785a0a:internal/handoff.md`**, with the owner's answers to
questions 438 to 443 written inline; the file at the planning's close is `git show b9a35f5c:internal/handoff.md`,
with the owner's inline answers to 450 to 465; the file after session 1 is `git show ac8e9027:internal/handoff.md`.
Older states: `git show 840576e6:internal/handoff.md` (before the re-plan of M4),
`git show 2e622c8f:internal/handoff.md` (before the planning of 2026-12-01),
`git show 2430529:internal/handoff.md` (the narrative of M4.5b1 to d2's splits; questions 65 to 187). Each note
keeps its origin in brackets. Session plans approved from M4.5b1a on are in `.claude/plans/`.

## 1. State

**After session 3's close: the EDG fork moved to the organization (2026-12-04, record 0066).** The owner moved
every cerastes EDG branch to `cerastes-verifier/edg-compiler`. A session pushed `cerastes`, 0003, 0004, 0007 and
0016, plus copies of 0006 and 0020, at the owner's explicit word. On `main`, the change's commit is documents and
scripts only: `.gitmodules` names the organization's fork, and `scripts/edg_tree.py` expects its URL. No pin moved:
`f0ed5525af` is in the organization's `cerastes`. What it asks of session 4:
- **Every older checkout needs the sync and fetch once**, before its first `check.sh` or `edg_tree.py check`:
  `git submodule sync third_party/edg && git -C third_party/edg fetch --prune origin`. This covers the box's lanes
  and their seed (`ship` sends only the superproject) and any worktree other than `m4.5e2-s3`. Without it, the
  guard fails with `remote.origin.url of third_party/edg is https://github.com/mborland/compiler.git, expected
  https://github.com/cerastes-verifier/edg-compiler.git`. The worktree `m4.5e2-s3` was fast-forwarded to that
  commit, synced and fetched in the same step; its uncommitted Part C tree was not touched.
- **Step 1's fallback restore** (below) is amended for this. The snapshot predates the change, so after the restore,
  six paths are checked out again from the branch tip.
- **Push order:** cerastes `main` only, since the organization already holds the pin. From now on an EDG pin move is
  pushed first, with `git -C ~/Documents/compiler push cerastes-verifier cerastes`, then cerastes `main`. Never push
  cerastes EDG work to the clone's `origin`, which is the owner's personal fork; its `cerastes` is frozen.
- **The full check was not run for this change** (the owner's choice). Session 4's full check, after Part C's
  commit, covers it.

**Read this first (after M4.5e2 session 3, 2026-12-03/04).** Session 3 built ALL of Part C (record 0065 items 7
to 10: pointer arithmetic, differences and orderings in annotations; a range atom at an offset; an atom on one
element; the quantifier's and the `pure` application's pointer argument at a constant offset), proved it,
had it audited in three rounds and three re-reads, and **did not commit it, for two reasons: (1) the full
check's Viper lint step refuses Part C's own emitted text in three older, reserved lint rules, and admitting
it is the owner's decision (question 532, §8's last subsection, first); (2) the last audit re-read (round
C-f) found that the rule taken for question 543 still rejects one form the tree before the session verified
(record 0065 item 10, "Open at the close of session 3"): fail closed, not fixed in this session. The full
check was NOT run** (the answer to 532 changes the tree, and so does the fix). **THE OWNER ANSWERED QUESTION 532 IN THE SESSION'S LAST DIALOG (2026-12-04, between 13:41 and 13:42 UTC): "Admit (Recommended)".** The answer came
after the close-out commit; by the advisor's ruling (544) no code was changed in this session after it: the
three patch pairs are applied by the next session, in the order of the steps below (1, 1a, 2).

- **Git.** Branch `m4.5e2-s3` (worktree `.claude/worktrees/m4.5e2-s3`), base `aeffe16c`. ON THE BRANCH: only
  record 0065's amendments (thirteen documents-only commits, `7f022d16` to `6dcad27c`) and the close-out's commit
  (status, this file, `plan.md`, the record, `internal/pending/m4.5e2/s3/`). **NOT ON THE BRANCH, in the
  working tree and in the local ref `refs/tmp/e2-wt09` (a whole-worktree snapshot cut after the close-out
  commit):** `src/` (the joined tree of Part C = `refs/tmp/e2-j46`: the lowering and checker `refs/tmp/e2-il79`
  with the encoder's final form, its gate open), `tests/` (143 new files with the doc examples, 10 removed, 4
  modified), `doc/` (the pages and 6 examples), `scripts/` (the lint: `refs/tmp/e2-lint50`, WITHOUT the three
  patch pairs), `internal/encoding.md`. Nothing is pushed. `refs/tmp/*` are local
  refs: a `git gc` does not remove them, a fresh clone does not have them.
- **What is proved about that tree** (each with its report under `build/m4.5e2/`, to be committed as
  `internal/pending/m4.5e2/s3/`): the joined proof against the base `aeffe16c` (on `e2-j45`, whose `src/vir`,
  `src/backend` and `src/driver` are byte-identical to `e2-j46`'s; `logs/e59-proof.done`: the VIR
  self-test's output of the base's 3,738 cases and the regeneration of 7,832 files byte-identical; the
  rejection corpus differs in exactly the 22 runs Flips C and question 501 name); the timed run of all the
  session's new and changed tests through `scripts/run_tests.py` (442 passed, 2 failed: one new file's Silicon
  timeout on a failing check, cut down and rerun: 12 passed; and 12 again after its last edit); the VIR
  self-test (4,079 lowering cases, 726 rejection cases, 0 problems); three audit rounds and three re-reads:
  no wrong program that the record accepts verifies; the last re-read's finding F1 is OPEN (below).
- **What is NOT done:** the fix of round C-f's finding F1; Part C's commit; the full check (`CERASTES_LONG=1
  scripts/check.sh`); the lint's audit
  read of the three patch pairs (held until the owner answers, so that it reads what is applied); Flips X2
  (the owner's 499: after Part C's commit); Parts D, E, H1 to H4.

**The next session's exact first steps** (it is "session 4 of the same plan"; it starts by finishing Part C):
1. Read the owner's answer to question 532 (§8's last subsection). The worktree and the refs above must
   still exist; if the working tree was lost, restore ONLY the uncommitted paths from the snapshot, in a
   worktree at the branch's tip: `git restore --source=refs/tmp/e2-wt09 --worktree -- src tests doc scripts
   internal/encoding.md` (not `.`: the snapshot was cut on the close-out commit `20ff83c9`, and this file,
   the status entry and `plan.md` were corrected in two commits after it); then, because record 0066 changed
   six of those paths after the snapshot was cut, `git checkout HEAD -- scripts/edg_tree.py
   scripts/test_run_tests.py tests/README.md doc/modules/ROOT/pages/dev/edg.adoc
   doc/modules/ROOT/pages/dev/building.adoc doc/modules/ROOT/pages/dev/index.adoc`; then `git status --short` shows
   145 untracked, 10 deleted and 24 modified paths, `git diff --quiet refs/tmp/e2-j46 -- src/` holds apart
   from the untracked `src/viper/selftest_cases43.inc` (compare it with `cmp`), and the lint equals
   `refs/tmp/e2-lint50`. Rebuild.
1a. **UNDER EITHER ANSWER, FIRST: round C-f's finding F1** (`internal/pending/m4.5e2/s3/auditor-report-C-f.md`;
   record 0065 item 10, "Open at the close of session 3": options (1), (2), (3) with their obligations). It
   is the session's first question to its advisor; (2) is the recommended default; (3) is the owner's (it is
   in §8's last subsection). The record is amended before the code; the acceptance criterion is the round's
   base-against-now table (`audit-C-f/tableA.txt`); it gets a short re-read of its own. With it: the code
   comments and the checker's message that say "exactly what the base did not accept" or "a pointer at an
   offset" for a form that has none (vir.h about L1234, check.cpp about L6475, lower.cpp about L29695); the
   same phrase in `internal/encoding.md` (edg-backend's file: stale by name); a dead branch in the
   self-test's `mu_row` helper. Add to the preflight: `scripts/check.sh`'s `VIR_CASES_MIN` (3,738 at the base)
   is raised to the self-test's new count.
2. **The answer is "Admit":** from the worktree root apply the six patch files of
   `internal/pending/m4.5e2/s3/lint/amount-patch/` with the one `for` loop of its README; run `python3 scripts/test_lint_viper.py`, `test_lint_mutate.py`,
   `test_lintcmp.py`; run check.sh's two lint commands over the tests' kept Viper and the self-test's output
   (0 refused expected: the session's last measurement, `internal/pending/m4.5e2/s3/lint/all3-a.txt` and
   `all3-b.txt`); THEN a soundness-auditor read of the
   lint's whole diff since `aeffe16c` (the session's rules P1 to P3, `lint_offset_calls`, `lint_offset_loops`,
   `quantifier_tie_problem`, the K grammar, the scalar tie's sign, and the three patch pairs: the
   application-guard pair's call-site gate first: it takes the next method call anywhere later in the body);
   fix what it finds; then the preflight and the ONE full check (locally unless the box is clearly faster:
   it was down from 23:18 to 07:45 UTC and rebooted; its lanes hold only early snapshots of session 3 and
   its containers are stopped); then Part C's commit by `git commit-tree` of the joined tree with the
   documents; then advisor checkpoint 3 and Flips X2.
3. (Not taken: the owner did not choose "keep the rules".) Had the answer been "keep", Part C would commit WITHOUT what the three rules refuse; that is new code
   (refusals in the encoder or the checker), a new audit read and a new joined proof: plan it as the first
   part of the session, from lint-owner report 6 item 5 (the exact contract shapes) and report 8 (R1).
4. Before either: re-read the status entry's deviations list (`internal/status.md`) and this block. The state
   log of the session is `internal/pending/m4.5e2/s3/orchestrator-state.md` (its last three sections and the
   list "PART C'S COMMIT STILL NEEDS").

**The state before session 3's work (as session 2's close left it; still true of `main` and of the full check's last green run):**

- **Git.** Local `main` and `origin/main` are as session 1's close left them and the owner merged them (`origin/main`
  `b5a1f9df`; local `main` `ac8e9027`, one documents-only commit ahead, not pushed). **The branch `m4.5e2-s2` holds
  session 2's work, six commits on top of `ac8e9027`:** `3d50a84a` and `6eb6eb61` (record 0065 amended before
  Part C's code and revised by spike S52; documents only), `9b2df1b9` (spike S52's 40 fixtures and the inventory's two
  sections), `315cbae4` (**Part X, Flips X**), the close-out `cf0b36a9` (status, this file, `plan.md`,
  `internal/pending/m4.5e2/s2/`) and its corrections commit (the same files). Nothing is pushed. **The branch `m4.5e2-s3` and the worktree
  `.claude/worktrees/m4.5e2-s3` were made from that tip for session 3** (source only: the submodules need
  `git submodule update --init --reference` against the main checkout's stores, then `silver` inside Silicon, then
  `scripts/bootstrap.sh`, as session 2 did; about four minutes on this workstation).
- **The tree:** **the full check is green on Part X's commit `315cbae4`**: `CERASTES_LONG=1 CERASTES_JOBS=24 scripts/check.sh` on the box, exit 0, 19,050 tests passed, 0 failed, 12 skipped (session 1: 18,978; the 72 more are the runs of the 52 files session 2 added), the Viper lint clean over 7,832 and 3,738 files, the VIR self-test 3,738 cases and 641 rejection cases with 0 problems, and both lines `check.sh: all green` and `check.sh: long tier: ran (CERASTES_LONG=1)`; 1 h 40 min at 24 jobs (the log: `~/cerastes-s8/p-ubuntu-26.04/check-m4.5e2-s2-x.log` on the box). The close-out commit changes only `internal/` and `plan.md`. No check ran on macOS (the
  Mac's copy is frozen; the project lives on the Linux workstation since 2026-12-03); the session's 52 new test
  files (12 for Part X, the 40 spike fixtures) ran once on this workstation, on a build of exactly `315cbae4`: 76 runs
  passed, 0 failed (the same 72 runs the full check counts for them and the harness's four `canary native-ok`
  lines; native compiles with clang 21 and GCC 15).
- **Built:** everything in `plan.md`'s Done table, and of M4.5e2 (record 0065):
  - **items 2 to 6 (session 1):** pointer arithmetic, differences and orderings in code; the one-past-the-end clause
    of a plain dereference's `permission` row (Flips P); the pointer updates.
  - **item 11 (session 2, Part X, Flips X):** before a call, for each argument whose callee parameter is a pointer to
    a structure, and before a `return` of one, an explicit `permission` row ("passes `&p[n]`, which may point outside
    the structures this function holds"); uniform. The Viper of 425 existing test files changed by additions only,
    and every one was re-run with its outcome unchanged.

  In annotations every form of pointer arithmetic is still rejected: that is Part C's. The encoder's gate
  `kPointerArithmetic` reads `!cx_.contract && !cx_.annotation`; Part C's own gate `kPointerArithmeticAnnotations`
  exists only in the saved patch. **No wrong program that verifies is known**, after session 1's four audit rounds
  and session 2's round X with its closing read.
- **Not built, in the plan's order:** C (annotations), D (loops; Flips D1), E (global initializers with an offset),
  H1 to H4 (the heap). **Sessions, one later than the plan's section 9: (3)** C; **(4)** D, E; **(5)** H1; **(6)** H2,
  H3; **(7)** H4.
- **Sessions used against planned** (`plan.md`, "Against depth", rule 3): **2 of 5** (likely 6 to 7), with A, B and X
  built where A, B, X and C were planned: about half a session behind. By the plan's rule the owner is asked at the
  close of a tenth session; nothing is asked now.
- **The Viper lint** is unchanged since Part W (`scripts/lint_viper.py`, md5 `aa1469078ea236105ae3cf3144f5f195`):
  Part X's rows lint clean on their real text. `scripts/test_lint_viper.py` gained `PartXRowTests` (8 tests, 1,498
  in all) and `scripts/testdata/part_x/`. What session 2 found for S9 is in `plan.md`'s S9 row.
- **The ensemble, the box rule and the method** are the plan's (sections 2 to 4). **The box rule** (outside 21:00 to
  05:00 UTC everything together uses at most 24 jobs; no cap inside) was given through Sunday 2026-12-06; a later
  session keeps the cap until the owner says otherwise. `scripts/box_lane.sh quota capped|window` switches the
  per-lane table; session 3 writes its own `build/m4.5e2/box.env` (session 2's is in
  `internal/pending/m4.5e2/s2/box.env`: read it, do not use it).
- **The box:** the six lanes `~/cerastes-e1e2/{base,il,edg,work,lint,audit}` (containers `cerastes-e1e2-<lane>`,
  image `cerastes-e1d:26.04`) are live and keep their names for the rest of M4.5e2; session 3's Step 0 ships its own
  base to each. Session 2 removed its own outputs from every lane (about 5 GB; the disk stands at 571 GB used of 874 GB) and left each lane's checkout at one of its snapshots, with no local change. The full check's container is `cerastes-fullcheck-ubuntu-26.04` over
  `~/cerastes-s8/p-ubuntu-26.04`. The box's own clock reads UTC+1. Another tenant loads it (load 4 to 90 during
  session 2): a time that decides anything is measured alone, with `uptime` beside it.
- **This workstation** (Ubuntu 26.04 x86-64, 16 threads): the worktree `m4.5e2-s2` holds a native build; `/tmp` is a
  15 GB tmpfs with a per-user quota (§3, first block).
- **CI:** recorded only (question 176, the owner's). **vlibc** `6e41fbe` (Part H4 changes its header), **vlibm**
  `1e6982e`, the website and **the EDG pin** `f0ed5525af` are unchanged.

## 2. Owner steps

1. **Merge `m4.5e2-s2` into `main` and push** (a fast-forward of the branch's commits on `ac8e9027`; `ac8e9027`
   itself is not pushed yet either). Never reset or rebase. If the git client auto-stashes on a merge or a pull,
   commit or discard any edit in the main checkout first: an earlier auto-stash silently dropped a section of this
   file.
2. **Start session 3 of M4.5e2:** `claude --agent orchestrator --model opus --effort xhigh` in the worktree
   `.claude/worktrees/m4.5e2-s3`, first message
   `M4.5e2, session 3, from Part C (.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md)`. A session started
   near 17:00 UTC has its last eight hours inside the box's uncapped window; session 2 started at 14:35 UTC and
   ran wholly under the cap (its full check took 1 h 40 min at 24 jobs).
3. **Answer, when convenient, the questions of §8's last subsection.** New from session 2: **499** (the internal
   error that remains through a by-value structure's pointer member: M4.8, or a flip of its own at the start of
   session 3), **501** (four pins of session 1 that Part C lifts and the plan's pre-approved list does not name:
   needed before Part C's tests are final) and, for review only, **497** (a line that now carries two
   reports) and the one `expect:` correction of a new test. Still open from session 1: **460** (needed before Part
   D, now session 4), **453** and **454** (before Part H1, now session 5), **462**. Each is fail closed either way
   and has a recommended default.
4. **Review, when convenient, the questions settled with the advisor** in session 2 (487 to 505, §8) and in
   session 1 (468 to 486); each stands unless you write otherwise.
5. **Run, if you agree, the cleanup script** `internal/pending/m4.5e2/s2/cleanup.sh` (a dry run by default; `--run`
   to act), after the merge. It removes session 2's worktree and branch, and session 1's if they are still there;
   everything else session 2 made and no one needs (its lane outputs on the box, its bundles, its audit worktree) the
   session removed itself. Session 1's script (`internal/pending/m4.5e2/s1/cleanup.sh`) lists what earlier sessions
   left and has not been run: `git worktree list` still shows their ten worktrees. Nothing live is touched.
6. **Say when the box rule ends or changes** (assumed through 2026-12-06 and kept afterwards until told otherwise).
7. **CI** (question 176): unchanged.
8. **Later, when the session that builds Part H4 closes:** vlibc's header will then use two specification
   functions that exist only in the cerastes commit that declares them, so cerastes is pushed first, then
   vlibc's CI moves its `CERASTES_COMMIT` and vlibc is pushed. That session's handoff repeats this.

## 3. Open notes, by the session that consumes them

One note per bullet, its origin in brackets (session and audit item). The notes that M4.5e2 consumes are in
`.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`, section 15, and are not repeated here. `plan.md`'s table
"Where each form deferred to M4.5e2 lives now" and its M8 entries "The tail of M4.5e2" and "From M4.5e2's plan" are
the authority for where a deferred form is built. The section as it stood before this consolidation is
`git show 9b785a0a:internal/handoff.md` §3; the reports the notes cite are under `internal/pending/` or, where a
note names a session worktree's `build/` directory, in a worktree that may be gone by now.

**M4.5e2's later sessions: from session 2 (2026-12-03; record 0065 as amended; `internal/pending/m4.5e2/s2/` has every report named here)**
- **Part C is next, and part of its work exists, unaudited and off the branch** (`internal/pending/m4.5e2/s2/partC/README.md` says what is there and how to take it up):
  - **The encoder's half, behind a closed gate** (`encoder-half-e2-edg30.patch`, 847 lines added to `src/backend/encode.cpp`; the snapshot `refs/tmp/e2-edg30`, and `e2-edg30o` with the gate open). With the gate `kPointerArithmeticAnnotations` false it changes nothing: `rejections.py --base` identical and all 7,808 regenerated programs identical to the baseline before Flips X. It was built ahead under the plan's "work ahead" rule and read by no auditor: audit rounds C-a and C-b read it with the lowering. Its reports are `edg-backend-report-2.md` (the site table, findings F1 to F12), `-3.md` (item 7's sites; section 5: what stands behind each refusal once the gate opens) and `-5.md` (items 8 to 10; section 0: the offset's interim shape; section 4: the gate table; questions Q1 to Q7).
  - **The offset has no VIR slot yet.** The encoder keeps a range atom's offset in a side map and refuses every atom with an offset at the end of `finish_atoms` ("has no lowering yet"). The il-analyst's first sub-step of Part C defines the VIR shape and **makes every consumer of a range atom that is keyed by the parameter alone read the offset or fail loudly** (the partner tests, the call rows, the return rows, the framing interval, the loop's range place, the markers, `owning(n)`'s merge) before the encoder passes one: spike S52 (a) showed that Silicon is no backstop for a pair of partners at different offsets (record 0065 item 8). The mutation of that sub-step is the offset dropped at one consumer.
  - **What has nothing behind it in `check.cpp` once the gate opens** (reports 3 and 5): a function's `decreases` (the checker cannot tell it from a `requires`), a non-parameter base of the value form in a contract, `&m[k]` of a row pointer as a value, the forms inside a count or an index, the lowering's partner match, its `owning(n)` merge and its tie of two quantifier arguments over one root. Each gets a `check.cpp` rule or a loud lowering site with a case in Part C's first sub-step (the plan's method, item 2).
  - **Tests written ahead, never run:** 16 files for item 7 (`partC/tests/`, with their registered rows and the rows their author is unsure of in `test-mutator-report-2.md`) and drafts for items 8 to 10 (`partC/tests-c-draft/`, with a README). They were kept out of `tests/` because they fail until Part C is built.
- **The edges of Part C are settled in the record** (items 1 and 7 to 10, "Amended before Part C's code"; questions 490 to 496 and 502): Part C opens a `requires`, an `ensures`, a loop invariant and a `check`; a loop measure and a function's `decreases` open with Part D (sub-step D5); in a contract the value form's base is a pointer parameter; `p - k` bases, `owns(*(p - i))`, `live` of an element, a row pointer at an offset and a `pure` function's own contract stay rejected, each with its home. The encoder's seven small questions (report 5: `k + p` as a base, a negative constant offset such as `&p[-1]`, `owns(p[0])` against `owns_range(p, 1)`, C++'s `&*(p + 1)` as an argument, a global array plus a constant in a `check`) go to the advisor in session 3's first batch; each default is a rejection.
- **Spike S52 is done; every row took its expected branch** (record 0065's table; `internal/il-inventory.md`, the last two sections; 40 fixtures `tests/viper-smoke/memory/s52_*.vpr`; three mutant files that model a WRONG lowering and verify a false claim are kept outside the tree, `internal/pending/m4.5e2/s2/s52/mutants/`). For Part C: two quantifier arguments over one root need the tie with both offsets (record item 10). For Part D (record item 14, facts not yet rules): a written range atom's amounts conjunct is guarded by a non-empty range; its conjuncts stand under the "not automatic" test or it double-counts against the formal's range place; `inc_all`'s off-by-one twin fails once only if the function requires `n >= 1`; not run: a written range atom under a guard, at an offset base in a loop, two written atoms of one block.
- **The lint and Part C** (`lint-owner-report-5.md`): the unchanged lint refuses every offset row of the S52 fixtures at one rule (`range_atom_row_problem`: "the range does not start at `offset_of(X)`"; ten other sites hard-code the zero form) and admits the rest of the new shapes without reading them. Its size estimate for Part C: 250 to 350 lines for the contract rows, 450 to 700 with the rules that tie the shape line, the partners, the read class and the two-class tie. **The lint's boundary is settled with the advisor (question 505, §8):** a second, separately pinned production for a range that starts at `offset_of(X) + K` is record item 25's planned shape, on three conditions (the zero form's branch byte-identical and no existing file newly clean; the ten hard-coded sites compared first with the plan's offset-zero list of owner rules, which stay untouched; a rule that needs one of those goes to the owner). **Session 3's default scope for Part C's lint** (the lint-owner's recommendation): the contract rows, plus the rules that tie the partners' offsets and the two-class tie; the other new shapes it leaves unread are pinned as `test_listed_admission_*` for S9.
- **Part X as built, and what it left** (record 0065 item 11): the explicit row is uniform and the flip was additions only. Left, each fail closed: the internal error through a by-value structure's pointer leaf (question 499, the owner's); the older `gw(&v[c ? 1 : 0])` exit 3 (question 500, M4.8); the two-report shape (question 497, for the owner's review); **the quantified row has no failing test**: its failing path is reached from C only through a loop-assigned pointer with other errors on the line (the audit's probes `x18`, `x27`, in `audit-X/`), and Part D's items 12 and 13 change those rows, so the pin is written with Part D; a stale comment at `struct_pointer_rows` in `lower.cpp` about `void *` parameters (audit note 10: fix it in Part C's first sub-step; it was left so that `lower.cpp` stayed byte-identical to the snapshot the flip proof ran on); unread by Part X: the pure-function `Apply` path and `wf_method` (no C program passes a structure pointer to a `pure` function today).
- **For Part D's facts** (question 460): a loop-assigned `int *` passed to a function or returned, in a correct program, gives a false `lifetime` and then an `internal` row (exit 3; the audit's probes `x24`, `x25`; older than this session, unlisted before it).
- **This workstation** (the owner's move of 2026-12-03): where the plan says "the Mac" for a local compile, it is this machine; the build lock is `flock build/m4.5e2/build.lock cmake --build build/cmake` (`lockf` does not exist here); `/tmp` is a 15 GB tmpfs with a per-user quota at 80%: when it fills, every shell call of every agent fails ("Disk quota exceeded"), so agents use `TMPDIR=$PWD/build/m4.5e2/tmp` for `scripts/box_lane.sh` and write long outputs to files under `build/m4.5e2/`. Commits are cut with `git commit-tree -S` or `git commit` (signing works without a prompt). The docs build and `check_doc_examples.py` run here.
- **Agents' contexts in this code base fill in 35 to 50 minutes** (session 2: nine of twelve Sonnet instances ended between 255k and 400k tokens; the agents' own estimates ran 100k to 150k low). Give each instance one task of that size, tell it to keep its reading to the task, and replace it from its state file at the task's end. A fresh auditor per round ran 390k for a 50-minute round over an 80-line lowering diff.
- **A flip's re-run needs its own message check.** The harness compares category and line, not text; Flips X's re-run logs held PASS lines only. Session 2 ran every must-fail file among the changed ones once more with its output kept (216 files, 422 runs) to show that no printed message changed. A later flip (D1) plans that run from the start.

**M4.5e2's later sessions (from session 1, 2026-12-02/03; record 0065 and the plan's section 15 have the rest)**
- **The trap for Part H1** (record 0065 item 18, questions 483 and 485). The loop exemption terms without an
  offset (record 0059 item 10) are sound because each only carries a token the loop invariant holds and every
  exit row (end of function, end of `main`, a hand-back) carries `offset_of == 0`. It is NOT that every owner update
  passes a value row: a store through an `int **` alias into an owning member or global (`(*pp)++`,
  `*pp = &(*pp)[1]`) reaches none and is reported by its first consumer. When H1 makes a heap array's owner, both
  facts must still hold; the pins are `tests/memory/ptr_step_*alias_loop*.c`, `ptr_step_owner_alias*.c` and
  `ptr_step_main_null_loop*.c` [session 1, audit round B finding 3, short read B2].
- **Part C opens the annotations.** Two refusals stand until it does: the encoder's position test
  (`pointer_arithmetic_position()`: not a contract, an annotation, a quantifier's function or a `pure` body) and
  `check.cpp`'s `pointer_arithmetic_position(ctx)` (`Add`/`Sub` elements, `PtrDiff` and pointer orderings refused
  outside `Body`, `LoopCond` and `Assert`, "(record 0065 item 7: Part C)"). The guards that refuse `p + c` and
  `&p[c]` as the pointer argument of a `pure` application and of a quantifier say "M4.5e2, Part C, decision 0065
  item 10". The `pure`-body refusal stays (M4.5f1, the owner's 451) [session 1].
- **C++'s `null + 0` and `null - null` are reported** (`null-dereference`, both modes the non-null form; question
  481, the owner's 458 "address later"): whoever lifts it re-times S51 (b)'s pairs on a quiet box; the two
  measurements so far were under another tenant's load [session 1].
- **The copy guard covers place steps only** (question 484): a whole-structure copy with an array leaf through a
  pointer local or a comma is lint-refused (S9 with 442), through `?:` it lints clean only because its base local
  is opaque to the lint (pinned: `tests/memory/ptr_arith_copy_cond.c`). A part that adds a copy source form reads
  `copy_struct`'s guard first [session 1, short read B2].
- **The box lanes keep their names** `cerastes-e1e2-<lane>` for the rest of M4.5e2 (`build/m4.5e2/box.env` and
  `scripts/box_lane.sh` name them; a rename mid-row would change both); a new lane or container gets a
  descriptive name (the owner, 2026-12-02). The full check's container is `cerastes-fullcheck-ubuntu-26.04` over
  `~/cerastes-s8/p-ubuntu-26.04` [session 1].
- **Agents' contexts:** edg-backend and the test-mutator each reached about 400k tokens in two hours of Part A;
  il-analyst-3 ran to 466k, past the plan's 450k line. Replace at a task boundary before a run [session 1].
- **At each session's end** (the owner, 2026-12-02): remove what the session made and no one needs (lane
  outputs, bundles, containers, temporary refs, worktrees) or hand the owner a script with explicit paths and
  names; containers get descriptive names [session 1].
- **The full check, as session 1 ran it** (`~/cerastes-s8/run.sh check` names the removed container
  `cerastes-s8-<profile>` and does not work any more). On the Mac: `git bundle create <file> <ref>` of the commit;
  `scp` it to `~/cerastes-s8/`. On the box: `git -C ~/cerastes-s8/p-ubuntu-26.04 fetch -q ~/cerastes-s8/<file>
  "<ref>:refs/remotes/bundle/<name>"`, `git -C ~/cerastes-s8/p-ubuntu-26.04 checkout -q -f --detach
  refs/remotes/bundle/<name>`, then check that `rev-parse HEAD` is the commit, that `status --short
  --untracked-files=no` is empty and that `submodule status` shows the pins; then, detached so that a dropped ssh
  cannot stop it, `docker exec -d -e CERASTES_LONG=1 -e CERASTES_JOBS=32 cerastes-fullcheck-ubuntu-26.04 bash -c
  "cd /work/cerastes && scripts/check.sh > check-<name>.log 2>&1; echo \$? > check-<name>.exit"` (24 jobs outside the
  window, every lane idle), and wait for the exit file. **Accept only** exit 0 with both `check.sh: all green` and
  `check.sh: long tier: ran (CERASTES_LONG=1)` in the log. Session 1's run took 1 h 14 min at 32 jobs [session 1];
  session 2's 1 h 40 min at 24 [session 2].
- **An owner given another pointer's interior value** (`o = q + 1`, `o = q - 1` with `o` owning) was not run in
  session 1; Part H1's owner tests pin it beside `o = &q[1]` [session 1, the advisor's close-out review].
- **What session 1 deferred** is in `plan.md`: S9's row (the copy forms above; a global array of `int` beside a
  structure with an array member, the type witness's gap; a dropped row the lint does not notice), M4.8's row
  (refusing `&q` of a marked local under `--strict-init`, question 482; value rows at alias stores into owners,
  question 483; the internal row after the right error at `return &(p + 3)->x;`, audit round A finding 3; a call
  message spelled `(<pointer>)->k`), and M8's entry "From M4.5e2's plan" (folded integer constants over addresses,
  C++'s `&*(p + i)`, all row-pointer arithmetic, `bool += p`, the copy forms, C++'s `null + 0`) [session 1].

**M4.5e1f Range call rows** (owner, 2026-11-23; after e1c, from its spike S45 (r); `.claude/plans/m4-5e1-arrays.md`
section 10)
- **Question 238, relooked.** It is a false alarm, not unsoundness: `reads_range`'s amount at a call is taken from
  the range's first slot, lowered by the caller's own read amounts (record 0060 item 6), so it can only be too
  high for another slot, and every slot is still asserted at that amount (the marked rows, in the sum form where
  two read ranges meet): a correct program is rejected with `permission`, nothing wrong verifies (audit rounds
  1–3). It bites only a caller whose holding over the range is uneven for another reason: a callee kept a read
  fraction of one element and gave the liveness back (`requires(reads(*x)) ensures(live(x))`), then a later call
  reads the whole range, once or twice (`range_call_reads_unequal_pin.c`, `range_call_reads_two_atoms_pin.c`,
  `_local.c`). A local array cannot reach it (a fraction kept there is a real `lifetime` error).
- **The candidate fix** is the minimum over the range. `perm` cannot stand under a quantifier in an `assert` (S24),
  so the minimum is defined by a tagged `inhale` (a bound over the range and a witness slot; sound as a definition:
  a non-empty finite range has a minimum) and the existing rows are then asserted at it. It would be **the
  encoder's first `inhale`** (invariant 4: its own record and lint shape), and it changes the Viper of every
  existing `reads_range` call. M4.5e1c's spike S45 (r) records whether the pinned Silicon takes that form (or the
  same facts as a bodiless helper's `ensures`) and what the pin does with it; nothing is built from it in e1c.
- **Question 242, order D.** With the shape row first at a call (the built order), a callee forwarding `(p, n + 1)`
  of its own `owns_range` fails two Silicon rows, shown as one error. The order "marked rows, shape row, liveness
  row, amount" for `owns_range` gave one row in every twin of S44 (b) (`s44_b_*_orderD*`); a `reads_range` keeps
  its order (its amount needs the liveness cell first). The owner: built with 238's fix, in this session (the same
  call rows, one set of Viper flips).
- **If the spike finds no form Silicon takes:** the session builds order D alone, and the owner decides then
  whether 238 goes to M4.8's work on read amounts (question 66).
- **S45 (r)'s result (M4.5e1c, 2026-11-23; `internal/il-inventory.md` chapter M4.5e1c, "S45 (r)"; fixtures
  `tests/viper-smoke/memory/s45_r_*.vpr`): Silicon takes the form.** `perm(…)` under a quantifier in a guarded `inhale`
  type-checks and runs (no helper method needed). `range_call_reads_unequal_pin.c`'s kept Viper with `var mv, md: Perm`,
  `inhale (n > 0) ==> (forall k :: { loc(B, k) } in-range ==> m <= perm(loc(B, k).f))` and a witness `inhale (n > 0) ==>
  (in-range(w) && m == perm(loc(B, w).f))` per field, and the call's amount from `mv`, `md` (`/ 2`): **the pin
  verifies** (2.4 s; it fails today at the call's marked row). A slot held at `none` is one error (`s45_r_slot_none_fail`);
  `assert false` right after the `inhale`s is reported (consistent, `s45_r_inhales_consistent_fail`). **Order D**
  applied to every `owns_range` call of `range_call_fwd_one_more.c`'s kept Viper: one error where the built order gives
  two (`s45_r_orderD_fwd` against `s45_r_orderB_fwd_built`); its `shorter` and `tail` verify in both. So M4.5e1f can
  build both: its record argues the `inhale` as a definition of the minimum, with a lint shape, and expects one set of
  Viper flips over e1b's range calls.
- the first-slot amount of an array leaf or of `owns(g)` (question 238's limit applies to them). [e1e1; record 0063]

**S9 The Viper lint**

*From the second session of M4.5e1e2's continuation (2026-11-26; record 0064 item 15; reports in
`.claude/worktrees/m4.5e1e2c/build/m4.5e1e2c/`):*
- **Accepted shapes whose Viper the lint refuses, none held by a suite test** (a test of one turns the
  check red on the lint, not on the verifier; beyond the four classes listed below for the session
  before): (e) the partner-sum amount on an array part reached through a heap read, two atoms of one kind
  through two loaded pointers (question 357: the edit that would admit it was denied by the permission
  system; `internal/pending/m4.5e1e2c/`); (f) two owning globals of such structures in one loop (a carrier
  row's guard is a two-level conditional load: audit D2's `o02_swap`); (g) an owning global of a
  structure that holds such a structure by value (`c2_owner_byvalue`); (h) a written atom under a guard
  that reads an address-taken local. The lint is no backstop for a written atom's guard lowered to a
  constant (audit D2b, note 4): the checker's refusal and the lowering's internal error are.
- **The lint's rules for Part D** are in `scripts/lint_viper.py` with their twins in
  `scripts/test_lint_viper.py` (classes `PartDHeapViewTests`, `PartDBlockClauseTests`,
  `PartDEmittedOutputTests`, `PartDLoopPlaceTests`, `PartDLoopCarrierTests`, `PartDViewsTests`,
  `PartDWrittenPartTests`); what each does not check is in the test-mutators' reports 3, 4, 6, 7, 9 and 12.

*From the first session of M4.5e1e2's continuation (record 0064; reports in
`.claude/worktrees/m4.5e1e2b/build/m4.5e1e2b/`):*
- **The lint still refuses four classes of accepted shapes that no suite test holds** (round C2b, finding
  4; `build/m4.5e1e2b/audit-C2b/lint-keep-session.txt`, 71 problems over its probes): (a) `assert PRIOR ==>
  …` rows whose prior holds the well-formedness row of a GLOBAL structure with a member array of
  structures over `loc(GB_gt(), 0)` (`struct_wf_member_array_row` takes its pointer by an identifier
  pattern); (b) "the length facts are not a conjunction" for a `struct T *` read from an element; (c)
  `program_start` rows of an array global whose pointer leaf has an unknown value; (d) loop invariants
  beside a local array of `struct T *`. A test of such a shape turns the check red on the lint, not on the
  verifier: give the lint its rule with the test.

*From M4.5e1e1 (record 0063; audit reports `build/m4.5e1e1/auditor-report-*.md`):*
- the lint's `bool` array of unknown value with no listed element (audit 2, N4).

**M4.5e3 Quantifiers over structure members**

*From the first session of M4.5e1e2's continuation (record 0064; reports in
`.claude/worktrees/m4.5e1e2b/build/m4.5e1e2b/`):*
- `apply_frame` and `contract_read` skip every site whose pointee is a structure (round C1's fixes), so a
  `pure` application or a `forall` beside a range over structures is framed by scalar sites only; Part F,
  which puts members under the binder, starts from that.
- A `must_init` filler over a range of structures that fills with a loop is a false alarm until Part F's
  written quantified invariants.
- **Question 416's texts were never re-pointed** (Part W's sweep took the token "M4.5e2" only, question 429): three
  rejection texts still name "Part F" for forms record 0064 gives to other sessions: `src/vir/check.cpp` 1440 (a
  `pure` function over structures: M4.5f1's), 4138 (members and globals under a binder: M4.5e3's and M8's) and 6139
  (a pointer to a row as an application's argument: M8's), with `src/backend/encode.cpp` 1605, 2084 and 14904, two
  self-test texts and a pin. M4.5e3's planning reads them and its session re-points the ones it does not lift.
  [the planning of 2026-12-01, question 416; read again at `d3438ec6` by M4.5e2's planning]

**M4.5e4 Array shapes**

*From the fourth session of M4.5e1e2's continuation (reports in `internal/pending/m4.5e1e2e/`):*
- **Listed limits and measured costs at three dimensions** are in record 0064 item 13 ("As built in the
  continuation's fourth session", "Costs measured, listed") and stand. [fourth session]

**M4.5f1 and M4.5f2 Predicates**
- M4.5e1d takes the slice an exact array sum needs (question 227; its plan): read `pure` functions as Viper
  functions, their calls in annotations, self-recursion with `decreases`. M4.5f1 keeps predicates, `fold`/`unfold`
  and pure functions over predicates, and takes what e1d's plan leaves it (its section 1's table: a
  `cerastes_forall` inside a called `pure` body, calls in measures, the atoms and the reads a `pure` function's
  `requires` refuses, pointer and structure results). [e1 planning; e1d planning]
- For `predicate` bodies (M4.5f1): they reject globals and `static` locals (0041 item 12) [b2a]; R1–R13 and the
  static-assertion cross-check do not reach them [M4.4c] (e1d's plan, record 0062 item 3, says what reaches a read
  `pure` body; `static_assert_pure_body.c` is unchanged while its function is unread).
- A list traversal's truth tests need liveness inside f2's predicates; `forperm` sees only top-level tokens [M4.5a].

*From M4.5e1d (record 0062; its plan's section 13):*
- **M4.5f1:** a `cerastes_forall` inside a called `pure` body, calls in a `decreases`, the atoms a `pure` function's
  contract refuses (`owns`, `owns_range`, `live`, conditional atoms; any atom in its `ensures`), pure functions over
  predicates.
- **M4.5f2:** mutual recursion between `pure` functions and cycles through contracts.

**M4.5f3 Lemmas and ghost sequences**
- a contract read of an element of a structure passed by value (`t.v[1].y` of a parameter `struct path t`,
  `f().v[i]`), with array values. [M4.5e1e2's continuation, first session; record 0064]
- structure values with more than 7 array elements by value (question 309: the worst by-value shape took 19 s at 6
  elements, 25 s at 7, 35 s at 8, 129 s at 12, over 120 s at 16, on a quiet box lane — about 1.4 times per element,
  not diagnosed; 64 timed out at 600 s); one constant `vir::kMaxByValueArrayElements` and three tests to raise it.
  [e1e1; record 0063]
- ruling 353: whole copies of the structure types of Part E (a matrix member, a member array of structures) go cell
  by cell, under the same limit of 7 cells. [the second session of M4.5e1e2's continuation]

**M4.6 Chars and strings**
- The SDK's `__DARWIN_ALIAS(sym)` asm labels (`_stdlib.h:189`, `_string.h:95`, `strtod`, `strerror`) and glibc's C23
  `__isoc23_*` redirects: record 0046 item 8 refuses every trusted contract on such a function; a record must tell the
  platform's own labels from a user's before vlibc covers them [d1 audit 2 note 7]. vlibc's first body in a header
  re-examines EDG's discretionary errors in system files (record 0046 item 3).
- `main(int, char **)` in a unit with globals is not the entry and fails closed, but its message asks for `reads(g)` in a
  contract on `main`, which is rejected; M4.6 makes `main(argc, argv)` the entry [b2a audit 2 N3].
- `const` objects as cells (question 78, §4.3); `c | 0x20` case bits (0027).
- **vlibc's core** is written to be verified after M4.6 (arrays, pointer arithmetic, char storage); the glue stays trusted.
  vlibc's run test of an allocating SIGABRT handler calls a function that is not async-signal-safe (test-only) [d2v].
- what a library declaration with `restrict` parameters (`memcpy`) needs, since every `restrict` parameter is rejected
  (question 332). [M4.5e1e2's first session; record 0064]
- Ruling for Part E already taken: 352 (a `const` row parameter stays rejected, M4.6, a pin row per spelling,
  `const row *a` included). [M4.5e1e2's continuation, second session; record 0064 item 15]

**M4.7 Function pointers**
- keep `&main` rejected, so `program_start` is reached once [b2a audit 1 N10]; a marker in a function-pointer typedef
  (`typedef void (*fp)(int *p CERASTES_MUST_INIT);`) reaches no function today and must be read (or rejected) when
  calls through pointers arrive [b2b audit 2 S4].

**M4.8 C parity close-out**
- **Part E's shapes outside its plan's list, not re-checked** (invariant 2): the encoder draft of Part E accepted
  designated lists for a matrix member, matrices of enumerations, of `bool` and of pointers, and depth-3 members;
  each was to get its test pair or stay refused with a pin. Matrices of pointers have tests
  (`matrix_global_ptr.cpp`, `matrix_value_copy_ptr.c`, `matrix_depth3_member_pointer.c`); whether every other
  shape has its pair was not re-checked when the note was taken out of this file (the consolidation of
  2026-12-02), so the close-out's review of pairs reads them. Its two neighbours ARE resolved in the tree: the
  flag `kOpenComputedAggregateTypes` is gone, and a structure value's cells have one enumeration
  (`vir::value_cells`, `src/vir/vir.h`). [the second session of M4.5e1e2's continuation]
- **Question 378, a category difference still open** (fail closed either way): `v[0].a[1] = v[0].a[1]++` on a local
  array of structures with an array member is reported by the lowering as a verification error (`unsequenced`),
  where its three siblings (`a[1] = a[1]++`, `v[0].x = v[0].x++`, `s.a[1] = s.a[1]++`) are rejected like the
  compilers (`unsequenced_modification`). The answer taken (the advisor) was to give the Sequencer's key the
  element's index, the member path and the member's index; **that sub-step was not built**: record 0064 item 11
  still says "pending" at `d3438ec6`, and the form is reported as `unsequenced` until it lands. [the third session
  of M4.5e1e2's continuation, question 378; found again by the consolidation of 2026-12-02]

*From the fourth session of M4.5e1e2's continuation (reports in `internal/pending/m4.5e1e2e/`):*
- **Should-fix items of the fourth session's audits not taken:** sixteen rows of audit A3's table of probes
  are not tests (the cap; test-mutator report 11 lists them: ghosts per cell, `cerastes_old` and `decreases`,
  counts of zero, the forwarder pairings, amounts, loop callees, sequencing beside an access, `bool` cells,
  C++); the `check.cpp` Store rule for a whole-structure store through an index step and the guarded-range
  backstop cannot be reached from C and are pinned by self-test cases only; `--strict-init` cannot declare
  a local array of structures with a matrix member without an initializer (`uninit` on an array of
  aggregates is M4.8's). [fourth session]

*From the second session of M4.5e1e2's continuation (2026-11-26; record 0064 item 15; reports in
`.claude/worktrees/m4.5e1e2c/build/m4.5e1e2c/`: `auditor-report-{D1,D2}.md` with probes under `audit-{D1,D2}/`):*
- **Should-fix items the audits left** (each fail closed): An "internal check" exit 3 on a recursive function with a
  heap-read atom and no `p->q == old(p->q)` (audit D1, note 7; the same on the base build:
  `build/m4.5e1e2c/audit-D1/h04b_decreases_load_cell.c`): M4.8's exit-3 list. `owns(r->a)` on a bodiless function's
  result is rejected by 0052 item 2a's check although 2a allows a place reached through the result (over-strict;
  M4.8). The on-owner erase of written atoms covers cell entries only (`lower.cpp`, the loop over `wats`, not `wars`;
  audit D2, note 10: the probe behaves; no test).
- a loop invariant that reads an element of an allocated structure or of a moved written atom (a false `permission`
  today): M4.5e2's planning reads it with question 237's false alarm, and it is M4.8's if that work does not remove
  it.
- the false alarms of record 0064 item 15's "Owners in loops" (a block the loop gives an owner reads `uninitialized`;
  an owning member's block freed and allocated again: six rows, also on the base; a marked member's block replaced;
  two owning globals swapped; a callee with a heap-read atom called in a loop) and its shapes with no verdict in the
  time limit; the member atom printed `&p->a` in some messages.

*From the first session of M4.5e1e2's continuation (record 0064; reports in
`.claude/worktrees/m4.5e1e2b/build/m4.5e1e2b/`: `auditor-report-{R,C1,C2,C2b}.md`):*
- `f__wf`'s missing tie between the two states of a member array's element, for scalars (record 0063 item 7) and
  structures alike (question 345; pinned); loop reach by field through a member array (a loop that writes `t.v[i].x`
  loses `v[k].y` and the structure's own `int` cells); the two costs of this session listed under "Any session"; a
  contract that owns one object twice and says so verifies vacuously (`owns_range(p, n) && owns_range(q, n) && p ==
  q`, also the cell and scalar-range forms, on the base too: audit round C1, note 12; no caller can meet it);
  `!!&p[1]` in an `ensures` draws two rejection rows where one would do (round C1, note 14); an initializer list of
  about a thousand two-leaf structure elements gets no verdict (Silicon's own stack overflows on `program_start`'s
  clauses; exit 3; 300 elements verify in 29 s: round C2, note 5); the cost of a function that holds a global
  structure with a member array of structures and calls another (question 347; round C2's note 6: a five-leaf check
  after one call, no verdict in 560 s); three messages not in source terms (`(&gt.v[0])[1].x`; "passes `gt.v[0].y` and
  a range to `gq`"; a write under `reads` said to be an object that "may have ended": round C2, note 7); the
  cross-state row of `negative/struct_member_array_struct_wf_division.c`, dropped until the tie exists.
- The length facts of a global array of structures are clauses of their own after the global facts' clause
  (`global_fact_clauses()` in `lower.cpp`; the lint expects that shape).
- **Question 347's pair, for whoever revisits the global facts' clauses:**
  `build/m4.5e1e2b/audit-C2b/t/q05_reads_gt_nonmain.c` (17 s with the length quantifier inside the facts'
  conjunction, no verdict in 200 s with clauses of its own) and `build/m4.5e1e2b/audit-C2b/e/e06_split_gt.c`
  (no verdict in 200 s either way), with round C2's `m02` (`audit-C2/m/`).

*From M4.5e1e2's first session (record 0064; reports in `.claude/worktrees/m4.5e1e2/build/m4.5e1e2/`):*
- loop reach by field for arrays of structures (question 318; pinned `array_struct_loop_keep_false_alarm.c`); the cost
  of several arrays of structures in one function (question 328: 1 to 5 arrays of two-leaf structures in one function
  take 7, 11, 17, 36 and 65 s on the box, and five mixed ones timed out); an element structure with an `owning` or
  marked member; `uninit` on an array of aggregates (so that `--strict-init` can hold a local array of structures
  without an initializer); a structure value stored into an element (`v[i] = f();`, question 333); an application over
  a pointer into an array of structures in a loop invariant (a false alarm: `inv_interval_frame` skips leaf places);
  `&p[0]` in a truth test, rejected though GCC is silent on it (question 335).

*From M4.5e1e1 (record 0063; its plan's sections 14 and 15; audit reports `build/m4.5e1e1/auditor-report-*.md`):*
- the listed false alarms of record 0063 (a store by name to any member of a structure local reaches every array place
  of its field, items 10 and 0043 item 11; `f__wf` does not tie a member element's two states; a `static` structure
  local's implicit atom does not cover a partnerless atom through an array leaf; the copy's guard between two `owns`
  places whose leaves of the field are all array members); arrays of owning pointers; the `unsequenced_calls` message
  wording for a write that is not a call (audit 2c, N1).

*From M4.5e1d (record 0062; its plan's section 13):*
- **R4-S5** (question 287, placed in M4.5e2 by the owner and made M4.8's by the re-plan of 2026-12-01, with its other
  internal errors: a loop that fills a `must_init` range while its invariant applies a pure function over the part not
  yet filled times out, exit 3, instead of reporting `uninitialized`; fail closed; il-analyst-3's report 8 found the
  `uninitialized` row itself fails in 11 s and the time is Silicon going on past it; fixed with range atoms in loop
  invariants and the loop's flag rows).
- item 8's listed limits (the definition of `g` unknown in `f__wf`, a callee known only through its `ensures`,
  question 282's pin), question 279's two facts (fact (i) for an enumeration result, fact (ii) for a callee whose
  `requires` holds an application), question 267's missing range fact outside `f__wf`, a marked range framing no
  application (item 7), one site holding a callee's whole interval (item 7).

*From M4.5e1c (record 0061 item 1; question 249: "M4.8 must handle them"):*
- `forall` outside a positive position (nested, under `!`, as an operand of `==` or arithmetic, in a `?:` condition,
  in an atom's guard, in a measure, under `old`, in a `do … while (0)` invariant, an `exists`); on the left of `||`
  (question 255); in a loop invariant or a `check`, under `||` or in a `?:` arm (question 262: lower them as contract
  clauses are lowered).
- audit round 4's notes: `carrays.c`'s line map has been off by one since e1b (VeriFast's lines 1, 10, 22 are the
  port's 11, 23, 39; Flips C left it unchanged), and a `check`'s marked row for a pointer base says "the object it
  points to may have ended" when a callee kept the element. [e1c, audit round 4]

*From M4.5e1b (record 0060; the audit reports `auditor-report-{1..4}.md` were in the session worktree's
`build/m4.5e1b/` and are gone with it; record 0060's header digests each round):*
- `owns_range` and `reads_range` on one parameter in one list, and a range beside a cell atom of the same parameter;
  audit round 4's S1 — a write through a `reads_range` element in a loop beside a second, overlapping read range: the
  user's `permission` at the write, then an exit 3 (the read-only place's values-kept conjunct after the failed write
  row is assumed; fix: a marked write row, which changes existing Viper; question 246); a pre-existing exit 3 on the
  baseline too: a pass-through of `owns(*pp) && owns(**pp)` without 0045 item 10's tie; the write row's message for a
  `reads` place says "the object it points to may have ended" (cells and ranges alike, audit round 4 (g)); the driver
  prints one error for rows sharing a line, category and message, so a dropped row in such a test cannot show (audit
  round 2 (d)); no twin isolates the `reads` cell's return sum term for a range (audit round 2 S4, round 3 (e):
  without it the range's sum-form row fails instead).
- **The probes the notes above name** (they lived only in `build/m4.5e1b/`; each in C23):
  - audit round 4's S1 (the `permission` at the write, then an exit 3):
    `void f(int *p, int n, int *q, int m) requires(cerastes_reads_range(p, n) && cerastes_reads_range(q, m) && n > 0
    && m > 0) { int i = 0; invariant(0 <= i && i <= 1) decreases(1 - i) while (i < 1) { p[0] = 1; i = i + 1; } }`
    (the `CERASTES_` macro spellings);
  - the pre-existing exit 3: `void f2(int **pp)` with `requires(cerastes_owns(*pp) &&
    cerastes_owns(**pp))` and the same `ensures`, body `(void)pp;`, and `void ok2(int **pp)` with the same contract
    calling `f2(pp)`; adding `*pp == cerastes_old(*pp)` to both `ensures` (0045 item 10) verifies.

*From M4.5e1a:*
- a pointer local the loop reassigns has no loop place (`*pk` fails as for scalars, and `pk[i]` adds `lifetime` and
  `out-of-bounds`); three rows share the message "holding something other than what it began with" and no test
  isolates `flag_follows`' row (`lower.cpp` near 17943 at `ba3034b`); `split_candidates` splits an array cell against
  its first element only. [e1a; round 3 notes 7, 8]

*From M4.5d2b2b and M4.5d2b2c's planning (with questions 66 and 189):*
- N2: a `static` cache cannot hand out a pointer into the buffer its leaf owns (0054 item 7's cover does not reach
  blocks owned by a static leaf; `cov_of` covers only by implicit permission atoms). The cover already timed out
  once (record 0055 item 3), so it goes with question 194 (owner, "Follow recommendation": the cover rule stays,
  record 0055 item 3, "Covered atoms"; a function that returns `&s` on some paths and a fresh structure whose owning
  field holds a block on others is reported; revisit with the cost work if a ported example needs it).
  [d2b2b audit; d2b2c planning]
- Automatic closure sites for a borrowed structure's owning fields in a loop (question 201: not built; a loop that
  replaces such a block writes `owns(*p)` in its invariant). They would change existing loops' Viper and give a
  structure with two owning fields the 218 s shape; revisit with the cost work. [d2b2c planning]
- **From M4.5d2b2d** (record 0058):
  - **The older exit 3** (question 222; audit re-audit S1, the same on the base): a permission atom read through a
    block site's cell is checked before that block's own rows, at returns (`atom_returns` before `block_returns`) and at
    calls (the atom rows before `block_call_rows`). Reorder, do not guard, as record 0058 item 4's "Return rows in
    order" did for block sites. Only a program that breaks its own contract reaches it:
    `struct N { int *c; int v; }; void drop(struct N *p) CERASTES_REQUIRES(cerastes_owns_block(p) &&
    cerastes_owns(*p->c)) CERASTES_ENSURES(cerastes_owns_block(p) && cerastes_owns(*p->c)) { free(p); }` exits 3 (a user
    `permission` is right); at a call, `use(p)` with the same bodiless contract after `free(p)` in a caller whose
    `requires` is the same and whose `ensures` is `cerastes_owns(*p->c)`. [d2b2d re-audit]
  - Pinned false alarms (record 0058 item 4, "Limits"): a loop calling a `ref_to_uninit` callee on a struct local with
    an owning field (`marked_pointee_loop_call_false_alarm.c`, 0056's current-value limit); a written invariant site
    over a marked field's unwritten buffer (`marked_field_loop_written_invariant.c`); a written `owns_block(p->q)` loop
    invariant on a marked owning field closes below it (`closure_marked` is read for contracts only). [d2b2d]
  - Three lint shapes of the marked closure (a `requires` site without a bare flag conjunct, no flag asserts in the
    Uninit modes, a given site without flags) need the site's mode, which the Viper does not name. Question 225
    ("Follow recommendation."): here, by a mode comment emitted beside each block site (no Viper semantics change),
    with `lint_viper.py` reading it. [d2b2d]
- **From M4.5d2b2c** (record 0056; none cut a limit, so nothing of its cut order is here):
  - **Question 196's two slow programs** (the owner: "Increase time past 300s, if the increase does not allow the
    program to pass, then move to M4.8"; question 199: 1800 s, once each on the quiet box). Both ran past 1800 s in
    both modes: `cover_twice.c` (two calls of a function returning `&s` of a `static` struct with an owning field,
    then frees through both, a failing program; exit 3 at 1801 s, the base encoder) and `two_fields.c` with its twin
    (two owning fields replaced in one loop under written invariants; 1801 s, Part L-2's build; its Viper is the
    same from the base), recreated in `build/m4.5d2b2c/slow/` of the session worktree and on the box in
    `~/cerastes-s8/p-ubuntu-26.04/build/slow-d2b2c/`. S40 (g)'s lost `g3_two.c` took 218.5 s on a loaded Mac (one
    field 6.3 s), so the two programs may differ in detail. They belong with the cost work (questions 66, 189).
    [d2b2b, d2b2c]
  - The places test of record 0056 item 6 (question 212: "Keep as built"; the recommendation was to narrow it): a
    site's cells are places only where the loop writes neither the site's pointer nor, by name, any address-taken
    local; pins
    `owning_field_loop_chain_cell_write_false_alarm.c` (verified on the base) and
    `owning_field_loop_chain_null_owner_false_alarm.c`. Narrowing it, with the base's live-guard places where the
    pointer may be written, is the fix the auditor proposed. [d2b2c audit round 2 on L-2, B2]
  - Item 5's entry snapshot: a loop in `main` that hands a struct global to a filler through a pointer it holds
    (`pg = &g`) raises `held` while `hsl` is false (`owning_field_loop_main_alias_false_alarm.c`). [d2b2c audit round 1, S2]
  - The replace tests carry no closure across a possible replacement of an owning global pointer or a struct global
    reached through a pointer: six pinned false alarms (`owning_global_loop_replace_*`, `owning_global_leaf_replace_*`);
    the guarded written site of record 0056 item 8 may serve there, untested. [d2b2c]
  - The older `stores_type` clause of the `wef` rule (0054 item 3): a loop copying a whole structure that holds an
    `int` beside an owning pointer is a false `uninitialized` at the back edge
    (`owning_field_loop_struct_copy_int_false_alarm.c`, the same on the base). Question 216 (the recommendation):
    fixed here with question 212's places test, both refinements of 0054's carriers. [d2b2c]
  - `owning_field_loop_owner_replaced_alias_false_alarm.c` (question 201's fifth pin): the loop frees and replaces an
    owning local `v` through `pv = &v` and frees `v->data` in its first iteration only; the invariant it needs,
    `v == NULL || i != 0 || v->data == NULL || owns_block(v->data)`, is rejected for an address-taken owner
    (`unsupported_expression`) and is `permission` when spelled `(*pv)->data`. Question 215 (the recommendation):
    M4.8 admits a written block site on an address-taken owning local's field (record 0054 item 6's owner in
    memory), with the other loop false alarms; the pin stays until then. [d2b2c]
  - Item 2's call route has no pin (only a marked global's deep atom reaches it) and the whole-structure route is pinned
    in the VIR self-test only; both are the conservative direction. [d2b2c]
  - **Costs to watch:** six tests moved to `tests/long/memory/` (question 217; 120–641 s on the box, 20–84 s on the
    Mac); the slowest left in the default tier take 60–95 s on the box at twelve parallel runs
    (`owning_field_loop_global_pointer_written{,_drop}.c`, `_alias_written.c`, `_chain_drop.c`, `_chain.c`, the doc
    example `memory/owning_field_loop_alias.c`), and CI's PR tier will select them on the push of this branch (three
    cores; the driver's 300 s). [d2b2c]
  - Record 0056 item 6's value-rule rows ("… pointing to another object than the one it began with", "… holding
    something other than what it began with") are backstops: no test produces them (the auditor reached them only by
    injecting a write into the Viper); the Error messages page lists them. [d2b2c re-audit]
  - A loop that frames a struct local out still loses an `int` member's value when the loop reaches it otherwise (the
    re-audit's r3 and r5 had to return `s.data == NULL ? 1 : 0` instead of `s.n`): the same on the base. [d2b2c]

*Earlier notes:*
- Exit 3 beside a correct error, pre-existing (reproduced on the baseline `7f11706`): in a function WITH a body, an `ensures`
  atom whose guard differs from its `requires` partner's (`requires(owns(*p) && (c == 0 || owns(*q)))`,
  `ensures(owns(*p) && (c != 0 || owns(*q)))`) is reported by `f__wf`'s partner row (`permission`), and the return's
  internal row "a pointer parameter points into its block" also fails (exit 3); guard that row by the partner's path, or
  make it a `permission` row [c2b test-mutator; the c2b pins use bodiless functions].
- The cost of aliasing `reads`/`live` parameters (question 66): the cell splits at calls were checked by timing, not
  re-audited (four and five parameters 5.7 s and 22 s, six time out with exit 3, documented) [b1b]; entry case splits
  multiply loop verification (one guarded parameter and one cell 2.7 s, two and three 37 s; four aliasing `reads` with a
  loop about 50 s under load); tests stay at three or fewer [b1c1]; the slowest b1c2 tests take 9–14 s under load 150–175
  [b1c2].
- Written atoms on moved pointers (question 79): a written atom whose pointer the loop moves keeps its entry liveness
  amount, a pinned false alarm (`tests/memory/negative/loop_written_moved_owns_false_alarm.c`) [b1c3 round 2 S4].
- A loop over `reads(*p)` and a global written by name may need intermediate asserts for Silicon to keep `*p`'s value
  (prover incompleteness, not the encoding) [b2a audit 2 N2].
- Exit-3 hazard, no case known: Silicon continuing past a failed explicit check and tripping over its own check on a
  store through an unknown pointer (found once in `main`, fixed by splitting against every held global in
  `result_splits`; no general guard) [b2a].
- Mutation: the mask positives were never mutated (question 49), nor the verified doc examples (question 10) [M4.4d];
  the markers' expected mutants are a dropped marker and `must_init`/`ref_to_uninit` swapped; the `g_r` guard of
  `ref_to_uninit`'s kept-flag row is never exercised by a test (`f__wf` reports the shapes that would need it first)
  [b2b audit 1 N8, audit 2 N5].
- From the mutation review: the doc example `verifying/void_conditional.c` keeps a redundant `requires` conjunct (four
  listed equivalents); a body `p | q` against an exact `&` contract runs to the timeout (0023's limit), so
  `not_eq_and_bools` states its contract with `&&` [M4.4c].
- Masks that are constants only through a call argument (`f(v, 4294967295u)` with `requires((v & m) == v)`): Silicon's own
  precondition check may run to the timeout (exit 3; question 51); the exact-set fallback keeps today's false alarms
  (question 50) [M4.4d].
- **Costs to watch:** two written `owns_block` sites through loads over parameter places cost about 33 s for the loop
  alone and about 148 s with one drop in the body, quiet. The tests pin cheaper shapes (question 186). The `?:`
  framing chains repeat in every pair row and every `forperm` instantiation; the reads are hoisted, and the next step
  is the pair and exclusivity structure. Question 189 (owner, 2026-11-09): this cost is fixed here with question 66;
  owning fields make the shape more common (a structure with two owning fields under a written loop invariant: the
  218.5 s and 1800 s programs above). [d2b2a, d2b2b planning]
- **Record 0054's documented limits** (its items 2–5; the twelve bullets are in
  `git show 2430529:internal/handoff.md` §3 "From M4.5d2b2a" and in M4.5d2b2b's plan's Inputs): candidates for the
  close-out's review of false alarms. [d2b2a]
- **Costs to watch:** B1's splits against outside holders grow the paths exponentially with the number of holders (S37's
  adversarial fixture 93 s); a function with several pointer variables beside a heap loop may time out [audit 2 N10].

**M5.0 and M5** (also §4.4)
- `mutate.py`'s classifier does not read local declarations (about 20 listed equivalents rest on a reviewer's reading),
  before M5a; a user C++ function named `assert` would be bucketed by `mutate.py` [S3 note 1].
- Templates [M2 audit B]: a predicate called inside a `forall` lambda in a function template's contract is falsely
  rejected (`spec_call_in_code`); the `operator=` branch of `spec_marker_on_special_member` lost its test; P changes
  overload choice where constant evaluation is a substitution failure (two tests to add); 2–3 tests for the back end's
  constant-context pass in never-instantiated templates; a class-scope `static_assert(q(sizeof(T)))` in a
  never-instantiated class template is accepted (harmless); EDG at P leaves an error node without a diagnostic for a
  `decltype(p)` lambda parameter (`annotation_substitution_error` is load-bearing, M5b fork commit R).
- A closed 128-bit claim over a shifted constant other than 1 is undecided (folding `k * c_pow2(n)` would change
  existing Viper) [M4.4b1 note 6].

**M6 Concept-requirement contracts**
- a `pure` function with no body in the unit (question 269, the contract manifest). [e1d; record 0062]

**M7 C++ memory and classes**
- **For M7:** vlibc's allocations are rejected in C++ ([intro.object]/10–13 create objects only for `std::malloc` and its
  family); placement `new` (and C++23's `start_lifetime_as`) lift it [0050 item 7].

**M8 Inventory** (the warning sweep is an M8 entry in `plan.md`)

*Forms deferred to M4.5e2 that the re-plan of 2026-12-01 made M8's unless a port, vlibc or M4's acceptance needs one
(`plan.md`'s table and its entry "The tail of M4.5e2"):*
- `forall` base forms that M4.5e2 does not build: a loaded or address-taken pointer as the quantifier's pointer
  argument (M4.5e2 builds `&a[c]` and `p + c`; theme (d), the rest). [e1c; record 0061]
- **When question 348 is lifted for a structure whose array member holds structures or arrays:** the lowering's table
  of every site that can raise an internal error for a row
  (`internal/pending/m4.5e1e2d/recovered/il-analyst-report-10.md`) is a table by reading, and its group of 14 sites
  for atoms written in loops rests on the encoder's rejections of question 348: **those 14 sites are re-derived
  first.** (M8 unless needed; `plan.md`'s table, theme (e)) [M4.5e1e2's continuation, third session]
- **Question 348 applies to Part E's types:** a structure with a matrix member, or with a member array of structures,
  stays rejected at Part D's six positions (the predicate `vir_type_has_aggregate_array` counts an array of arrays;
  probed on the draft). [M4.5e1e2's continuation, second session]
- Part D's six positions for a structure whose array member holds structures or arrays (question 348); written `reads`
  atoms, a pointer read through memory and memory-reading guards on written atoms in loop invariants (M8 unless
  needed; `plan.md`'s table, themes (e) and (c)). [M4.5e1e2's continuation, second session]
- **Should-fix** (fail closed): a guard on a written atom that reads an address-taken local by name is accepted and
  lowered as a real read, although record item 15's first wording refused every memory-reading guard (the short read
  D2b, finding 1): the shared predicate `vir::reads_heap` does not count a `Local` whose address is taken; changing it
  reaches other records' rules, so it was left, with the record saying what is built (with the written `reads` forms:
  M8 unless needed; `plan.md`'s table, theme (c), the rest). [M4.5e1e2's continuation, second session]
- **Question 346's two forms touch the code Part D works in** (`encode.cpp`'s `object_value`, about 15686 to 15737,
  and the `old` path about 12475): in C `fp(gt.v[1])` is rejected because the front end folds the element's address
  into a constant (`ck_address` with a subobject path) that `object_value` refuses, while C++ keeps the subscript and
  is accepted; `cerastes_old(gt.v[e].x)` is rejected. Which session lifts them is not decided (§8). [M4.5e1e2's
  continuation, first session]
- ranges whose base is not a pointer parameter (results, globals, loaded pointers, members; M4.5e1e1 gives a global
  array and an array member their whole-array atoms, and a range on part of one stays here); counts and guards of
  range atoms that read memory; partnerless `ensures` ranges and `ensures` ranges with another count (M8 unless
  needed; `plan.md`'s table, theme (c), the rest). [e1b; record 0060 item 1; e1b planning]
- part of a global array or an array member in a contract (`owns_range(g, n)`, `owns_range(p->a, n)`) (M8 unless
  needed; `plan.md`'s table, theme (c), the rest). [e1e1; record 0063]
- applications under a quantifier's binder and a `cerastes_forall` naming a function with a contract (questions 265,
  266); `old` of an application; an application over a range of pointer elements in a `check` or a loop invariant
  (R3-S2's rejection) (M8 unless needed; `plan.md`'s table, theme (d), the rest). [e1d; record 0062]
- the `forall` index forms other than `i`, `i + c`, `i - c` and under a conversion; memory-reading trailing arguments
  and `cerastes_old` as one; the multi-class false alarm where only one class's term occurs (question 253,
  `forall_one_term_*`); question 259's narrowings (in a `check`, a read the binder does not index and pointer
  elements; in loops and checks, `*p` of an array argument and a pointer argument used as a value); question 255's
  multi-class guard that reads memory and arithmetic over two classes; question 261 (in loops and checks, arithmetic,
  a unary operator or a conversion over a read of a class other than the first, which lowering would route to the
  first class's view: an exit 3 before the refusal) (M8 unless needed; `plan.md`'s table, theme (d), the rest). [e1c;
  record 0061; questions 253, 259]

*From the first session of M4.5e1e2's continuation (record 0064):*
- question 342's family, which question 322's rule rejects although no compiler flags it (a truth test of an element
  address written by a macro, `assert(&a[1] != NULL)`; in C `&a[1] == (int *)0`); the address tests without an index
  (`&s.x == NULL`, `if (&x)`: audit round R, note 5; accepted, the compilers warn); the lone zero the IL cannot tell
  from a literal (`{(0)}`, `{__extension__ 0}`, designated and nested zeros: question 339; accepted, clang reports
  them); `restrict` in the type of a cast or of a compound literal (`(int *restrict)p`: accepted, promises nothing by
  C23 6.7.3.1; with the model of `restrict`); the `unsupported_annotation` message's tail cites decision 0037 as well
  as 0064 for the `restrict` rejection (one tail per tag in `diagnostics.def`).

*From M4.5e1e2's first session (record 0064):*
- a model of `restrict` (question 326; `plan.md`'s M8 entry), with `-Wrestrict` (GCC flags `f(a, a)` at `-Wall`; no
  rule) and the reassigned parameter (`p = q;` then accesses through `p`: the compilers measured agree with the model,
  and C23 6.7.3.1 is arguable on it); the lone zero that is not a literal (question 325), where the IL cannot tell it
  (the continuation's probe P84 (a): the parenthesized and nested forms; above).

*From M4.5e1e1 (record 0063):*
- array designators, VLAs, zero-length and flexible members, pointers to arrays (`&(int[]){…}`), `[static N]`,
  `thread_local` and block-scope `extern` arrays, `__datasizeof`, `_Alignof` of an expression, C++ array literals; a
  compound literal whose element writes in a position other than a whole statement, initializer or list element
  (question 308's over-strictness); an unused block-scope array typedef (question 302, the warning sweep).

*From M4.5e1b (record 0060):*
- VLA parameters and `[static N]` (questions 230, 241); a local array shorter than `int a[4]`'s bound passed (silent
  at the front-end tiers; GCC `-Wstringop-overflow=` at `-O2`); `int a[0]` and `int a[const 3]` parameters (accepted,
  the compilers silent).

*From M4.5e1a (the warning sweep):*
- `_Alignof` of a scalar expression is accepted although clang warns by default (`-Wgnu-alignof-expression`), as
  before e1a; `register` without `&` stays accepted. Array designators wait for an EDG change that keeps the
  designator's expression (question 234). [round 3, item 1; round 1, B1]

*Earlier notes:*
- From M4.5c2a's planning (question 100): struct `?:`, comma and assignment values (`t = c ? s : u;`, `t = (f(), s);`,
  `(t = f()).x`) stay rejected, over-strict [c2a planning].
- From M4.5c2a (record 0044's M8 row): rejected or over-strict — a struct object argument, copy source or destination
  through a loaded pointer or a base with a side effect (`g(*w->q)`, `g(*p++)`, `return *get();`, `(*pp)->t = f();`), a
  compound literal in a loop condition, a `for` step or a `do` condition, a literal used as an lvalue without `&`,
  `volatile`/`_Atomic` literals, `&h.x` as a global initializer, a nested member initialized from a struct value
  (`{s, 1}`), in C++ a value aggregate with an effect beside another non-constant element and a folded `S{…}.x`, C++'s
  `s = S{s.x++, 0}` (defined in C++17, rejected `unsequenced_modification` with a message saying so), a C++20
  designated list skipping a nested member (`T{.z = 1}`), and a temporary with a nested struct member as an argument
  inside a variable's initializer (`int r = get(T{{1, 2}, 3});`: EDG drops its braces there) [c2a, audits].
- From M4.5c1 (record 0043): rejected or over-strict — out-of-order C designators (valid C; EDG #2904-D, C++ requires the
  order), brace elision over a nested struct (`-Wmissing-braces`), a nested braced element whose braces flag EDG drops
  (C++ `S s8{1, {s8.a, 0}}`, rejected as elision), a struct copy in a `for` step, `&s.x`/`&s.t` of an `uninit` struct
  local under `--strict-init`, `{.y = (*&s).x}` in a struct's own initializer (it forms `&s`), `&p->x` with only `live(p)`
  (`null-dereference`: `p` may be one past the end); not measured — member self-assignment `s.x = s.x` and
  self-comparison `s.x == s.x`; accepted with no native positive possible (`-Wextra` only) — a positional list shorter
  than the struct and C++'s `{0}`; positions — own-initializer rejections at the declaration's line [c1].
- Warnings: EDG's #550 on a global that code only writes and only contracts read (clang and GCC are silent; tests read
  such globals in code) [b2a]; record 0025 item 6's "still accepted" shapes (`RED == RED`, clang's
  `-Wparentheses-equality`, `-Wswitch-bool`, `-Wfor-loop-analysis`, `-Wmisleading-indentation`, GCC's
  `-Wmultistatement-macros`, clang's `-Wempty-body` on loops, R10 with a named constant or a constant expression, R7 not
  looking into a `?:` arm that is a comma ending in a constant); untested shapes `else ;` and `do ; while (c);` [M4.4c].
- Rejected more broadly than the compilers [M4.4c]: R13's `;` on the line after the condition and an empty macro
  invocation as the body; R7's `*` through both `?:` arms in every conversion to `bool`; R9 on a 0 or 1 right operand from
  a macro and R11 on an operand from a macro under a written `&&`. R10 and R11 apply in code only, R5 and R9 in
  annotations too (question 44).
- Over-strict, listed: `bool b = &g`, `!&g`, `&g == NULL`, `static int b = (&g == &h)`, C++ `static int *p = &a` of a
  `static` local [b2a audit 2 N6]; C++'s multi-level qualification conversion (`int**` → `const int* const*`), a
  definition that must repeat its prototype's `owning`, two indistinguishable declarations with `owning` [b1c3];
  `(*p = f(a)) + (*q = g(b))` stays `unsequenced_calls`, a caller breaking an exclusion resting on a value `requires` is
  reported `permission` before `precondition` [b1c2]; `restrict` beside a same-typed parameter with only `live` [b1b];
  `a && (y = x = 1);` and a discarded `a && (flag = x);` with a `bool` target [M4.3b note 5]; the pragma rule rejects
  harmless `#pragma clang/GCC diagnostic` (an allow-list would lift it) [M4.2b1 note 1].
- C++'s `p == NULL ? d : *p` with a `const` pointee stays rejected (an lvalue `?:`), with a readable message [b1b].
- `--strict-init` reads declarations, not paths (record 0042 item 8): it accepts an `uninit` local that was already
  given a value, a second `init(&x)` and a marked parameter passed on after a write, and rejects a null argument, a
  pointer local holding `&x`, a reassigned marked parameter and `init(c ? &x : &y)`; C++'s `&*q` is rejected in code
  (since 0032) where C folds it to `q` [b2b].
- An uncalled `owning` declaration is not checked (`owning` beside `reads(*p)` is reported only once the function is
  called or defined); uncalled `must_init`/`ref_to_uninit` declarations are [b2b audit 2 S4].
- Mode differences, not meanings: `x = ((void)(a > 0 && x > 0), 2)` is `uninitialized` in C and rejected in C++; `x ? RED :
  GREEN` as a value accepted in C and rejected in C++ (0018 item 8) [M4.4c]; `c >= +GREEN` accepted in C, rejected in C++
  [M4.2c note 1].
- Not on an allow-list, no wrong verdict: asm labels on globals; a user `environ`/`__progname` without the system header
  (fine on macOS, Linux unchecked) [b2a audit 2 N5].

**Any session (costs, tools, test shapes)**

*From the fourth session of M4.5e1e2's continuation:*
- **Tools:** the committed ones are `scripts/box_lane.sh`, `regen_vpr.py`, `vprdiff.py`, `rejections.py`; the
  fourth session's scratch is under `internal/pending/m4.5e1e2e/tools/`, and Part W promoted the lint's
  mutation and set-difference tools to `scripts/lint_mutate.py` and `scripts/lintcmp.py` (question 193; done
  2026-12-02).
  **The scripts behind the audit reports' headline counts were not saved** (`twotable_battery.py`,
  `h1_serial.py`, `regroup2.py`). [fourth session; the planning's survey]

*From the second session of M4.5e1e2's continuation:*
- Costs to shape tests by: a loop that reassigns an owning global's block took 75 to 78 s per harness call
  (both modes) on the box, the false-alarm pin of the reassigned owning member 69 s per mode; `calloc` of
  a structure near the cap about 21 s; a written atom with a moved pointer 28 to 35 s.

*From the first session of M4.5e1e2's continuation:*
- **The sequencing rows have nothing behind them.** For a call that holds a range over structures, a member
  array or a global array of structures, the `unsequenced` rows are the only check (with the rows made
  `assert true`, Silicon verifies the overlap: audit round C1, finding 1, replayed for Part C2's storages).
  They are pinned by C tests and self-test cases per storage; **each new storage or depth of Parts D and E
  needs its own pin pair** (`*_seq.c`, `negative/*_seq_unsequenced.c`) and so do `f__wf`'s ghosts
  (`*_wf.c`, `negative/*_wf_division.c`).
- Costs to shape tests by: each structure local with a member array of structures adds about 45 s to its
  function on the loaded box (six in one `main`: no verdict in 300 s); two `reads_range` over one structure
  type in a function with a loop took 81 s, and its error twin got no verdict in 560 s.
- Mechanics that cost time: the harness cannot pin an exit 3.

*From M4.5e1e2's first session:*
- **Any session that writes tests over arrays of structures:** two-leaf structures and at most two such arrays
  in one function; several `assert false` in one vacuity twin only if no path passes two of them (Silicon stops
  a path at its first failing assert); `box_lane.sh ship` leaves untracked files in a lane (`git status --short`
  there must be empty before a joined proof), and a snapshot name must be fresh for every ship (a re-used name
  fails silently on a non-fast-forward fetch).

*From M4.5e1d (record 0062):*
- the false facts over sums of 3–4 elements take 226–356 s of Z3 on the box against about 30 s on the Mac
  (`tests/long/memory/negative/pure_sum_caller_write_between.c`, `pure_check_local_false_fact.c`, question 285); a
  cheaper unfolding at a `check` would be an encoding change (record 0062 item 7).

**Standing** (no session; act when the code is next touched)
- *From M4.5c2b:* call-site messages for a load-rooted callee place use the callee's spelling (`**pp`), not the
  argument's (`*p` for `&p`); `need_lb` is conservative (any by-name cell write gives every loading place a loop-entry
  snapshot: more case splits, no verdict); a loop moving a pointer between two parameters' objects through a global root
  (`gp`) hits 0040 item 5's swap false alarm like a local pointer does (question 79, M4.8); the existing `.map` texts keep
  `(p->q)->x` for invariant reads through a pointer member (P69's pins), while new load-rooted contract places are spelled
  as written (`Expr::user_spelling`); three S35 contrast fixtures expect `verified` of an unsound form on purpose
  (`s35_n_bodiless_retarget_nocheck`, `s35_o_old_chain_state_postdisjunct`, `s35_f_reads_fact_unguarded`), each beside its
  must-fail twin; `site_guard` reached in a loop annotation with a heap-reading guard is an internal error (unreachable:
  `resolve_written` lowers those guards) [c2b audit 2 N4–N6].
- *From M4.5c2a:* a write by name to a member of a struct LOCAL or a by-value parameter's copy in a loop still reaches
  every automatic place of its field (0043 item 11); globals got the precise rule (record 0044 item 8), locals would change
  existing programs' Viper (completeness only) [c2a]. The lint's `Addr` rule for struct-global rows cannot tell two struct
  types of one shape apart (the `.vpr` names no type on a global; the encoder and `check_program` match the types) [c2a
  audit 2 S4]. A hidden compound-literal local is named by its type's spelling (`(struct S){...}`), not its source text;
  a returned struct's dangling pointer leaf is reported without naming the leaf (`a.q`) [c2a audit 2 N9]. The Error
  messages page and record 0043 item 7 had quoted a copy message ("copies `s`, whose member …") the tool never printed;
  the page now quotes the printed one [c2a].
- *Fail-closed corners from M4.5c1:* `overlap_pairs` compares only the two addresses when both pointee types are equal,
  the `one_type` path filter skips reads-sum terms, `f__wf`'s equal-ghost skip for one root with two paths: complete only
  while types prevent `p == &q->t`, a miss costing Silicon's own error (exit 3), never an assumed fact (record 0043 item
  9) [c1 audit 2 N2]; storing `&p->t` into a cell skips `ptr_use`'s early `WF_S` row, asserted where it is assumed
  [c1 audit 2 N3].
- *By design:* C++17 sequences `g += f()` and `*p = (**pp = 5)` (the right operand first), but 0039's C rule stays in both
  modes [b2a N9, b1c3 N4]; `return p = &x;` and `int *r = &x; return r;` stay accepted (the caller's first use fails
  `lifetime`; questions 65, 70) and EDG's #1056 prints beside an R14 rejection [b1c2]; in an invariant `==` is identity
  with no liveness check [b1c1 note 7].
- *Messages:* `-Dfalse=1` (a program macro over vlibc's contract text) is reported three times, at the platform's
  declarations of `abort`/`exit`/`_Exit`, as "cannot be defined here"; it should point at the command line [d1 audit 2
  note 6]; a `#line` in a vlibc header is reported with the `#pragma GCC system_header` message (record 0046 item 3) [d1].
  `int *volatile gp` is named "volatile int *" [b2a N7]; an `annotation_mismatch` between declarations written
  by one macro names the parameter by position [b1c3]; `cerastes_old(*p)` in a loop invariant is rejected in C as "a
  conversion to or from a pointer type", in C++ as `old_outside_ensures` [b1c1]; rejection texts end "(decision 0012)" or
  "(decision 0037)" where a later record decides them, and the type message still says "only integer types, bool and the
  enumerations … are" [M4.2a–M4.2c, b1a, b1c1]; a block-scope `extern const` naming an internal-linkage C++ constant is
  called "a static local variable" [M4.2b1 note 2]; C's `case -1:` over an enumeration prints 4294967295 [M4.4a note 7];
  `d == (x ? (y, RED) : GREEN)` gives one diagnostic in C, two in C++ [M4.4b1 note 2]; lowering's
  internal-inconsistency diagnostics have no position; two failing `requires` clauses at one call print the same
  message twice (tests choose contracts that fail once) [M4.4d]; prototype `must_init` and definition `ref_to_uninit` give
  two `annotation_mismatch` errors (one per attribute), and two marker errors with one tag on one line collapse to one
  (`reject()`'s de-duplication); the markers' rejections end "(decision 0037)" like every `unsupported_annotation`; an
  unframed post-state read through an alias of a `ref_to_uninit` parameter (`ensures(*q == 1)`, `q == p`) is
  `permission` in `f__wf` and also `postcondition` at the return [b2b].
- *Positions:* with a `continue` in the body, a written atom's back-edge error is reported at the loop statement
  [b1c3 N3]; a loop body without braces likewise (no test) [b1c1 S5]; in C++20 a loop's IL position is its first
  attribute's (P59).
- *Fail-closed checks and their limits:* the memory-order check cannot see obligations that read cells, inline reads, or
  a set that is too large (0039 item 4, 0026 item 4; pinned by the audits' probes) [b1c2]; the termination-set fix was
  not re-audited (smaller sets are the safe direction; `noreturn_call_in_expression_termination.c`) [b1c2]; item 2's
  checks of M4.4c read the placement emission uses, a set computed too large is still invisible (pins
  `call_write_noreturn_divzero.c`, `never_returns_call_divzero.c`) [M4.4c]; `Acc::owner` can point at a dead stack `Full`
  of a then-arm while the else-arm is lowered (safe today; a heap-stable id would be sturdier) [b1c2 note 2].
- *Trusted reasoning checked by counterexample, not proof:* `f__wf`'s added facts (aliasing values equal, a `reads`
  place's post value equals its pre value, `owns` pairs distinct in one clause list) [b1b]; by-name cell checks are
  `permission`, so an encoder bug dropping a cell's permission would read as a user error (a VIR hook could pin it) [b1b].
- *Not re-audited* (the cap): b1c3's second B1 fix (in a contract, every pointer conversion changing pointee
  qualifiers, and `owns`/`owning` of a `const` place, rejected; pinned by `reject_contract_qualifier_*`,
  `reject_owns_const_*`, `reject_owning_const_int.c`) [b1c3].
- *Self-test pins:* the VIR self-test's written-atom cases pin failing rows by index (`fail_only(category, loc, count,
  index)`), so a change in row order breaks them, not a verdict [b1c3]; the VIR mask cases pass with either encoding by
  design [M4.4d round 2 note 10]; `calls_drop_exact_set_hook_off` duplicates `calls_fixed_order_hook_off` (harmless)
  [M4.4d].
- *Lint:* a `Perm` local as a non-first target of a multi-target call is not seen, an invariant's `acc` amount is not
  required to be a `Perm` local, and the "while without decreases" rule reads the first line holding `{` as the body
  [b1c1 note 8, M4.2a note 7]; the lint of `%` and `\` reads only the divisor and exempts the prelude bodies by name (the
  guarantee is structural: `low::mod_pow2`/`div_pow2`) [M4.4d]; `lint_flags` checks the flag on the line after the write
  only [M4.3a note 3].
- *Tooling:* `build/cerastes verify --keep-vpr` with no path writes `<stem>.vpr` into the current directory (P60) [b1c2];
  `mutate.py` does not mutate namespace-scope initializers, a literal mutated past `9223372036854775807` changes type,
  `--list` is slow under load, a mutation wrapper's cap must stay above the driver's `--timeout` (or Silicon processes are
  orphaned), `drop-complement` on a C++ destructor and `swap-bitwise` on `(T)&x` give stillborn mutants [M4.2b1 note 7,
  S3 note 2, M4.2a note 6, M4.4b1 notes 4, 7]; the walker oracle cannot tell an orphan closure copy from the used one, a
  phantom `on type <unnamed>` line could pass, and it lists neither a first declaration's own attribute after the
  parameter list nor one on a template definition [M2 audit B note 6, M4.4b2 note 5].
- *Driver and platforms* [S5]: `posix_spawn_file_actions_addchdir(_np)`'s result is not checked and Silicon is given the
  relative `program.vpr` (passing the absolute path removes it); `LC_ALL=en_US.UTF-8` may not exist on a bare Ubuntu;
  C++'s `assert((bool)x)` loses the user's cast on Linux, `assert(E::b)` with a scoped enumeration compiles only under
  glibc; `__thread` and the x86 GNU attributes are accepted on Linux only (0031 item 7); a hand-written
  `((void)sizeof(x++), x) ? (void)0 : __assert_fail(…)` on Linux matches and verifies (sound; require the `sizeof`'s
  operand to be a call of `__assert_single_arg`); the glibc matcher's near misses can only run against glibc
  (question 59).
- *Recognition by name or shape:* `assert` by its macOS expansion and `__assert_rtn`; the character-literal trigger
  compares VIR type names (`int_kind` would be sturdier) [S3, M4.4b2 note 3]; the noreturn trust checks a routine's first
  declaration (source sequence lists, on since M4.4b2, can now make it exact, and the libc table's "declared only in
  system files") [M4.2a note 1].
- *Fail-closed corners and unreached guards:* `names_object` false on an unknown node kind; a C case value of an unknown
  shape; defensive branches with no test (M4.1's undetermined `break`/`continue` target, a non-integer scrutinee, a case
  value of another type; a declaration directly in an unflattened generated block; a `cerastes::` attribute on a label;
  `comparison()`'s raw operands of two enumerations; "an enumerator whose enumeration this version cannot find";
  `enum_case_value`'s constant without `expr`; the exit-3 paths for emitter problems and "encoded twice", only
  `--selftest` sets the flag) [M4.1–M4.4a].
- *Accepted shapes worth a test:* `0 && (x = 1)`, `1 || x++` (folded, rejected); `assert((note(x), x >= 0))` (rejected by
  `check_program`); `decltype(x++)` (accepted, clang warns); a `_Noreturn int main` in C23 (only C++ tested); a typedef
  whose first reason is not an array is rejected only at a use; `_Static_assert(1.5, "")` names its type in C but not in
  C++ [M4.3a, M4.2a, M4.4b2]. Not pinned: a bare `p;` with `p` dangling reports `lifetime` (EDG's #174, and #550 in C++,
  keep it out of `error` tests; the `(void)p;` twins pin the rule) [b1a].
- *Costs to watch:* liveness checks at every pointer use cost about 1.5–1.7× time and text on S26's scale program; deep
  `^` mask chains are fast to depth 32 for range claims, identities only to the measured depth (0027 item 4) [M4.5a].
- *EDG, not chased:* in C23, `typeof(*cp)` for a `const int* cp` drops `const` (P53; harmless for `cerastes_old`) [M4.5a].
- **Lint:** `owner_assignment_ok` admits `held_X := <x> != null` anywhere. This is harmless (audit round 2 on C/D,
  N2), but it is a place where a later rule could be tightened. [d2b2a]
- **Toolchain-dependent facts found:** EDG's CMake takes `EDG_BASE` from the building compiler (bootstrap names the clang
  base); EDG's clang-18 emulation differs on eight tests (record 0053 item 11); with clang 18 and 20 vlibc's `<stdlib.h>`
  shim meets glibc's declarations with an incompatible linkage through libc++'s `<coroutine>` (question 170); glibc
  2.39 has no `__assert_single_arg`, the C23 one-argument `assert` the encoder matches (0031 item 5); ShellCheck 0.9.0
  (Ubuntu 24.04) adds SC2015. [S8]
- **Argument order:** GCC evaluates a call's arguments in another order than clang; `f(g(x), std::move(x))` lost
  `x` in the GCC build (`vir.cpp`'s builder, fixed). The GCC-built profile now catches such code, and clang-tidy's
  `bugprone-use-after-move` finds it on any compiler (the audit ran Homebrew's clang-tidy 23.1.1 over all 29 TUs of
  `build/cmake/compile_commands.json`: only the two fixed lines); a lint step would need a pinned clang-tidy. [S8 audit]
- **The position map accepts a row without a file** (`src/viper/posmap.cpp:25` stops the run, exit 3, only for a row
  without a line or column): adding `e.file.empty()` (and an empty `note_file` when there is a note) would make a lost
  file fail safe on every compiler, must-verify tests included (invariant 7). Not done in S8: the VIR self-test's
  synthetic programs may have rows without a file, so it needs a full-suite run. [S8 audit, should-fix 2]
- `include/cerastes.h`'s fail-closed `#error` (the cerastes front end without its attributes, record 0008 item 2) is
  one line again under `clang-format off`, now at line 42 (was 40); no test reaches it (reviewer round 1 S3). [S7]
- **Stale fact found, not fixed:** 0005 item 5 still describes the upstream-only submodule guard that 0009
  superseded. (`register_attributes.h` no longer counts the attributes; `plan.md` §0 now marks `internal/soundness/`
  as M5's.) [S6]
- **`examples/dev/`** is in the policy lists but has no files: the developer guide quotes test headers in `text` blocks
  (0049 item 5). [S6]

## 4. Session plans

**Rules for every session** (memory `session-size-few-hours`):
- **Size:** what fits in one context, under about 12 h unless a reason is given (owner, 2026-10-30, question 77; was
  ≤ 4 h), with fixed scope and stop rules.
- **Up front:** owner decisions and pre-approved expectation changes are asked before the work.
- **Invariants:** the decision record before code (6); must-verify and must-fail pairs (2); docs in the same session
  (8).
- **Team:** Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build; il-analyst:
  probes, IL evidence, Silicon spikes, `src/vir` + `src/viper`; test-mutator: tests, harness, compiler matrices,
  `mutate.py`; **from the plan of 2026-12-01 a fourth, the lint-owner** (a `test-mutator` instance that holds
  `scripts/lint_viper.py`, its self-test and the mutation battery; the owner, question 407; three before, with the
  lint the test-mutator's)) and the soundness-auditor, **Fable at `xhigh` again from 2026-12-03** (owner; Opus at `xhigh`
  from 2026-12-01; Fable at `xhigh` from 2026-11-25; Opus before; one round per diff plus a re-audit of blocking
  fixes; should-fix items not taken go to §3). The orchestrator is **Opus at `xhigh` from 2026-12-04** (owner:
  Fable's weekly use ran ahead of all models'; Fable at `high` from 2026-12-03; Opus at `xhigh` from 2026-12-01; Fable
  at `high` from 2026-11-25; Opus before): the main session, started with
  `claude --agent orchestrator --model opus --effort xhigh`
  (`.claude/agents/orchestrator.md` holds what the pasted opening prompts repeated; the plan names the records it
  reads and its starting section, `plan.md`'s "Session protocol"). It consults a Fable advisor (owner,
  2026-11-10); **from M4.5e1e1 every question goes to the advisor first, and to the owner only if the advisor
  cannot settle it** (owner, 2026-11-25; §8). **A session's plan assigns the work** (owner, 2026-11-11: the
  orchestrator does not decide the ensemble): section 2 of M4.5e1e1's and M4.5e1e2's plans is the model, and from
  M4.5e1e2 the plan also holds each agent's briefing, ready to send (owner, 2026-11-25; section 12 of the
  continuation's plan is the latest). At most
  four Sonnet agents are alive at once (three until 2026-12-01). Every role is a chain of instances, each started from its predecessor's
  state file (`build/<session>/<role>-state.md`): M4.5e1e1 needed four of each role, the auditor included (a fresh
  auditor per round). The il-analyst is replaced, never resumed, after the spikes and wherever the plan says
  (`lower.cpp` is 24,893 lines). `lower.cpp` and the VIR files have one holder at a time, with a commit or a snapshot between; an agent that needs the file
  while another holds it asks the orchestrator. Each report also goes to `build/<session>/<role>-report-<n>.md`.
- **While working:** single-file runs (`build/cerastes verify` directly: `run_tests.py` locks `build/vpr`); builds
  serialized (`lockf build/<session>/build.lock cmake --build build/cmake`).
- **`check.sh` once, at the end, after the last code change** (owner, 2026-11-09: "Since each run of check.sh now
  takes hours we should change our future work to run it less"; targeted runs and the neutrality regeneration
  before it), **on the x86-64 box only, never the Mac** (owner, 2026-11-09: "limit to just the linux because it's
  much faster, and doesn't lock up the local machine"): the branch as a git bundle into the full check's directory (commands: §3, "M4.5e2's later sessions"), not S8's `ubuntu-26.04`
  container, `~/cerastes-s8/p-ubuntu-26.04`, then `scripts/check.sh` there. Every other test run is on the box too
  (owner, 2026-11-24; §6): the Mac builds to compile.
- **A test budget** (owner, 2026-11-25: "I believe a wasteful amount of testing is occuring and these sessions are
  taking 10-12 hours each. If that's needed so be it"). A session's plan lists every test run with its reason
  (M4.5e1e1's section 3 is the model), and a run that is not listed is not made: byte identity of the kept Viper
  (`vprdiff.py`) stands in for re-running a test; a new test runs once, at its part, timed on the box; no full
  `run_tests.py` outside the one `check.sh`; spike fixtures and test files are capped. Never cut: invariant 2's
  pairs, the audit of each `src` commit, the neutrality gate, the one full check.
- **x86-64:** the EDG suites on the x86-64 host are their own session, but any x86-64 test run a session needs goes
  to `matt@clang4.cpp.al` automatically (owner, 2026-10-29: not Docker multi-arch on the Mac, which is only the
  fallback when the host is down).
- **Records and plans:** a record takes the next free number when it is written (0064 is M4.5e1e2's; 0065 is M4.5e2's,
  filed by its first session from its plan's section 7; 0066 is the next). The approved plan is saved as `.claude/plans/<milestone>-<topic>.md` (plan.md, "Session
  protocol"); a sub-session that plans again after its spikes saves that plan the same way.
- **What a worktree takes with it** (owner, 2026-11-09, question 193): session tools and spike summaries are
  committed. `vprdiff.py` and `regen.py` were lost with d2b1's worktree and again with d2b2a's, and so was S39's
  summary. From M4.5d2b2b they are `scripts/vprdiff.py` and `scripts/regen_vpr.py`, and a spike's summary goes into
  `internal/il-inventory.md` beside its probes. e1b's rejection rerun (`r3.sh`, `widen.sh`) was lost the same way;
  from M4.5e1c it is `scripts/rejections.py`.

Finished sessions: `plan.md`'s Done table has a row each, `.claude/plans/` their plans (from M4.5b1a on),
`internal/status.md` their results and the commits it names. The warning sweep (was M4.4e) is an M8 entry in
`plan.md`.

**Pending side sessions** (none blocks another session; `plan.md`, "The order of what is left"):
- **The lint session S9** (owner, 2026-12-01, questions 408 and 409; `plan.md`'s row; at any time after Part W of
  M4.5e1e2, since the re-plan of 2026-12-01: it needs Part W's tools, not the rest of M4.5e1e2): lint
  only, no `src/`. The three older weaknesses at guard and amount sites (audit L3 of the fourth session, finding 7),
  the regrouping weakness still open at `alloc_struct_*` and `copy_arr_*`, and the partner-sum amount of question 357
  admitted with refusing twins and an audit read (the two tests under `internal/pending/m4.5e1e2c/` restored). Its
  tools are the ones Part W promotes (`scripts/lint_mutate.py`, `scripts/lintcmp.py`). **Part W added** (the owner confirmed
  them on 2026-12-02, "Follow recommendation" for each of questions 438 to 442; §8): question 439 first (a structure global's group in
  `program_start` restated consistently lints clean, and `program_start`'s facts are assumed), then 438, 440, 441 and
  442; `plan.md`'s row lists them. With them the row has taken in more than ten forms, so it is planned again before
  it runs (`plan.md`, "Against depth", rule 2). Its admission tests are named `test_admission_*` in
  `scripts/test_lint_viper.py`, so a fix sees which test to turn into a refusal. **Not taken in Part W, because its
  code was frozen for the one full check before the last audit's verdict** (the advisor; audit round LW3, a
  should-fix that is text only): the docstring of `test_433_the_combine_clears_a_witnessed_group_by_the_run_of_its_entrys_type_only`
  says "ten fixtures" (nine yielded twins) and that no real text decides the pinned run (the real-text
  `PartESrangeTests.test_one_receivers_requires_at_one_type_and_ensures_at_the_other_is_refused` does; record 0064
  item 17 has it right); LW3's optional additions: a twin of that partial restatement on fully emitted two-type text
  (the auditor's `restate-q` of `e1e2f_lw2_r3d_no_cross_c23`, built by `pinmut.py` in `internal/pending/m4.5e1e2f/audit-probes/LW3/`) and a
  `lint_mutate.py` class for it (no class generates it today).
- **The EDG box session** (§4.1, pending since M4.2c).
- **The vlibc `<stdlib.h>` shim session** (owner, 2026-11-09, question 170: "Follow recommendation using a vlibc
  session"). With clang 20 and 18, vlibc's `<stdlib.h>` shim meets glibc's declarations with an incompatible linkage
  through libc++'s `<coroutine>` (`reject_coroutine.cpp`'s `incompatible_linkage_specifier`; record 0053). A vlibc
  session finds the cause and fixes the shim; then the clang-20 profiles drop their exclusion
  (`scripts/ci_toolchains.toml`).
- **The claims audit is not done** (owner, 2026-11-04: "I can have the soundness auditor run in a different session"):
  a read-only soundness-auditor pass over `bb41d55..s6-tutorial`'s pages (`pages/tutorial/`, `pages/dev/`,
  `overview.adoc`), the policy-list diff and the website's paragraph, for statements that are false or overclaim about
  behaviour, trust or a result's meaning; its fixes are doc edits plus a rerun of the changed examples. [S6]

### 4.1 EDG box session (pending since M4.2c)

**EDG box session after M4.2c** (owner, 2026-10-22). The owner merged `0022` into the fork's `cerastes`
(`f0ed5525af`, which also brings upstream `main` `ec2f12cffa`, 11 commits after `21065e551e`) and M4.2c moved the pin
there (`check.sh` green, every `.vpr` byte-identical, the three #2656 tests added). Still to do on the box: (1) the full
suites at `f0ed5525af` in both 64-bit configurations (`changes,regressions,imported,edg,cwg,stdlib`; known `cwg1835`,
`cwg2881`), and whether `0022`'s `.rto` needs `edg_x86_32` overrides; (2) old §11 question 16: reproduce the C
enumerator-list typing on unmodified upstream and draft its bug file (no fork fix). Clean builds every run (memory:
stale binaries after a failed link). (3) **`#if`** (owner, 2026-10-23, M4.4b planning; old §11 question 32): EDG folds a
preprocessing expression with no diagnostic for an unsigned wrap (`#if 0u - 1 > 0`), and in C23 its signed overflow is
#61, a warning verify mode suppresses for bodies; nothing reaches the IL (`preproc.c:460-491`). A fork commit adds a
discretionary diagnostic, distinct from #61, for a preprocessing expression whose arithmetic wraps or overflows, with
`GH-*` tests and the full box suites before the pin moves; the cerastes driver then makes it an error in verify mode.
(4) **The upstream merge** (owner, 2026-10-29, M4.5b1c2 planning: deferred to this session rather than done at a
session start): the fork's `cerastes` is 29 commits behind upstream `main` (`a0325e00e6`, fetched 2026-10-30 at
M4.5b1c3's start); merge it
(never rebase), run the full suites on the box, then move the pin with `check.sh` green and the goldens' diffs reviewed.

### 4.2 M4.5 Pointers (sessions b1–f3; designed in M4.5a)

**The design** is records 0028 (the memory model: E2, the `Block` domain, liveness, explicit checks), 0029 (the
annotations and C's spec functions), 0030 (vlibc), 0032 (b1a's slice) and 0033–0036 (the four axioms); evidence in
`il-inventory.md` "M4.5a" and "M4.5b1a"; the encoding pinned by the fixtures in `tests/viper-smoke/memory/`.

**The VeriFast port inventory** was `build/m4.5a/ports.md` in M4.5a's worktree (gitignored, and gone with it); its
conclusions are below per session. `malloc_block.c` holds no `malloc` (an address-taken struct local);
`insertion_sort.c` is a linked list whose ghost machinery is not portable as written (an array insertion sort in
M4.5e2 replaces it as a benchmark); 14 of the 22 files run VeriFast with `-disable_overflow_check`, so their ports
need `requires` bounds; `functions.c`'s predicate families and constructors, consumed fractions, backward `goto` and
`open_module` are M8 entries.

**Finished: b1a to e1e1** (records 0032–0063). `plan.md`'s Done table has a row each and `.claude/plans/` their
plans; the narrative of their splits is in `git show 2430529:internal/handoff.md` §4.2. Each session rejects what a
later one makes precise (fail closed). **Sizes against estimates**, for the next plans: M4.5d2b2b landed about 2,750
`src/` lines against 1,700–3,300; M4.5d2b2c about 900 lines of `lower.cpp` against 295–495 (the owner's in-session
answers, questions 206–214); M4.5d2b2d about 1,960 against 740–1,170 (the audits' fixes); M4.5e1a +1,943/−93 without self-tests (+3,457 with
them) against 2,200–3,450; M4.5e1b +2,754/−155 (+6,289 with them) against 2,050–3,050; M4.5e1c +3,514/−294 (+6,038
with them) against 1,500–2,200, with one cut; M4.5e1d +3,654/−195 (+5,721 with them) against 3,350–5,000 (a design
check against `lower.cpp` calibrated on what e1c landed), with no cut, in 11.5 hours; M4.5e1e1 +4,944/−439 (+7,596 with
them) against 2,940–5,525, with no cut, in under eight hours without the box check (its commits: plumbing with
global arrays and computed types 2,280, array members 2,116, structure values 665). M4.5e1e2's estimate
(4,700–8,450 in six parts) was calibrated on those commits and on three read-only surveys of the tree at
`45d26bc`; its first session landed +2,387/−306 (+4,852 with the self-test cases; about 330 of them the
`restrict` rules) against 1,400–2,400 for Parts A and B, in 9 h 50 with the box check run twice. The
continuation's estimate (3,700–6,700 for Parts C1, C2, D, E and F, a net removal for Part R) is the first plan's
raised by a fifth, with four read-only surveys of the tree at `f313023`.

**Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
and no others; a pin whose construct stays rejected keeps its `expect:` line, and only its message and `Pins:`
comment name the new session.

**M4.5e1 Arrays** (planned 2026-11-11; `.claude/plans/m4-5e1-arrays.md`; questions 226–228) is done but for e1f:
records 0059 to 0064, a row per sub-session in `plan.md`'s Done table, their plans in `.claude/plans/`; the table
of its seven sub-sessions as it stood is `git show 9b785a0a:internal/handoff.md` §4.2. **M4.5e1f** (range call
rows: the minimum read amount over a range, question 238, and `owns_range`'s row order D, question 242) was
planned after e1c from its spike S45 (r) (`.claude/plans/m4-5e1-arrays.md` section 10; §3 "M4.5e1f") and runs
at any time.

**Since the re-plan of 2026-12-01** M4.5e1e2 had one session left, Part W, which is done (2026-12-02); e1f keeps
its name and runs at any time, and no new name goes deeper than three levels (`plan.md`, "Session protocol", "Against depth"). The
order of the sessions below is `plan.md`'s "The order of what is left": M4.5e2 (planned 2026-12-02), then f1 to f3, then (in §4.3)
M4.6 and M4.7, then M4.5e3 and M4.5e4, then S10 and M4.8.

No sub-session plans again after its spikes any more: the owner had e1b, e1c, e1d, e1e1 and e1e2 each planned in
full (2026-11-11, 2026-11-23, 2026-11-24 and twice on 2026-11-25), each probe and spike with a table of what is
built per outcome. A plan too large for one session is run under the 12-hour rule (question 310): the parts not
begun run from the same plan in a continuation session. **One exception so far** (owner, 2026-11-25): after
M4.5e1e2's first session the owner had the rest planned again, since that session revised its record in eleven
items, found a soundness hole outside its scope and left four owner questions; the continuation's sessions run
from that second plan, with no third planning.

**M4.5e2 Pointer arithmetic and heap arrays** (planned 2026-12-02; **session 1 is done, 2026-12-02/03: Step 0, Parts A and B and Flips P, record 0065 filed; session 2 is done, 2026-12-03: Step 0 with spike S52, Part X and Flips X; session 3 is next, from Part C**).
Everything is in its plan, `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`: the scope by part with
what needs each part, the survey facts and the traps (section 5), record 0065's rule text with the tables of
probe P86 and spikes S51 to S54 (section 7), the parts with their owners, proofs and audit rounds (section 8),
the Flips (section 11) and each agent's briefing (section 14). It is one plan for every session of the row (five
expected; the owner, question 446); a later session is started with `M4.5e2, session <k>, from Part <X> (…)`,
runs the plan's Step 0 on its own base and re-surveys any part planned more than a session ago. What the plan
leaves to other sessions is in `plan.md`'s rows of M4.6 and M4.8 and in M8's entry "From M4.5e2's plan". The port
sources of the later sessions are `internal/pending/m4-replan/d-port-sources.md` (`~/Documents/verifast`).

**M4.5f1 Predicates and pure functions.** Predicate bodies encoded (0011 item 4 lifted), `fold`/`unfold`,
non-recursive predicates, pure functions over predicates; e1d encodes read `pure` functions and their calls
(question 227) and leaves M4.5f1 the rows of its plan's section 1 table. Port: `cell.c`. R1–R13 and the
static-assertion cross-check reach a read `pure` body from e1d, and `predicate` bodies here. **From Part W
(question 430):** when it lifts `pure` functions over structures, it writes the type witness on Viper `function`
heads and makes the lint read a `function`'s clauses against the structure types' tables (record 0064 item 17;
today no C program reaches such a function, and a `pf_…` definition check takes no witness: fail closed).

**M4.5f2 Recursive predicates.** A linked list (push, pop, length), recursive owning fields (`next`), leaks inside
predicates (0028 item 6). Ports: `stack.c`, `sum.c`, `popn.c`.

**M4.5f3 Lemmas and ghost sequences.** Its record decides whether lemma functions and ghost sequences are in M4 (they
are needed for content specifications: `strlen`'s zero-terminated string, `memcpy`'s and `memcmp`'s contents).
`internal/upstream/attribute-registration.md` Appendix A lists the open design points. Ports: `reverse.c`, `sum_full.c`,
`push_all.c`.

**M4.5e3 Quantifiers over structure members** (was Part F of M4.5e1e2; the owner, 2026-12-01: after the critical
path, first of the breadth sessions; M4.8 needs it). Record 0064 item 14 as written (question 412): F1a, F1b, F2
and F3, after spike S50. Its material is in `.claude/plans/m4-5e1e2f-arrays-of-structures.md` (section 5.4: the
site list and eight traps, the first two unsound if a gate is lifted before they are closed; section 7's "Before
Part F"; section 8's tables; its Flips), read at the tree of 2026-12-01. **Its planning re-surveys before it
relies on a line:** Part F's survey of 2026-12-01 was over twice the estimate of the plan before it. Estimate 2
sessions, likely 3.

**M4.5e4 Array shapes** (was Parts G and M of M4.5e1e2; the owner, 2026-12-01: after the critical path; M4.8 needs
it). The rest of three dimensions (G1 a range over structures with a matrix member, with question 397's
measurement; G2 static storage; G3 members) and a matrix of structures in every storage (M1 to M3, after probe
P85 and spike S49; the owner, question 411). Material: the same plan's sections 5.2, 5.3, 7 and 8 and its Flips,
re-surveyed. **Its planning first decides, with a measurement, between one more leaf type per shape and building
the new shapes on `vir::LeafPath` beside the existing code** (question 421):
`internal/pending/m4-replan/b-per-shape-code.md` has the 49 per-shape sites of `lower.cpp`, the lowering's share
of what a shape costs (about 39% of the growth of lowering, encoder and lint over M4.5e1e2's five sessions) and the
five obstacles to a behaviour-neutral refactor. Estimate 3 sessions, likely 4 to 6.

### 4.3 M4.6–M4.8

**M4.6 Chars and strings:** string literals as read-only arrays, `char` buffers, vlibc's `<string.h>` (`strlen`,
`memcpy`, `memcmp`, `strcmp`: contracts on the standard names, and implementations `vlibc_strlen`, `vlibc_memcpy`,
`vlibc_memcmp`, `vlibc_strcmp` verified in vlibc's CI, record 0048; M4.6 decides the rule that verifies vlibc's `src/`,
0048 item 5), `main(argc, argv)`; character
access to other objects stays rejected (0028 item 1); `c | 0x20`-style case bits are decided (0027). Ports:
`strlen.c`, `memcpy.c`, `memcmp.c`. Open point: a zero-terminated buffer of unknown length needs a recursive predicate or a
built-in notion (M4.5f3 decides). **`const` objects in the model** (owner, 2026-10-30, question 78, the recommendation):
field names ignore `const`, so record 0040 item 2 rejects, in a contract, every pointer conversion that changes pointee
qualifiers, every comparison across them and every `owns`/`owning` of a `const` place (fail closed, after M4.5b1c3's
audit round 2 B1 and its re-audit); `char *strchr(const char *s, int c)` with `ensures(r == NULL || r points into s)`
needs them. M4.6 models a `const` object as a cell the function holds below `write` after its initializer (record 0028
amended: allocation, scope exit and `owns` of a `const` place), then lifts those rules; `&K` of a `const` global and an
address-taken `const` local (M4.5b2a's pins `reject_address_of_const_global.c`, `reject_case_const_address_taken.cpp`)
come with it. **From M4.5e2's plan:** a `char` buffer on the heap (`malloc(n)`, `calloc(n, 1)` for a character type)
stays rejected there and is M4.6's.

**M4.7 Function pointers:** contracts on function types, calls through pointers; ports of `tutorial_solutions/byref.c`,
`examples/functions/functions.c` (without its predicate families, an M8 entry).

**S10 Security evaluation** (the owner's addition to M4's acceptance, 2026-11-27; a session of its own by the
re-plan of 2026-12-01, question 426): a Claude Mythos 5.2 agent evaluates the whole application, the analysis of
pointers and memory management first; after every other session of M4 and before M4.8 closes. Its findings are
fixed in M4.8, or in a session of their own if they do not fit there. Its planning decides the method and who
runs the agent; nothing about it is designed yet.

**M4.8 C parity close-out** (needs, since the re-plan of 2026-12-01: M4.5e2 (no seam: question 427),
M4.5f1 to f3, M4.6, M4.7, M4.5e3, M4.5e4, M4.5e1f, S9 and S10; it also takes question 287's internal error)**:**
the VeriFast C differential set (the ports above, run with VeriFast in Docker as M5c
sets up, or recorded outcomes), the full mutation run over the M4 tests and the verified doc examples never mutated
before (owner, 2026-10-27, §8 question 10), the mask positives with mutants of a mask constant counted as "undecided"
(§8 question 49), the cost of aliasing `reads`/`live` parameters (§8 question 66: fix it here, e.g. Silicon's joins
or a per-call split order; record 0037, Consequences), with it the false alarm of written atoms on moved pointers (owner,
2026-10-30, question 79, the recommendation: per-place liveness amounts at the loop head, or the share named by the
parameter's ghost amount; pinned by `tests/memory/negative/loop_written_moved_owns_false_alarm.c`, §3), the Memory and
ownership page complete, M4's acceptance (plan.md),
and the deferred list for M8
(unions, floating point, `volatile`/`_Atomic`/`_BitInt`/vector types, variadic functions and `printf`, several
translation units, concurrency). **From M4.5e2's plan** (record 0065 item 1; the owner, question 466): two range
atoms, or a range atom and a cell atom, on one parameter (so `owns(a[i]) && owns(a[j])`; record 0060 item 1); heap
arrays of structures with an array, `owning` or marked member; arrays of owning pointers; a range atom written in a
loop invariant if that plan's spike S52 (c) leaves it rejected.

### 4.4 M5.0 and M5 — type traits and generic templates (designed in the M4.1 session)

**M5.0 Type traits** (owner, 2026-10-26, old §11 question 39; `plan.md` "Before M5"). After M4.8 and before M5a. M4.4b2
skips a static assertion whose condition calls a function, uses a type trait (`enk_builtin_operation`, a variable
template such as `std::is_integral_v<T>`), a concept-id, or names an entity of a system header (`std::numeric_limits`).
M5.0 decides how cerastes reads such conditions (and type traits elsewhere: contracts, `if constexpr`), so that M5's
integral `T` and M6's requirement contracts rest on it. Planned at its own planning.

**Before M5: typed locals in the mutation classifier** (owner, 2026-10-27, §8 question 11: "Not now, but annotate that
this needs to be addressed before M5"). `mutate.py`'s classifier does not read local declarations, so about 20 listed
equivalents (e.g. `assert_holds.c`) rest on a reviewer's reading; teach it to read them, with its own audit, before M5a
(in M5.0 or a session of its own).

**From P38 (M4.4a, record 0022 item 3):** a non-type template argument keeps no `expr` in this configuration
(`BACKING_EXPR_FOR_NONTYPE_TEMPL_ARG` is false), so `t<0u - 1u>()` reaches an instance as the plain constant
`4294967295U`, which cannot be told from a literal. Under 0022 (no wrapping) M5 must not trust such a constant: check a
template argument's conversion at the place where it is written (the template-id in the caller), or reject arguments
that are not literals, decided in M5a's record.

The M3 handoff §6 still holds: VIR's `IntType` needs a type form for `T`; templates in verified files are rejected
today (in `encode.cpp`: declarations in `Encoder::declaration_level_checks`, routines in `Encoder::run` through
`template_declared_here`, calls in `callee_for_call`; S7 replaced the line numbers, record 0051 item 8); generic proofs read contracts
from the root template; contracts can use lambdas naming `T`. Latent hazard: a template instance whose body is in a
verified file takes `callee_for_call`'s has-body path (`encode.cpp`) and would become a bodyless VIR
function with no `trusted_reason`; only the declaration-level rejection keeps it unreachable today — M5e must handle
instances before that rejection is lifted.

**M5a Eligibility** (cerastes-only; verification results unchanged).
- `src/backend/generic_eligibility.{h,cpp}`: `check_generic_eligibility(template, prototype)` → verdict (eligible;
  per type parameter opaque or integral; for ineligible ones a tag, a text and the first offending position). A
  pure function: no diagnostics, no exit status can change.
- Integral marks: only `eok_land` conjuncts of the four constraint places (il-inventory A2–A8); `std::integral`
  identified by entity (concept template `integral` in namespace `std`, through inline namespaces), argument the
  implicit one or one `tak_type` `tptk_param` at the template's depth, typerefs skipped. Other concepts,
  disjunctions, `!`, requires-expressions are ignored (they only narrow the instances; the parameter stays opaque).
- Value classes for dependent nodes (non-dependent subtrees are left to the encoder's own allow-list): Lit (`int`
  literal 0..32767), Val(p), Prom(p) (`+ - * / %` of one parameter, at most one literal), Bool (comparisons of one
  parameter; `&& || !`; `==`/`!=` on bools), Opaque(p) (`==`/`!=` of one opaque parameter in annotations only).
  `ck_template_param`/`tpck_expression` constants are looked inside (gotcha 6: `(T)100`); other tpck kinds fail.
  Conversions to `T` must be explicit casts of Val/Prom/NonDep builtin integers; an implicit promoted → `T`
  conversion (`return v + 1;`, no conversion node in the IL) is `conversion`.
- Tags: `member`, `nontype_parameter`, `template_template_parameter`, `parameter_pack`, `unnamed_parameter`,
  `spec_function`, `constexpr`, `signature_type` (`T*`, `T&`, `T&&`, `auto`, `Box<T>` — revisit `T*` with an opaque
  pointee now that M4.5 brings pointers), `default_argument`, `dependent_call` (incl. `old`/`forall`/`owns` over
  `T`), `member_access`, `pointer_operation`, `sizeof`, `cast`, `bitwise_or_shift`, `opaque_operation`, `operands`,
  `unary_arithmetic`, `increment_or_compound_assignment`, `conversion`, `not_bool`, `local_initializer`,
  `unsupported_statement`, `measure`, `unsupported_operation`, `internal`.
- Completeness backstop: a second pass with EDG's `traverse_statement`/`traverse_expr` (template-parameter
  constants included) collects every dependent node; one the classifier did not visit makes the template `internal`;
  a hook `--cerastes_generic_selftest` proves it fires.
- Observation: `--cerastes_generic` (cerastes-fe) adds to each function-template prototype in the walker listing
  `generic eligible T=integral U=opaque` or `generic ineligible <tag> @ L<n>:<c>: <text>`; harness header
  `// golden-options: --cerastes_generic` (only with `expect: golden`); the walker oracle counts the lines as a
  derived category (not IL facts). The 49 existing prototype goldens do not change.
- Tests: `tests/templates/eligibility/` (each ineligible tag next to its eligible minimal pair; verdicts
  pre-registered in `// verdict:` comments before goldens exist) and the six ports' verdicts
  (`tests/templates/verifast/`).
- Timeline: il-analyst probes P1–P8 (35 min box: `T i = 0` vs `(T)0`, contract param refs and opaque `r == x`,
  non-dependent calls in a prototype and `old(v)`, `t.m`/`-v`/`v++`/`v += 1`/`(int)v`/`sizeof(T)`/lambdas, parameter
  kinds, loops with attributes and `return v + 1`, `r == (0 <= v && v < 10)`, `a_constant.expr` vs `variant.expr`);
  test-mutator harness header + oracle category; orchestrator the record; edg-backend the checker; goldens checked
  by il-analyst; one audit. Stop rules: cut the oracle's structural checks, then tag coverage automation, then
  `main` in the ports; any rule family not done by 2:10 returns ineligible "not checked" (fail closed).

**M5b EDG (box).** Best just before M5g. Fork commit Q: a registration flag
refusing an accumulating attribute that first appears on a later declaration (check site
`attach_decl_attributes_to_entity`, `decls.c:806-812`, next to `reconcile_must_match_attributes`,
`attribute.c:4131-4230`; next free flag bit `0x8`, `attribute.h:401-437`; precedent
`ec_comparison_defaulted_in_class_must_be_first_decl`, `decls.c:10631`; `first_decl` is set on namespace-scope
paths — check member and template paths; GH tests in `tests/tests/changes/GH-*.sft.cpp` with an `-ok` companion,
`src/Changes`, `doc/source/ext_intf.rst`); cerastes registers it for `predicate`/`pure`
(the `predicate` and `pure` rows of `register_attributes.cpp`'s table). Fork commit R: EDG diagnoses series L's silent error node for a `decltype(p)`
lambda parameter (§3, "M5.0 and M5"); the `decltype` tests move from `cerastes-annotation_substitution_error` to EDG's diagnostic
at the same line (owner's rule). Plus the close-out audit B's missing tests (§3, "M5.0 and M5"). Fail-before/pass-after,
the audit, the full box suites (baseline mismatches `cwg1835`, `cwg2881`), pin move, 0006/0007 and the upstream
draft amended. Stop rules: box unavailable → topic branch, pin moved in a short follow-up; new box mismatch → no pin
move.

**M5c Generic infrastructure and opaque `T`.** A generic Viper method per eligible template, verified even when
nothing instantiates it; calls of instances and ineligible templates stay rejected. Opaque `T`: one empty Viper
domain per type parameter, admitted by `lint_viper.py` only after `// cerastes:opaque-type <template> <param>
<reason>`, with an empty body and a `c_T_` name; `==`/`!=` between values of one opaque parameter. Soundness
(parametricity): no functions, axioms or quantifiers over the sort, so validity over every non-empty interpretation
covers each instance; instances restricted to M3's scalar types (integers and `bool`; floating point excluded, NaN).
VeriFast in Docker (`--platform linux/amd64`, image digest pinned in 0001, `~/Documents/verifast/bin` mounted
read-only, both provers as `verifast_both`), recorded outcomes of the six originals in
`tests/differential/verifast/recorded/` so `check.sh` never needs Docker. Stop rules: F11 (non-dependent calls in a
prototype) not resolving → reject those calls and record; Docker not working in 30 min → run it on the box in M5b.

**M5d Integral `T`.** Four ghost formals per integral parameter (`T_MIN`, `T_MAX`, `PT_MIN`, `PT_MAX`) with
VeriFast's linear constraints as method `requires` (`127 <= T_MAX <= 2^128-1`, `-T_MAX-1 <= T_MIN <= 0`,
`T_MAX <= PT_MAX`, `INT_MAX <= PT_MAX <= 2^128-1`, `-PT_MAX-1 <= PT_MIN <= T_MIN`; INT_MAX from EDG's target): no
domain, no axiom, no assume. Signedness unknown: every symbolic operation is checked as signed against symbolic
bounds (sound for unsigned instances: a result in range means the wrap is the identity); M3's shortcuts that assume
symmetric ranges (in `lower.cpp`, `unary`'s `Neg` obligation `a != lo` and `binary`'s division
`!(a == lo && b == -1)`) are not reused —
the general range check on the result instead. `promoted(T) = PT`, `usual_arithmetic(PT, int) = PT` computed by
cerastes (the IL types dependent operations `tptk_unknown`). `cerastes --selftest` checks every target integer type
except `bool` satisfies the constraints; the `consistent` must-fail test (`check(false)`) shows they are not
vacuous. Port `integral_wrong_spec` here (no `main`, no instances), its expectations written from the record before
the first run. Risk: `v * v` against symbolic bounds slow in Z3. Stop rule: loops in generic bodies move to M5f.

**M5e Instances, call sites, fallback, reporting.** Callers call each instance's own method (the M3 encoder on the
instance IL, the contract from the root template, 0006). One Silicon run holds every generic method and every
instance method; the position map gains a `#method` table (first/last line, role, template, display name). Per
template: generic verified → covered (a covered instance that fails is exit 3, "discrepancy" — owner question);
generic failed and instances exist → the generic's errors hidden, the instances' results count (notes
`in the instantiation f<long>`); generic failed and no instance → the generic's errors reported. Coverage: integral
arguments builtin integers other than `bool`; opaque arguments M3 scalar types; not an explicit specialization; not
in a recursion cycle. Notes on stdout after the verdict: `<file>:<line>: note: per-instantiation|not-generic|
not-verified: …`, pinned by `// expect: note <kind> @ L<n>`; 0011 items 9–10, `tests/README.md` and
`parse_verify_output` amended. The count `n`: plain bodies + one per template verified once + one per instance
verified separately. Port `integral_fallback`.

**M5f Specializations, recursion, headers, correspondence.** Explicit specializations verified as plain functions
with the primary's contract (EDG enforces must-match), never covered; specializations of system templates stay
rejected; explicit instantiations are ordinary instances (differs from VeriFast). Call graph keyed by instance
routine; a template in a cycle is not covered (Viper checks a measure only within an SCC of the emitted graph).
Templates in user headers verified per including unit; system templates only through contracts.
`internal/soundness/prototype-correspondence.md` finished (each session adds the constructs it accepts) with an
il-analyst oracle comparing prototype and instance listings for every builtin integer type. Mutation run on
`tests/templates`.

**M5g Gate G2.** Ports in `tests/templates/verifast/` with adaptation headers and line maps to the originals;
`scripts/vf_mutants.py` applies each `mutate.py` edit to the original through the map; VeriFast on originals and
mutants; `internal/differential.md`. Agreement: the same verdict and, when both fail, the same failing lines (and
the same path, generic or per instance). Explained, non-blocking classes: the C meaning of contract arithmetic (0010
item 11), unsigned wrapping, termination (0013), the eligibility path when the verdict agrees, limits from the
target. Anything else stops the session and blocks M6. G2 scope: `integral` (with `pick(1, p)`, pointers from
M4.5), `integral_fallback`, `integral_per_instantiation` (with `low_bit`, bitwise from M4.4),
`integral_wrong_spec`, and `generic_body`'s `copy_through_locals` (adapted: `T z = y;`), `second`,
`declared_first`; **deferred to M7** (owner): `generic_body`'s `assign`/`same_ref` and
`function_template_general_contract`.

**Questions to settle before M5c** (ask then): a failing covered instance → exit 3 (recommended) or ignored as in
VeriFast; notes on stdout with `expect: note` lines; the agreement definition and its explained classes.

## 5. Known gaps carried

- Termination: a recursion cycle through another unit (0013 item 5) — the contract manifest, M6 (M7 if it does not fit).
- The `predicate`/`pure` marker on the first declaration — M5b (an EDG registration feature).
- Still rejected for `forall` in templates: a lambda depending on `T` only through `decltype` of a function parameter
  (above), function parameter packs (`attr_function_parameter_pack`), `sizeof...` of a template pack, a lambda that
  names the template it is in (`h` undefined). EDG bug 0021 does not arise: cerastes reads C++ in Clang emulation.
- Closed: the five compile-time uses of `constexpr` spec functions that left no trace (P, registered).
- Attributes in positions where EDG records nothing (0011 item 7); M3's rejected constructs (0012 item 12) for M4 and M8.
- From M4.2a (0015): a `goto` that enters a block, an `if` branch or a switch body (C allows it; Silicon's handling
  of a jump into an `if` branch is unproven, S9d); a label that is the whole branch of an `if` without braces; GNU
  computed `goto`; `quick_exit`, `__builtin_trap`, `__builtin_unreachable`/`unreachable()`, `std::terminate`; an
  `assert` in a `for` increment. Each is rejected with a diagnostic and an M8 entry (glibc's `assert` expansion is
  recognised since S5, record 0031 item 5).
  A `goto` into a block or an `if` branch is lifted only when a ported example needs it, after a Silicon spike with
  must-fail twins (owner, 2026-10-27, §8 question 5).

## 6. Process notes

- **The box from M4.5e1d on** (owner, 2026-11-24/25: all testing there, several agents at once, fewer intermediate
  checks). Lanes: `docker commit cerastes-s8-ubuntu-26.04 cerastes-e1d:26.04` (the toolchain `ci-linux.sh` installed),
  `cp -a ~/cerastes-s8/p-ubuntu-26.04 ~/cerastes-e1d/<lane>`, then `docker run -d --init --name cerastes-e1d-<lane> -v
  ~/cerastes-e1d/<lane>:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=32 cerastes-e1d:26.04 sleep
  infinity` (`--init` reaps Silicon's zombie Z3s; without it hundreds pile up). Ship work as a commit object (a
  temporary index: `GIT_INDEX_FILE=… git read-tree HEAD; git add -A; git write-tree; git commit-tree`, a ref under
  `refs/tmp/`) in a bundle, fetch it in the lane, check it out detached, `scripts/bootstrap.sh --build-only`. One lane
  per agent that builds; a neutrality baseline and its comparison on the same host (the Mac and the box differ by
  glibc parameter names and absolute paths). `tail` there is uutils (`tail -n 3`, not `tail -3`). The box's Z3 is
  3–6.5 times slower than the Mac's per query on a hard refutation, while its 172 threads win on suites.
- **Where M4.5e1d's 11.5 hours went** (its orchestrator's log; M4.5e1e1's plan, section 3, has the times): 4 h 25
  came after the last part was built and proved. A full `run_tests.py` on the Mac (15,982 runs, 1 h 50) that the
  box check then repeated; each part's run repeating the earlier parts' tests (333, 436, 483 runs) although
  `vprdiff` had shown their Viper byte-identical; two tests found slow on the box only at hour 9, because the
  Mac's Z3 is 3–6.5 times faster per hard query; a third validation round after the last audit. **From M4.5e1e1 a
  plan carries a test budget** (§4): the box's lanes from Step 0, a new test timed there at its first run, one
  preflight built from `check.sh`'s own steps, then the box check.
- **M4.5e1e1 under the test budget** (its status entry): Commit 1 one hour in, Commit 2 at 5 h, Commit 3 at 6 h 10,
  Commit 4 at 7 h 35, the close minutes later, without the box check or `mutate.py --validate` (the owner ended the
  session and ran the full check afterwards: green). All nine questions went to the advisor and none waited on the
  owner. Commits 2 and 3 were composed from proved snapshots (`refs/tmp/e1e1-*`) while the next part was built in the
  same worktree; M4.5e1e2's plan makes that its method (a commit's tree is the tree its joined proof passed on).
- **M4.5e1e2's first session under the budget** (its status entry): Commit 1 at 1 h 16; Part A proved at 0 h 46
  (built during Step 1); audit round 1 back at 2 h 31 (74 minutes); Part B's halves proved at 4 h 35, joined at 5 h
  03; audit round 2 back at 6 h 08 (60 minutes). Where the time went beyond the plan: a base unsoundness in
  `restrict` that round 1 found and that took a record item, two probe rounds, a predicate, and a second fix cycle
  after round 2 found more; question 304's rule, which had to be measured three times as each measurement showed
  a wider set (the matrix, the nested forms, the designators); and a box loaded by other users (load 20–140), which
  roughly doubled every Silicon time. The session closed at split point 1. Every role needed three or four
  instances; the il-analyst's Part B lowering needed two (`lower.cpp` fills a context in about 3,000 changed
  lines). An auditor's probes live outside the tree (its instructions forbid writing there): copy them into
  `build/<session>/audit<n>/` the moment its report arrives. **The full check's first run was red on a new VIR
  self-test case** that reported two errors at one line: the il-analysts had proved their cases with sweeps of
  their own (Silicon by hand, comparing sets of error lines), and the harness counts errors. **From now on a
  part's new VIR cases go through `scripts/run_tests.py --expect-passed <n>` over a directory holding them, as
  `check.sh` does, in the half's own proof and again in the preflight**; and the preflight also runs the steps of
  `check.sh` that follow the self-test (the walker oracle, the tree checks), so that the one check cannot stop
  before them.
- **The planning of the continuation** (one session that only planned, 2026-11-26 01:31 to about 02:25 UTC):
  the handoff, the first plan, record 0064 and the three audit reports read in full by the planner; four read-only
  surveys in parallel (the encoder's gates, the lowering's sites and guards, tests with lint and docs, every use of
  `restrict`), each asked for file-and-line tables with "not found" in place of a guess, each spot-checked against
  the tree; then the owner's dialog, which needed the `restrict` survey's exact file list (invariant 1: the owner
  approves the files whose outcome a decision changes, so the list goes into the question). **A plan cites the
  record's items and carries only the amendments; it does not restate the record** (the first plan's section 7
  was out of date within hours of its session's start).
- **What keeps a session short:** fixed scope with stop rules; the owner's decisions and pre-approved expectation
  changes asked up front, each with a concrete default; the record written while the probes' results come in, audited in
  the background; three agents with disjoint files; single-file runs during the work; questions to the advisor
  first, the asking agent going on with what the question does not block (M4.5e1d waited on the owner fourteen
  times, questions 273–286).
- **Worktree.** Each session creates its own worktree, `.claude/worktrees/<session>` on its branch from `origin/main`
  (`git worktree add .claude/worktrees/m4.5b2b -b <branch> origin/main`; the old `.claude/worktrees/m4.2b1` is gone since
  M4.5b2b), with its submodules cloned with `--reference` to the main checkout's module stores (`third_party/edg`,
  `third_party/silicon`, then `silver` inside it), then `scripts/bootstrap.sh`. A shell `cd` elsewhere may leave the
  worktree: name it in every command.
- **Builds and baselines.** Build in the session worktree, never in the main checkout (its `build/` is whatever was
  last built there: on 2026-11-10 it predated d2b2b's last source change). Take the baseline before any change to
  `src/`: `scripts/regen_vpr.py` (every kept `.vpr` and `.map` without Silicon, about a minute) and the VIR self-test
  into `build/<session>/baseline/`, with a frozen copy of the build for probes. `scripts/vprdiff.py` against it after
  each part answers "did any existing program's Viper change" long before `check.sh`; give each concurrent
  regeneration its own output directory (two runs sharing one raced and printed false `MISSING` lines). Agents build
  with `lockf build/<session>/build.lock cmake --build build/cmake`, and nothing builds while `check.sh` runs. Run
  `scripts/bootstrap.sh` in a worktree that was last built for another branch (a stale EDG stamp stops
  `run_tests.py`). A session that moves the pin runs `check.sh` once early.
- **Dependabot and the CI guard** (M4.5b1c1): `scripts/test_run_tests.py`'s `CiGuardTests` holds a model of
  `.github/workflows/ci.yml` with every action's SHA, and record 0001 lists them; a Dependabot bump changes only
  `ci.yml`, so `main` failed the harness self-test from PR #16's merge (`fca0cbc`, `actions/setup-python` v7.1.0) until
  this branch updated both. Each later bump needs the same two edits (or a change to the guard).
- **Parallel Silicon runs saturate the Mac** (M4.5b1b: load averages up to 215 while an agent ran a test directory and
  another timed programs): time single programs only on a quiet machine, and say so with each timing.
- **Twins and Silicon's continuation:** after a failed check Silicon goes on with the failing value unconstrained, so a
  twin whose failed read flows into an `ensures` fails twice; give such twins an `ensures` that holds for any value.
- **Compiler matrices** (P41, P48, P50): clang and GCC, both modes, three tiers (no flag, `-Wall`, `-Wall -Wextra`); the
  union rule of 0020 item 5 rejects what warns at the first two tiers. Measure the near misses too, natively: a positive
  that holds them must compile with `-Wall -Wextra -Werror`.
- **Mutation** runs once, after the last rebuild, alone on a quiet machine, with no external cap below the driver's
  `--timeout` (M4.4b1: a SIGKILLed driver orphans Silicon). `mutate.py` reports progress on stderr; check `date` against
  the budget before starting.
- **Commits.** `git add <paths> && git commit` commits everything staged, including an earlier `git rm`: delete a retired
  test in the working tree, and stage the deletion only in the commit that lands its feature. No Claude trailer; never
  push.
- **Doc pitfalls.** `[[cerastes::owning]]` in prose becomes an anchor (with `::`, even `+…+` and `{empty}` leave one, and
  `check_doc_examples`' source lint refuses `++…++`): name the attribute (`cerastes::owning`) and let the example show
  the brackets; a code span holding `**` needs `+…+`, or `pass:[…]` when it also holds ` + `; a backtick next to a double quote
  (`` `*q`" ``) is a curved quote and breaks the span (M4.5b1c3). `[[noreturn]]` in text becomes an anchor even inside `+…+`; `__name` in backticks needs `+…+`; a
  possessive after a code span breaks the next span; `pass:[…]` holding `<` or `>` is refused by
  `check_doc_examples.py` (write `+…+`). `build_docs.sh` and `check_doc_examples.py --html build/doc` catch them.
- **Test generators** (M4.5c1, M4.5c2a, M4.5d2b2a): a script that writes many tests lives in `build/<session>/`, not
  `/tmp`, and is never re-run once any test it wrote is in the tree: a re-run silently restored an owner-approved
  `expect:` change in M4.5c1 and wiped three hand-added expect lines in M4.5d2b2a (the audit caught it). After the
  first full run the files in the tree are the source of truth; fix comments by hand.
- **A test that loses an `expect:` line** (pre-approved) keeps its line numbers with a comment in its place
  (M4.4c, the four `reject_assert_shape_*.c`).
- **Builds during a suite run** (M4.5c2a): `lockf` serializes builds, not a build against a running `run_tests.py`; an
  agent's rebuild replaced `build/cerastes` as the first suite run started. Tell every agent to hold builds before a
  directory-wide run, and treat a run that overlapped a build as provisional.
- **Snapshot worktrees for the audits and a second line of work** (M4.5d2b2a, M4.5d2b2b): each audit runs on a
  snapshot commit in a second worktree (`.claude/worktrees/<session>-audit`) with its own build, so a part is audited
  while the next is built, with no mixed working tree; d2b2b also built its lowering in `<session>-aux` (detached,
  committed there). Snapshots are made with a temporary index (`GIT_INDEX_FILE=… git add -A; git write-tree;
  git commit-tree`), and the branch's commits from the snapshots' trees (`git read-tree`, `git ls-tree -r <snap> --
  src/ | git update-index --index-info`, `git commit-tree`, `git update-ref`, then `git reset -q`). A shell `rm`
  inside `bash -c` is refused by the safety check: `git read-tree` replaces a temporary index anyway. The harness
  refuses a subagent's second hand-back, which silently drops the report: have agents write each report to
  `build/<session>/…-report-<n>.md` as well.
- **Before the one box `check.sh`:** run `scripts/regen_vpr.py` over the final build and `scripts/lint_viper.py` over
  its output and a fresh VIR self-test directory, and run the session's VIR cases through Silicon. M4.5d2b2b's first
  box run had to be stopped: the last fixes had changed Viper shapes the lint pins, and the lint step comes late in
  `check.sh`. [d2b2b]
- **Every session that changes CI:** a new toolchain is one `[[profile]]` in `scripts/ci_toolchains.toml` at `dispatch`,
  promoted to `nightly` after a green full check; the developer guide's "Adding a toolchain" has the fields. The guard
  pins every assertion line of `ci.sh`/`ci-linux.sh` literally (messages included) and `ci.yml` as a pattern tree, so a
  changed assertion or step is a self-test change too; the two references are pinned in `CI_REFERENCE_PROFILES`. [S8]
- **Linux rehearsals on the box:** `~/cerastes-s8/run.sh setup|update|check <profile>` (a fresh copy of `base`, a
  container per profile from a clean `ubuntu` image without compilers, `ci-linux.sh <profile>` then `check.sh`). Ship
  commits as a git bundle (`git bundle create … <branch>`, then `run.sh update`). Never pipe a macOS `tar` into the
  trees (it adds AppleDouble `._*` files, and `scripts/._*.sh` breaks `check.sh`'s lint), and never clean them with
  `find -name "._*"`: EDG's test tree has directories named `._…`. [S8]
- **Before an owner question about a lowering change** (M4.5d2b2d): run the end-to-end vprdiff against the session's
  baseline and put every changed VIR self-test case through Silicon first; questions 219, 220 and 223 each needed a
  correction because one of the two was skipped. [d2b2d]
- **Tool pitfalls** (M4.5d2b2d): `patch -p1` leaves a `.orig` beside the patched file in `src/` (it reached an audit
  snapshot once); `cerastes-vir-selftest --help` takes `--help` as its output directory and writes it; the box's
  `ubuntu` containers have no `bc` (time with `date +%s%N` and shell arithmetic); a `pkill -f <word>` inside
  `docker exec bash -c "…<word>…"` kills its own shell, and `docker restart <container>` is the clean way to stop
  everything in a session's container. [d2b2d]
- **Lessons of M4.5e1a:** (a) an allow-list computed by `grep` before a build must use the emitted spelling (the token
  is the field `.tok`, so a search for `tok(` predicted 849 of 1,080 files): after the build, classify every changed
  line by exact inverse rules (each line rewritten back must equal its baseline line), never by deleting conjuncts and
  comparing. (b) The audit worktree needs no bootstrap: a source-only `git worktree add --detach` of the snapshot plus
  a copy of the session's `build/cerastes`, `cerastes-fe` and `cerastes-vir-selftest` built from exactly that source
  (and a copy of `fe-base.sh` pointing at them). (c) C++ positions an attributed statement at its first attribute (C at
  the keyword): a new row reported "at the loop" uses `Stmt::keyword_loc`. (d) Proofs made while another agent builds
  are provisional: the commit's validation runs once, on one build, with every build held. (e) A twin that runs a loop
  further than its positive needs an `ensures` that holds at the wider exit state, or it fails twice. [e1a]
- **Every session:** new tool code in the style (`CLAUDE.md`'s conventions, the developer guide's "Code style");
  `scripts/format.sh` before committing; brace initialization, `U` and one declarator per declaration are review rules.
  A new `.cpp` under `src/` changes `object_identity.py`'s TU-count constants (`EXPECTED_TU_ENTRIES` 30,
  `EXPECTED_TU_FILES` 29): update them in the same commit, or the tool refuses. [S7]
- **Refactors:** `python3 scripts/object_identity.py --before <base>` (and `--tokens none|braces`, `--formatted-by`)
  proves a behaviour-neutral change long before `check.sh`; it compiles only the running platform's code, so a refactor
  of platform code also runs it on the x86-64 box. [S7]
- **Dependabot's npm bumps:** after one, check that `doc/package-lock.json` has one hoisted `@antora/logger` (`npm ls
  @antora/logger`); nested copies silently stop `build_docs.sh` from failing on warnings (`DocBuildWarningsTests`
  catches it). [S7, `9cff0ad`] PR #35 (Antora 3.2.3, 2026-11-23) did it again and left `main` red until `fabcd25`
  (`npm dedupe`, then `npm ci`, `scripts/build_docs.sh` and `test_run_tests.py DocBuildWarningsTests`).
- **Not done by S7** (questions 150, 151, answered 2026-11-05 with the recommendations): about 2,500 lines of `src/`
  over 120 columns (almost all whole-line comments and long string literals) are re-wrapped as they are touched; the
  132 `{ // comment` brace lines stay until touched, and **no new or touched line puts a comment on a line with a
  brace** (`{ // …`, `} // …`; owner: "in the future I don't want comments on the same lines as braces"; `CLAUDE.md`,
  the developer guide's "Code style"). A `for`-init with two declarators (`encode.cpp`, the line-scanning loop) is the
  declarator rule's one exception. [S7]
- **Tutorial upkeep** (0049 item 4): the arrays chapter is written (M4.5e1c, with quantifiers); M4.5e1d extends it
  with the exact sum and M4.5e2 with pointer arithmetic (and the in-place loop of cut 1: its plan's section 15), M4.5f2 owes predicates and a linked list, M4.6 strings, M4.7 function pointers, M5 generic templates, M6
  requirement contracts, M7 references and classes. Every session that changes a message, a category or an accepted
  construct a chapter shows updates its prose and `console` blocks: the blocks are copied from a run in
  `doc/modules/ROOT/examples/tutorial/` (`../../../../../build/cerastes verify <file>`), and only review checks them. A
  check that reruns each shown command and compares the output is possible later work (0049, Consequences). [S6]

## 7. Acceptance

Each session's acceptance commands are in its plan (`.claude/plans/`); the results of finished sessions are in
`internal/status.md` (the latest entry) and the commits its history names.

## 8. Questions for the owner

**The live list is the LAST subsection of this section.** An answer is written inline under its question, as
before. Answered questions are recorded in the decision records, the session plans (`.claude/plans/`), `plan.md`
and `internal/status.md`; **the wording of every question as asked and as answered is in earlier versions of this
file:** `git show 2430529:internal/handoff.md` §8 digests questions 65–187, `git show 262edb3:internal/handoff.md`
has 188–193, `git show f57ee43:internal/handoff.md` §8 has 194–223 with the owner's words (224 and 225 only as
asked: their answers are below), `git show bdf3581:internal/handoff.md` §8 has 238–246 as asked, with the owner's
inline answers to 238–242, and `git show 9ab9a1e:internal/handoff.md` §8 has 247–263 as asked. For 224–289, the
questions as asked, and the digests that stood here, are in `git show 68384d1:internal/handoff.md` §8. Questions
264 to 443 as asked and answered are `git show 9b785a0a:internal/handoff.md` §8 (the file before the
consolidation of 2026-12-02), where 264 to 309 stand as digests: 290 to 309 as asked, with the owner's words and
the advisor's rulings, are `git show 45d26bc:internal/handoff.md` §8. Records 0055–0058 hold what each of 194–223
decided.

**Standing answers that later sessions act on:**
- **69:** the upstream EDG merge and the pin move wait for the box session (§4.1).
- **77:** sessions are sized to one context, under about 12 h unless a reason is given.
- **160:** a new test's expect line may be corrected after its first run when it fails for its designed reason at
  another line or a neighbouring category; each correction is listed in the status entry.
- **172:** after the owner's `profiles=all` dispatch, the next session promotes `macos-26` to `nightly` if its job is
  green, or records what differs.
- **176:** the owner handles CI (the nightly timeout, the `profiles=all` dispatch).
- **No test runs while a fix is queued** (owner, 2026-11-10, M4.5d2b2c): "For all of these fix now items you should
  discontinue the testing runs since we know that things are going to change." Stop any suite or timing run on a build
  a queued fix will replace; the implementer's own proof of its fix still runs; one test run after the last fix.
- **Questions go to the Fable advisor first** (owner, 2026-11-25, M4.5e1e's planning: "If you or the subagents
  have questions first consult the Fable advisor, and then if you still need an answer or guidance you may stop
  and ask me"). It replaces 2026-11-24's "stop and ask me" for every question. An agent's question goes to the
  orchestrator, who takes it to the advisor with the facts and a recommended answer; the agent goes on with what
  the question does not block. **The advisor settles** a choice inside the record's stated rules, a choice
  between fail-closed alternatives, test mechanics, message wording and a question-160 correction, a cut on the
  plan's list and a split point under the plan's rules. **Still the owner's, and the work it blocks waits:** an
  `expect:` change outside the plan's Flips and question 160 (invariant 1), any existing program's Viper, map or
  golden changing, a cut the plan protects or does not list, a soundness finding with no fail-closed fix, the
  twelve-hour cap, and what the advisor says is the owner's. (The list of what the advisor settles is the
  planner's reading of the owner's sentence, for review.) **Each answer the advisor settles is logged here**,
  numbered on, the soundness statement first, with the alternative. M4.5e1c's overnight rule (build the
  recommended, fail-closed answer and log it here) applies only when the owner gives it for that session.
- **285, as the standing rule** (question 299): a test that is slow on the box because of what it must refute
  goes to `tests/long/` with a short default-tier twin.

Other answers that steer a later session are in that session's notes (§3, §4) or its plan: 66, 79, 189, 194, 196,
212, 215, 216, 222, 225, 246, 249, 262 and 267 (M4.8), 78 (M4.6), 120, 229, 236, 237, 253, 255, 259, 260, 261,
265, 266 and 287 (M4.5e2, and M4.5f1 and M4.5f2 for 266), 290–309 (M4.5e1e1's plan and record 0063), 304 and 310–337 (M4.5e1e2's two plans and record 0064), 326 and 332 (M8 and M4.6), 226–228 and 233 (M4.5e1's plan), 232, 239, 247–252, 254,
256–258 and 263 (M4.5e1c's plan and record 0061), 238 and 242 (M4.5e1f), 252 and 264–272 (M4.5e1d's plan), 269
(M6), 230, 234 and 241 (M8). (This paragraph is as it stood: the homes it gives for 253, 255, 259, 261, 265, 266 and
287 predate the re-plan of 2026-12-01; the digest below and `plan.md`'s table have the current ones, and 229, 236,
237 and 260 are in M4.5e2's plan.)

### Digest of questions 224 to 443

One row per block of the file before this consolidation. The last column names only answers that a session still to
come acts on, with that session; a home named before the re-plan of 2026-12-01 is given as `plan.md`'s table "Where
each form deferred to M4.5e2 lives now" has it, which is the authority (question 423).

| Questions | Session | Recorded in | What still steers a later session |
|---|---|---|---|
| 224–286 | M4.5e1's planning and sessions e1a to e1d (2026-11-11 to 11-25) | the header of record 0059 (224–235), 0060 (236–246), 0061 (247–263) and 0062 (264–286), with the owner's words; section 1 of each session's plan (`m4-5e1-arrays.md`, `m4-5e1b-ranges-in-contracts.md`, `m4-5e1c-quantifiers.md`, `m4-5e1d-pure-functions.md`); M4.5e1a's to M4.5e1d's listed deviations (their status entries) stand | **238 and 242** (`reads_range`'s amount from the range's first slot, a false alarm and not unsoundness; row order D): both are built in M4.5e1f, from e1c's spike S45 (r) (§3, "M4.5e1f"). **249, 255 and 262** (nested `forall`, `!forall`, `exists`; a `forall` on the left of `\|\|`; a `forall` only as a top-level conjunct in a loop invariant or a `check`): M4.8. **253, 255, 259, 260, 261, 265 and 266** (the multi-class one-term false alarm; a multi-class guard that reads memory; the narrowings in loops and checks; `cerastes_old` in loop invariants; arithmetic over a non-first class's read; a `forall` naming a function with a contract; calls under a binder): 260 is M4.5e2's; the others are M8 unless needed since the re-plan (theme (d)); 266 also sends a `forall` inside a called `pure` body and calls in measures to M4.5f1, and mutual recursion to M4.5f2. **267 and 279** (a caller learns an application's range only from the function's `ensures`; two facts left out of `f__wf`): M4.8. **269** (a `pure` function with no body in the unit): M6. **285 and 286** (two tests over 120 s on the box moved to `tests/long/`; Silicon capped at 16 provers, record 0011 item 11): 285 is the standing rule above. By the paragraph above also: **225** (the lint reads a mode comment beside each block site) and **246** (a marked write row for a write beside an overlapping read range): M4.8; **229** (the bounds row of `*p`), **236** (`owns(p[i])`) and **237** (a range atom written in a loop invariant): M4.5e2; **230** (`int a[static N]`), **234** (array designators) and **241** (VLA parameters): M8 |
| 287–289 | after M4.5e1d (2026-11-25): the owner, inline, each "Follow recommendation" | 287 in `plan.md`'s M4.8 row and table (theme (d)) and §3's M4.8 notes; 288 and 289 in the tests they name | **287** (a `must_init` filler whose invariant applies a function over the part not yet filled: exit 3, fail closed): M4.8 since the re-plan (its entry here said M4.5e2) |
| 290–309 | M4.5e1e's planning (290, 291 and 300 in the question dialog; 292–299 the defaults M4.5e1e1's plan built on) and M4.5e1e1 (301–309, settled with the advisor under the owner's overnight instruction; the owner let them stand on 2026-11-26); 304 the owner's: "Follow the rejection like the compiler warning." | record 0063's header; `.claude/plans/m4-5e1e1-arrays-of-scalars.md` | **295 and 309** (a structure value of more than 7 array elements is not passed or returned by value; `vir::kMaxByValueArrayElements`): M4.5f3. **302** (an unused block-scope array typedef stays rejected) and **308** (a write inside a compound literal used as an object, rejected by position; over-strict): M8. **299**: the standing rule above |
| 310–312 | M4.5e1e2's planning (2026-11-25), the question dialog | `.claude/plans/m4-5e1e2-arrays-of-structures.md`; record 0064 item 16 (312, with 304) | nothing |
| 313–319 | M4.5e1e2's planning: the plan's defaults; the owner let them stand on 2026-11-26 ("Follow recommendation") | `.claude/plans/m4-5e1e2-arrays-of-structures.md`; record 0064 | **313** (an array or range whose element structure has an `owning` or marked member is rejected): M4.8, with arrays of owning pointers. **315** (a pointer to an array as a local, a member, a result or under `&`): M8. **317** (a whole-structure copy whose member is an array of structures, leaf by leaf under the by-value limit of 7): M4.5f3. **318** (a store to `v[i].x` in a loop loses the kept values of `v[k].y`: a listed false alarm): M4.8 |
| 320–330 | M4.5e1e2's first session (2026-11-25): 320, 322's second half, 325 and 326 the owner's at the continuation's planning (question dialog); 321–324 and 327–330 settled with the advisor, the owner let them stand on 2026-11-26 | record 0064 items 5, 6, 16 and 19; `.claude/plans/m4-5e1e2b-arrays-of-structures.md` | **326** (every `restrict` parameter rejected): a model of `restrict` is M8's. **320** (a pointer to an array as a local stays rejected): M8. **328** (several local arrays of structures in one function are slow): M4.8's cost items, with 66 and 189 |
| 331–337 | the continuation's planning (2026-11-25): the planner's defaults; the owner let them stand on 2026-11-26 | `.claude/plans/m4-5e1e2b-arrays-of-structures.md`; record 0064 items 5 and 19 | **332** (`restrict` rejected on a declaration without a body too): M4.6 decides what `memcpy`'s declaration needs. **333** (a structure value stored into an element, `v[i] = f();`, stays rejected): M4.8 |
| 338–347 | the continuation's first session (2026-11-26): the advisor; the owner let 338–342 and 344–347 stand ("Follow recommendation") and answered 343: "Follow alternative plan since it sounds like the correct fix." | record 0064 items 5, 7, 12, 16 and 19 | **343** (the explicit `permission` row for a structure pointer formed by indexing outside what the function's atoms cover, `&p[n]`; exit 3 today, fail closed): M4.5e2. **339** (parenthesized lone zeros such as `(0)` accepted) and **342** (a truth test of an element address written through a macro, rejected: over-strict): M8's warning sweep; with them `restrict` in the type of a cast or of a compound literal: M8, with the model of `restrict`. **346** (`fp(gt.v[1])` in C and `cerastes_old(gt.v[1].x)` rejected): M8 unless needed (theme (e)) |
| 348–357 | the continuation's second session (2026-11-26): the advisor; the owner, 2026-11-27, inline, "Follow recommendation." under 354, 357, 348 and 349–356, adding under 348: "You also need to fix three dimensions such as `int c[2][3][4]` as well as a matrix of structures e.g. `struct P m[2][2]` as they were not handled in the previous session." | record 0064 items 1 and 15; `internal/pending/m4.5e1e2c/` (357's two tests) | **348** (a structure whose array member holds structures or arrays, rejected at the six positions Part D built for scalars; the third session found a seventh route): M8 unless needed since the re-plan (theme (e)); the owner's added sentence is M4.5e4's (420 (a)). **352** (a `const` row parameter rejected as a `const` array): M4.6. **354** (`calloc` of a structure with an array member capped at 24 values): M4.5e2, by one quantified zero line. **355** (written `reads` atoms and written atoms through a loaded pointer stay rejected): M8 since the re-plan (theme (c)). **357** (the partner-sum amount the lint refuses): S9 (408) |
| 358–394 | the continuation's third session (2026-11-26/27, Part E): the advisor, for the owner's review; 363 and 369 the owner's | record 0064's header ("questions 358 to 394") and items 2, 5, 6, 7, 9, 10, 11, 12 and 17 | **363** (a matrix of structures, `struct P m[2][2]`): M4.5e4. **364** (a contract read of a cell of a matrix member of a by-value structure): M4.5f3. **377, 381, 382, 383 and 384** (an invariant reading `p[e].a[e2]` under a range; `cerastes_old(g[e].a[e2])`; an element holding a structure with an array member; a marker over a range of such elements; a guarded atom on Part E's objects): M8 unless needed since the re-plan (theme (e)). **378** (the Sequencer key for `v[0].a[1] = v[0].a[1]++`: its sub-step was never built, the form is reported `unsequenced`): M4.8 (§3). **390** (three accepted shapes whose Viper the lint refuses): S9, with 442. **393** (a by-value structure of about 4,095 cells kills the tool, exit 139): M4.8, a diagnostic above a stated number of cells. **394** (the amount a call lends on a block's liveness cell: a false alarm): M4.5e1f. Most of this block's review is outstanding (the last subsection) |
| 395–406 | the continuation's fourth session (2026-12-01): 395 and 400 the owner's in the session; 396–399 the advisor; 401–406 the advisor under the owner's overnight rule; the owner, 2026-12-01: "I concur with each of the answers from last session, and have pushed and fixed the position of main." | record 0064's header ("questions 395 to 404") and items 13 and 17 | **396** (whole structure values at three dimensions, rejected; asked again as 410): M8 unless needed (theme (e)). **397** (a guarded range atom at three dimensions, rejected and not measured): M4.5e4, with 417's measurement. **402** (three dimensions under a range over structures, in static storage and as members: not built): M4.5e4. **403 (c) and (d)** (the regrouping weakness still open at `alloc_struct_*` and `copy_arr_*`; three older weaknesses at guard and amount sites): S9 (408, 409). **405**: its witness was built in Part W; the residue is 438 to 442 (S9) |
| 407–419 | the planning of 2026-12-01 (`.claude/plans/m4-5e1e2f-arrays-of-structures.md`): 407–413 the owner's in the question dialog, each the recommended option; 414–419 the planner's defaults, of which the owner answered 415 ("-j24 is the total.") and 419 ("Follow recommendation for 419") | that plan's section 1 and "This planning's questions"; record 0064 items 13, 14 and 17; `plan.md`'s M8 entry (414) | **407** (a fourth Sonnet agent, the lint-owner): every execution session's ensemble. **408 and 409** (admit 357's partner-sum amount with refusing twins and an audit read; the lint tightening in a session of its own): S9. **410** (396 again): M8 unless needed; its long-tier test of the whole copy through a pointer was Part G1's, now M4.5e4's. **411** (a matrix of structures in every storage): M4.5e4. **412** (Part F is record 0064 item 14 as written): M4.5e3. **414** (an array compound literal of arrays rejected at every depth): M8. **415** (-j24 is the total across a session's lanes on the box): every session while the box rule holds. **416** (three texts that name Part F for forms the record gives to M4.5f1 and M4.5e2 (M8 since the re-plan, theme (d)): the record stands and the texts are to be re-pointed; Part W did not sweep "Part F", question 429): M4.5e3 (§3's note names the lines). **417** (397 measured: admitted only if the unchanged lint passes its Viper): M4.5e4. **419** (what Part M leaves rejected: M8 unless needed since the re-plan; a global array of structures as a quantifier's argument if S50 (d) passes): M4.5e3 |
| 420–428 | the re-plan of M4 (2026-12-01, `.claude/plans/m4-replan-order-and-homes.md`): 420 the owner's in the question dialog; 421–428 the planner's defaults, answered inline (421, 422, 424, 425, 426, 428: "Concur"; 423: "Follow alternative"; 427: "These both need to be handled so no cutting either.") | `plan.md`: "The order of what is left", the table "Where each form deferred to M4.5e2 lives now", "Against depth", the rows M4.5e2 to M4.5e4 and S10, M8's entry "The tail of M4.5e2"; `internal/pending/m4-replan/` | **420** (a) Parts G and M: M4.5e4; (b) Part F: M4.5e3; (c) the tail: M8 unless a port, vlibc or M4's acceptance needs a form (each planning). **421** (one more leaf type or building on `vir::LeafPath`, by a measurement): M4.5e4's planning. **422** (record 0065 written at M4.5e2's planning): overtaken by the owner's answer 444 (M4.5e2's plan carries its rule text; the first session files it). **424** (pointer arithmetic before predicates) and **425** (new names stop at three levels; the rules against depth): every later planning and session. **426** (the security evaluation, once, before M4.8 closes): S10; M4.8 takes its fixes. **427** (no seam: pointer arithmetic and heap arrays are one row, run as sessions of one plan if needed): M4.5e2, confirmed against the surveyed size by 446. **428** (a full consolidation of §3 and §8 owed): done at M4.5e2's planning, 2026-12-02 |
| 429–437 | Part W (2026-12-01/02): settled with the advisor while the owner was away; 429's two choices answered as 443 | record 0064 item 17 ("The type witness", "What it does not do") | **430** (the type witness on Viper `function` heads; the lint's reading of a `function`'s clauses against the tables): M4.5f1. The residue of **436** and **431** (rows over a bound local in the pointer form; entries on ghost formals): S9, as 438 and 441 (d) and (e). The review of 430 to 437 is outstanding (the last subsection) |
| 438–443 | after Part W (2026-12-02): the owner, inline, "Follow recommendation" under each (under 438: "Follow reocmmendation") | record 0064 item 17 ("What it does not do"); `plan.md`'s S9 row | **439** first, then **438**, **440**, **441** and **442** (a structure global's group in `program_start` restated consistently, compared with its type's table; rows over a bound local tied to a count; a dropped entry beside a row or matrix allocation of scalars at the same member key; 441's residue (a) to (e); verified shapes whose Viper the lint refuses): S9, which is planned again before it runs. **443** (the re-pointed diagnostics stand; the 88 test files' `Pins:` comments that name M4.5e2 are re-pointed by the session that touches each): every later session |

### Reviews still outstanding from before this planning (no decision is waiting)

**No decision is outstanding:** each question below was settled (by the advisor, or as the planner's default) and
what was taken is built or recorded (378's sub-step as pending, record 0064 item 11); the owner has not given the
review each was put up for. On soundness, in each list's words: "none is unsound" (the third session's), "None is
unsound" (the planning of 2026-12-01's), "Nothing found is a wrong program that verifies" (Part W's; its lint
questions say "unsound in kind" where they are, as 436 does). Verbatim below: the items as put to the owner and the
short questions in full. **One departure:** the third session's other rulings without an owner's line are given by
number only (their text: `git show 9b785a0a:internal/handoff.md` §8, lines 1983–2301).

**After the continuation's third session (2026-11-27).** The owner's words since cover 363 and 369, and, through the
fourth session's item 9 (concurred on 2026-12-01), 374 with 391, 377, 381, 382 to 384, 393 and 394; 373, 379, 380
and 390 were the lint step the owner agreed to under 369, and 385, 386 and 389 were put with 374 (item 3). **Without
an owner's line: 358 to 362, 364 to 368, 370 to 372, 375, 376, 378, 387, 388 and 392.** Item 1 of that list:

1. **392, three internal errors found after the first commit** (fail closed: exit 3, "the program was not
   checked"; never a wrong proof). All three are fixed at the branch's tip; the first commit alone has
   three and the second alone has one (§1). The first two were fixed without asking (the plan's stop rule
   settles an exit 3 within its part) and the third with the advisor, in a commit of its own with its own
   audit read. *Nothing to decide;* the handling is for review. *What would have been the alternative:*
   close on the second commit and list the third for the next session.

and its item 13:

13. **The advisor's rulings of this session, 358 to 394, for review**; those that are test mechanics only:
    358, 360, 368, 370, 371, 387, 388. Under invariant 1, for the owner's eye: four `expect:` lines of the
    staging pin `tests/memory/negative/matrix_reject_slice4_staging.c` were removed in Commit 6 when their
    rejections were lifted (the plan's Flips for staging pins), and six staging pin files were deleted in
    Commit 5 for positives (Flips A (E)).

Question 375 in full; the fourth session wrote of it: "(Question 375 of the last session, which this resembles, is
still an unreviewed exception of that session, not an answer of the owner's.)"

- **375** (the Viper lint; fail closed: without it the lint refuses the Viper of accepted programs). The
  kept-flag and kept-value rows of a loop over a local array of structures whose element has an array
  member (`v[i].a[j]`) were refused because the lint did not know the place. **Answer taken (the
  advisor):** the place may be made known, on the terms of the earlier cases (a global matrix's place, a
  matrix member's place): through a rule tied to the pinned allocation's own counts, member index, leaf
  length and field; the kept-flag, amount and guard rule functions stay textually identical (the agent
  shows the empty diff); refusing twins on real text; every kept-row line that stops being refused is
  listed; if the rows do not pass once the place is known, the agent stops. Provisional until the third
  audit round. The alternative: leave the rows refused, and then no loop over such an array passes the
  full check's lint step.

**After the planning of 2026-12-01** (the owner answered 415 and 419 there; the re-plan has since overtaken 417,
whose measurement is M4.5e4's, and 418, whose order is `plan.md`'s). Items 2, 4 and 7 of that list:

2. **414** (fail closed: rejected). An array compound literal of arrays stays rejected at every depth; M8.
   *Alternative:* M4.5e2.
4. **418** (no soundness content). Five sessions are expected, where the question dialog said "about one
   session" for Part M and "a session of its own, perhaps two" for Part F. Nothing to answer unless the
   order or the scope should change.
7. **416 and 417** need no answer unless the record should be read otherwise.

and the questions:

- **414, an array compound literal of arrays** (fail closed: rejected; the planner's default). `(int[2][3]){…}`
  has no model at two dimensions either, so the three-dimensional literal the fourth session listed as "not
  begun" is not a gap of three dimensions; it stays rejected at every depth and is an M8 entry in `plan.md`;
  the encoder's stale text ("M4.5e1e2c Part E") is re-pointed. *Alternative:* a part of M4.5e2.
- **416, three texts that name Part F for forms the record gives to other sessions** (fail closed:
  rejections kept; the planner's default). A `pure` function that reads a structure is M4.5f1's (record
  0064 items 1 and 14; `check.cpp`'s text says "part F"); a second index or a row under a binder is
  M4.5e2's (item 1; one `check.cpp` text, two self-test texts and a pin say "Part F"); a global or a member
  named inside the quantifier's function is M4.5e2's (item 14 lifts the argument position only). The record
  stands and the texts are re-pointed. *Alternative:* widen Part F (the owner declined the neighbouring
  forms in 412).
- **417, question 397 is measured in G1** (fail closed either way; the planner's default). A guarded range
  atom at three dimensions is accepted only if its Viper lints clean under the unchanged lint and its pair
  behaves; otherwise it stays rejected (M4.5e2). *Alternative:* leave it rejected unmeasured.
- **418, the number of sessions** (no soundness content). Five are expected for what is left (W and G1; G2
  and G3; M1 and M2; M3 and F1a; F1b, F2 and F3), four if the slices land low, six if high. The twelve-hour
  rule decides at each commit; nothing is cut for time.

**After Part W (2026-12-02)** (the owner answered items 1 to 6, which take in 429 through 443; 430 to 437 have no
line). Item 7 of that list:

7. **Questions 429 to 437** (above) were settled with the advisor while you were away; each says what was taken and
   its alternative. The ones that changed what was built: 433 (the lint's reading of a unit whose tables collide,
   changed twice after two audit readings), 436 (the bound local), 435 (a slow error twin withdrawn and replaced).

and the questions, each in one line (their full text: record 0064 item 17 and
`git show 9b785a0a:internal/handoff.md` §8, "Part W (2026-12-01/02)"):

- **430** (fail closed; the advisor): no type witness on Viper `function` heads, and a `pure` function's definition
  check takes none either, until M4.5f1 lifts `pure` functions over structures. *Alternative:* write it now.
- **431** (fail closed; the advisor): which roots carry a witness entry (the typed views of `malloc`, `calloc` and
  `free` and a pointer leaf of a by-value structure parameter or result keep theirs; a `__wf` method's ghost formals
  get none).
- **432** (fail closed; the advisor): an entry whose type has no `alloc_struct_` method is refused only where its
  group reads a type table; elsewhere it is checked for form, a declared root and no duplicate.
- **433** (fail closed; the advisor, three times): a witnessed group is cleared when the run of the variant holding
  its root entry's type finds no problem on any line of the group, never weaker than the lint before Part W.
  *Alternative:* a per-line rule, declined as outside Part W.
- **434** (no soundness content; the advisor): the kept Viper of earlier audit rounds has no witness, so "no real
  file newly refused" is shown over the regeneration and the self-test output only.
- **435** (fail closed; the advisor): a slow error twin (`lint_two_types_atoms_call.c`, past 120 s) was withdrawn as
  undecided and replaced by `lint_two_types_atoms_one_call.c`. *Alternative:* `tests/long/` with a short twin.
- **436** (unsound in kind: a lint admission equal to the base lint; the advisor): the bound local's count is read
  from its root entry's type; the real rows are in the pointer form, which no rule ties to a count: question 438
  (S9). *Alternative:* leave it to S9.
- **437** (an admission that clears nothing the base lint refused; the advisor): a witness entry on a formal that
  is not a structure pointer is accepted; on any other head it is refused.

### The planning of M4.5e2 (2026-12-02): the owner's answers (questions 438 to 449, 466 and 467)

The plan is `.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md`, approved by the owner on 2026-12-02.
**No item below is unsound.** Every form named is rejected today with a diagnostic, except question 343's
internal error (exit 3) and question 237's false alarm, both fail closed.

**The owner's inline answers to Part W's questions** (written into the main checkout's handoff under each
question, and committed as written in `9b785a0a` before anything else): **439, 438, 440, 441, 442 and 443, each
"Follow recommendation".** So questions 439, 438, 440, 441 and 442 (the lint's admissions and residue after
Part W, and the verified shapes whose Viper the lint refuses) are S9's, as `plan.md`'s row already had them by
default, 439 first; and 443 stands as done (the 88 test files whose `Pins:` comments name M4.5e2 are re-pointed
by the session that touches each; the two quantifier-argument diagnostics say M8).

**Answered in the planning's question dialogs** (each with the options as they were put):
- **444, who writes record 0065** (no soundness content). Question 422, which the owner had concurred with,
  said the planning writes it; the owner's message asking for the plan said to write only the plan. **The
  owner: "Plan carries it (Recommended)":** the plan's section 7 is the record's rule text with a table per
  probe and spike, and the first session's orchestrator files it before any code. *Alternative:* the planning
  drafts it.
- **445, the team** (no soundness content). The owner's message said "3 sonnet and 1 opus sub agent"; since
  question 407 a fourth Sonnet agent holds the lint. **The owner: "Keep the lint-owner (Recommended)".**
  *Alternative:* three Sonnet agents, the test-mutator holding the lint again.
- **446, the size and the order** (fail closed: every form is rejected today). The surveys size M4.5e2 at five
  to six sessions against `plan.md`'s "2 (3 to 4)", a guess; question 427's "no cutting either" was answered
  against the old figure. **The owner: "One row, consecutive (Recommended)":** pointer arithmetic first, then
  heap arrays, all under the name M4.5e2, predicates after it; `plan.md`'s figure is 5 (6 to 7).
  *Alternatives:* heap arrays later, as a flat row after M4.7; cut breadth to M8.
- **447, question 229, the bounds row of `*p`** (sound either way: a category). **The owner: "Keep
  `permission` (Recommended)":** `*(p + i)` and `p[i]` get the `out-of-bounds` row; a plain `*p` keeps its
  rows, and its message says the pointer may be one past the end (the plan's Flips P: position maps only).
  *Alternative:* a row on every `*p`.
- **448, question 343's row** (fail closed today: exit 3). **The owner: "Uniform, narrow fallback
  (Recommended)":** an explicit `permission` row at every call for each structure-pointer argument and at
  every return of a structure pointer; the narrow form (only in a function that forms a structure pointer by
  indexing or arithmetic) if the trial changes an existing test's outcome or takes one past 120 s. Its own
  commit (Flips X). *Alternatives:* narrow only; leave it listed for M4.8.
- **449, the sized and aligned forms** (fail closed: calls are rejected today). The planner recommended
  `realloc` and `free_sized` now and the aligned pair to M8, since alignment is not modelled. **The owner:
  "All four now":** `realloc`, `free_sized`, `aligned_alloc` and `free_aligned_sized` get contracts, with a
  ghost alignment fact per block in programs that use them. *Alternatives:* the recommendation; `realloc` only.
- **466, the four deferrals at the row's edge** (fail closed: each rejected with a pin). Two atoms on one
  parameter, so `owns(a[i]) && owns(a[j])` and a range split in two wait (M4.8, where record 0060 item 1 sends
  them); element atoms and ranges on a global or member base (M8; a handoff note had kept `&g[e]` in a
  contract and `owns(g[1].x)` in M4.5e2); heap arrays of structures with an array, owning or marked member
  (M4.8); an `owning(n)` count on a member or global that is not a constant (M8). **The owner: "All four as
  planned (Recommended)".** *Alternatives:* two atoms per parameter now; global and member bases now; all four
  now (about three more sessions).
- **467, question 237's fix changes existing programs' Viper** (fail closed today: a false alarm). Every
  function with a range atom on a parameter gets the range place, assigned or not; programs of that shape that
  verify today change their Viper. **The owner: "Pre-approve, narrow fallback (Recommended)":** its own commit
  (Flips D1), proved change-only, every affected test re-run, any changed outcome back to the owner; the
  narrow form (only where a loop reads or writes through the assigned parameter) if the trial changes an
  outcome or takes a test past 120 s. *Alternatives:* narrow only; leave the false alarm pinned for M4.8.

### The planner's defaults 450 to 465, with the owner's inline answers (2026-12-02)

**Answered** inline in the main checkout on 2026-12-02 and committed as written (`b9a35f5c`). How session 1 acted on them: **451** "Decide in M4.5f1": pointer arithmetic, differences and orderings in a `pure` body are rejected with the home M4.5f1 (record 0065 items 1 and 7; `plan.md`'s M4.5f1 row); **453, 454, 460 and 462** are asked again in full, with their options, in the last subsection (the owner's closing note); **458** "Keep for now, but we should address this later": C++'s `null + 0` stays reported (question 481); **455** "Keep": as built, the report of a stepped owner differs from 455's text, which said `permission`: for an owning local, a cell, a global and a local structure's member the first row to fail at the step is the owner's ending row, `leak` (the block it held is lost), and for an owning member reached through a pointer it is the value row, `permission` (record 0065 item 6, one fault one report); what `o = q + 1` (an owner given another pointer's interior value) reports was not run this session (an assignment of an `ElemAddr` of form `Add`, where `o = &q[1]` is one of form `Subscript`; to be pinned with Part H1's owner tests: §3); `owns_block(&p[i])` stays rejected; **17** and **18**: nothing changed; every other default stands as the owner answered. The text below is as it was asked.

Each says first whether the matter is fail closed or unsound. **None is unsound; none blocks the first
execution session.** They are the planner's defaults (450 to 465; the plan's section 15 has the same list);
each stands unless an answer is written inline under it. Questions the advisor settles in the execution
sessions are numbered from 468.

1. **450** (fail closed). In an annotation, pointer arithmetic draws its null and bound rows as obligations of
   the position (the contract's well-formedness method, an invariant's obligation line, a check row). **An
   ordering comparison in an annotation is a statement ("both non-null, in one object, and ordered") and draws
   no row, so `!(p < q)` there does not give `q <= p`**; a must-fail test and the Annotations page say so. In
   code the comparison keeps record 0028's rows. *Alternative:* a row for the ordering in annotations too, and
   a new specification function to say that two pointers point into one object.

Follow recommendation

2. **451** (fail closed: rejected, M8). Pointer arithmetic, differences and ordering inside a `pure`
   function's body stay rejected: one Viper function serves code and annotations, and the two meanings of 450
   differ. *Alternative:* decided in M4.5f1.

Decide in M4.5f1

3. **452** (fail closed; the owner's answer 466 confirms its deferrals). An atom on one element is the range
   of one element at that address, under the rules of a range atom.
4. **453** (fail closed; no existing Viper changes). A structure that `calloc` accepts today (at most 24
   values) keeps its per-element zero clauses; the quantified zero line is written for arrays on the heap and
   for an array member above the cap. *Alternative:* one shape for all, which changes the Viper of the
   existing `calloc` programs (your approval).

I want calloc to be able to represent more than 24 values so if the alternative is that path than take it.

5. **454** (fail closed; no existing Viper changes). A program with no array allocation of a type keeps its
   heap Viper byte for byte; the length-generic `free` rows are written only for a type that is
   array-allocated in the unit. *Alternative:* one length-generic form for every heap program, a change to
   the Viper of all of them.

This is discussed in: https://pm.inf.ethz.ch/publications/EilersSchwerhoffMueller24.pdf. We should make ourselves the most efficient, even if it requires us to go back and rework

6. **455** (fail closed). An owner never holds an interior pointer: a store of `p + 1` into an owning pointer
   and a step of one (`p++`) are `permission`; `owns_block(&p[i])` is rejected at the annotation.

Keep

7. **456** (fail closed; the owner's answer 466 confirms the member and global case). `owning(n)`'s count:
   parameters on a function; a constant on a member and a global; a constant or an unassigned parameter on a
   local. *Alternative:* a ghost count per owner (M8).

Keep as is

8. **457** (fail closed). The accepted allocation sizes are a product of the element size and a count, in
   either order, and `calloc`'s two arguments; a bare constant that is not `sizeof(T)`, a bare variable and a
   bare zero stay rejected; `malloc(n)` for a `char` buffer is M4.6's.

Concur

9. **458** (fail closed). C++'s `null + 0` is accepted as record 0028 item 2 has it if the plan's spike passes;
   otherwise both modes require a non-null pointer, a listed false alarm in C++.

Keep for now, but we should address this later

10. **459** (fail closed: a correct call of vlibc's function is reported). `realloc(p, 0)` is `precondition`
    (C23 makes it undefined), also for `vlibc_realloc`, which defines it, because the two carry one contract
    token for token. *Alternative:* an exception to the pairing rule.

Keep as is

11. **460** (fail closed; no existing Viper changes). What a walking pointer's dereference needs beyond the
    user's invariant is given without changing any existing loop's Viper. *Alternative:* a well-formedness
    conjunct for every pointer a loop assigns, in every program (your approval; M4.8).

We need to disucss this further as I'm not sure what you are asking or presenting here.

12. **461** (no soundness content). The tutorial gains sections in its arrays and heap chapters, as `plan.md`
    says; `tutorial/index.adoc`'s "gets its chapter" is corrected.

Keep

13. **462** (no soundness content). The array insertion sort is written for cerastes (VeriFast has none, so
    there is no line map); `mergesort_and_binarysearch.c`, `quicksort.c` and `array_of_struct.c` of VeriFast's
    examples are listed as candidates for M4.8's differential set, not owed.

If we are able to do sorting by the end of this milestone I would like to pull it here rather than in M4.8

14. **463** (fail closed). `aligned_alloc`'s alignment argument must be a constant power of two not below the
    type's alignment; the alignment fact exists only in programs that use the sized and aligned forms; a block
    received through a user's `owns_block` has no known alignment, so `free_sized` of it is reported (listed;
    an annotation for it is an M8 entry).

Concur

15. **464** (no soundness content). The eight message strings in `src/` that name M4.5e2 and have no row in
    `plan.md`'s table are re-pointed to M8 by the part that touches their function; the 55 test files whose
    `Pins:` comments name M4.5e2 for forms with other homes are re-pointed when touched.

Ok

16. **465** (no soundness content). Question 343's row is the first part of the second session, not of the
    first; the change to the `*p` row's message (Flips P) alters the position maps of existing programs and
    nothing else.

Ok

17. **The size, against "Against depth"** (no soundness content). M4.5e2 is five sessions expected against the
    two `plan.md` had; every status entry reports sessions used against five, and at the close of a tenth the
    next step is a question to you.

5 sessions is fine for now. The problem was we were 3 layers of subsessions deep before

18. **Reviews outstanding from earlier sessions** (no decision is waiting; each item is fail closed or has no
    soundness content, except 436, which is "unsound in kind": a lint admission equal to the lint before Part W,
    S9's). Found by the consolidation: the advisor's rulings 358 to 362, 364 to 368, 370 to 372, 375, 376, 378,
    387, 388 and 392 of the continuation's third session, the planner's defaults 414 and 416 to 418 of
    2026-12-01, and the advisor's rulings 430 to 437 of Part W have no line of yours. They are in the
    subsection "Reviews still outstanding from before this planning" above. Each stands unless you write
    otherwise. Two of them left work behind that §3 now lists: 378 (a sequencing sub-step never built: M4.8)
    and 416 (rejection texts that still name "Part F": M4.5e3).

Keep as is unless it's problematic

These questions are getting way more terse than they have been. Write out the complete question with the options rather than a one sentence statement as some of these are difficult for me to understand what you are asking.

### Settled with the advisor in M4.5e2 session 1 (questions 468 to 486, 2026-12-02/03)

Each says first whether it is fail closed or unsound; **none is unsound**. The taken answer is built (or listed where it says so) and the alternative is given; each stands unless you write otherwise under it. Records 0065, 0059, 0042, 0039 and 0028 carry what each decided; the reports are in `internal/pending/m4.5e2/s1/`.

- **468 (Part A, S51 (b))** Fail closed: until the C++ conditional value is built, C++'s `null + 0` is reported
  (`null-dereference`), a false alarm in C++. S51 (b) verified the conditional value, but its cost was measured
  under a box load of 5 to 67 from another tenant (medians 0.94 to 1.07 of C's, spread ±25%), which does not
  decide the 10% line. **Taken:** the lowering builds the non-null form first in both modes; the conditional form
  for C++ is a sub-step of its own, built only if a re-timing inside the window on interleaved C and C++ pairs
  shows no more than 10%. *Alternative:* build the conditional form now and switch if the re-timing fails.
- **469 (Part A, Flips P)** No soundness content (a message in position maps). The `*p` row's new clause ("…, or
  `p` may be one past the end of its object") goes on the `permission` rows of a place reached by dereferencing a
  pointer value with no bound row before it (`*p`, `p->m`, the last step of `p->q->m`, an unnamed object), at
  `deref`, `store`, `cell_write` and the leaf-store loop: inside A5's named functions, so inside the pre-approved
  flip. Not on `p[i]` (its `out-of-bounds` row comes first) nor on places by name. Keyed on the VIR node, not the
  message text; the clause names the dereferenced pointer as the row spells it ("the pointer" when unnamed).
  Counts over the baseline's maps: about 1,900 programs. *Alternative:* plain `*p` only (about 1,145 programs).
- **470 (Part A, the compiler cells)** Fail closed (each a rejection of a correct-but-warned program, as the
  owner's strict-reading rule has it). Rejected: `p + i`/`a + i` in a truth test or a null comparison, as `&p[i]`
  is (`array_address_null_test`; GCC `-Waddress` at `-Wall`); `return a + 1;` (`return_local_address`, both modes;
  clang in both, GCC in C); `p + 1 == p + 1` and `p < p` (`self_comparison`; after edg-backend lists every caller of
  `same_pure_expr`); `*p++ = *p`, `p = p++`, `*q++ + *q` (`unsequenced_modification`, both modes; GCC
  `-Wsequence-point` at `-Wall`); an ordering against a null constant, by the encoder in both modes (cerastes'
  front end accepts it in C++ too, P86 (e)). Accepted (no compiler warns): `i + p` with `char`/`bool`, `p - p`,
  `(a + 1) + 1`, `&a[1] + 1`, `(p + i)->x`, `p ± u`. *Alternative:* follow clang only.
- **471 (Step 0, staging pins)** Fail closed. `owns_block` of an element's value (`owns_block(a[1])`,
  `owns_block(a[1].q)`) is record 0065 item 1's M4.8 row; `owns_block` of the address of a local object (a local
  array's decay, `&s.q`) is never the start of an allocation and is rejected with no session (record item 18).
- **472 (Part B)** Fail closed: C++'s `bool += p` (P86 (a) R-a2) is rejected by the target's type
  (`unsupported_expression`, M8).
- **473 (Part A)** Fail closed either way: `m + i` of a row parameter is `&m[i]` (P86 (d), the expected branch), so
  the record's conditional M8 row for row pointers is lifted. *Alternative:* keep it rejected (the plan's cut 4).
- **(Part A, soundness, no choice)** Arithmetic and ordering on `void *` and on function pointers reach the encoder
  in C (P86 (a) R-a1: warning #1143-D only); every new case tests the pointee and rejects them, with a check.cpp
  backstop and must-reject pins; audit round A reads it first.
- **474 (Part A, folded forms and row pointers)** Fail closed either way. The gate opens in code and in an address
  constant the front end folds (`const_depth <= addr_const`): `ga + 2` and `&g + 1` are read as `&ga[2]` and
  `&g[1]` (consistency with `&ga[2]`, which is accepted in code today; the reason first given, that Flips A's C++
  `&g + 1 == &h` needs it, was wrong: C++ folds that whole comparison to an integer constant, question 478); a folded
  integer constant over addresses (`&ga[1] < &ga[2]`, `&gs.x < &gs.y`, `&ga[3] - ga`) keeps today's rejection (M8). Of a row
  parameter only `m + i` is built; `m - i`, a difference and an ordering of two row pointers are rejected by the
  encoder at their C line (M8). *Alternative:* keep every folded form rejected (`const_depth == 0`), which would
  have contradicted Flips A.
- **475 (Part B)** Fail closed: a stepped `ref_to_uninit` local, global or member under `--strict-init` is
  `uninit_ref_initialized` at the update (its assignment rule admits no step). *Alternative:* report it only when
  passed on, as for a parameter.
- **476 (Part A, wording and backstops)** No soundness content: "subtracts from `p`, which may be null"; a null
  constant operand of an ordering or a difference refused by `check.cpp` too; a `PtrDiff` result a signed
  non-enumeration integer; an annotation's refusal names record item 7 (Part C).
- **477 (Part A, the end-to-end probe)** Fail closed, each: `*(m ± i)` of a row stays rejected as `*m` is (record 0064
  item 13); C's folded `&a[3] - &a[1]` over a local array keeps today's rejection (C++ does not fold it); C++'s `&*(p +
  i)` stays rejected (as `&*p` is in C++, to be measured); for two pointers into different objects the `overflow` row
  fails beside `pointer-comparison` and the tests expect both; `void *` and function-pointer arithmetic is reachable
  only through casts. *Alternative:* build C++'s `&*e`.
- **478 (Part A, folded comparisons)** Fail closed: C++ folds `&g + 1 == &h` to an integer constant, so it keeps
  today's rejection (no rule opens `padd` inside a folded integer constant: it would reach `case` labels and array
  bounds, where the record has no rule); the plan's Flips A row for `global_address_arith_cpp.cpp` does not happen.
  The widening of 474 is narrowed to `p + i` and `p - i`: a difference and an ordering stay closed inside any folded
  constant. *Alternative:* option B, `padd` and a scalar global's `&g` opened inside a folded integer constant in a
  function body.
- **479 (Part A, row pointers; reverses 473)** Fail closed: all pointer arithmetic on a row pointer (`m + i` too) is
  rejected at its C line (M8). A frozen measurement found that no position takes `&m[1]` as a value today (a call
  argument, an initializer and a comparison are each `unsupported_type`), so `m + i` would have no consumer and no
  positive test (invariant 2). *Alternative:* keep `m + i` accepted with no position that uses it.
- **480 (Part A, audit round A)** Fail closed, each. (1) A structure copy from a pointer formed by arithmetic whose
  structure has an array member is rejected at its C line (M8): its Viper is correct but the lint refuses it, and an
  accepted shape no test may hold cannot meet invariant 2. *Alternative:* a lint rule admitting a minus offset and a
  nested `loc` base in the slot-root reader (beside the amount and kept-flag rows: the owner's). (2) EDG's
  discretionary warning #170-D (`pointer_outside_base_object`) is allowed in a verified or failing test's rows, by a
  sentence in record 0065. (3) Audit finding 1 (a call's message spells `*p + 2`) is fixed for the new forms only, so
  no existing map changes. (4) Audit finding 3 (`return &(p + 3)->x;` and the older `return &p[3].x;` reach an
  `internal` row after the right user error: exit 3) is not taken: it predates Part A and fails closed; listed for
  M4.8.
- **481 (Part A, S51 (b))** Fail closed: the re-timing in the window (medians of C++ against C: 1.127, 1.076, 0.977,
  at a box load of 24 to 45 from another tenant) puts one program over the 10% line on a measurement that is not
  clean, so the non-null form stays in both modes and C++'s `null + 0` and `null - null` are reported, a listed limit
  (M8; the owner's 458); whoever lifts it re-times on a quiet box. *Alternative:* re-time again before deciding.
- **482 (Part B, audit round B finding 4)** Fail closed (strict mode only adds rejections): a marked local stepped
  through an alias under `--strict-init` is not refused (nor was `*qq = &y;` before); listed in record 0042 item 8,
  with refusing `&q` of a marked local under strict mode as M4.8's; question 475's "refused at the update" narrowed
  to a step by name. *Alternative:* refuse `&q` of a marked local under `--strict-init` now.
- **483 (Part B, audit round B finding 3)** Fail closed in straight-line code (every consumer reports the interior
  value), open in loops until probed: a store through an `int **` alias into an owning member or global (the step and
  the older `*pp = &(*pp)[1]`) reaches no value row at the update. Record 0065 item 18 says so and carries it to
  Part H1 as a trap; a loop probe decides before Part B's commit (a missed leak, if one verifies, goes to the owner).
  *Alternative:* add value rows for alias stores into owning leaves and globals (changes existing Viper: the owner's).
- **(Part A/B, test mechanics; for your review under invariant 1)** `ptr_step_owning_loop.c` and
  `ptr_arith_add_null.c` are rewritten to fail once, not given a second row (the advisor). `ptr_step_owning_loop.c`
  was new in Commit 4. **`ptr_arith_add_null.c` was committed in Commit 2 with two rows, `lifetime @ L11` and
  `null-dereference @ L11`** (a parameter with no contract fails both); Commit 4 gives its program the contract
  `CERASTES_REQUIRES(p == NULL || cerastes_owns_range(p, 2))`, so the parameter is live and holds two elements unless
  it is null, and **removes the `lifetime` row**: the one `expect:` line of a committed test that changed this
  session. The test is the session's own, it still pins the row it was written for (`p + 1` on a pointer that may be
  null: "adds to `p`, which may be null"), and the change came with the program change that makes the row go
  (with `cerastes_live(p)` alone the pointer is non-null and the bound row would fail instead). *Alternative:* keep
  Commit 2's program and both rows.
- **483, corrected by 485 (Part B, round B finding 3 and short read B2)** No missed leak (fail closed): the loop probe
  found every interior value in an owner reported where its block would leave. The reason is not "every owner update
  passes a value row" (false: an alias store reaches none) but that each offset-less loop exemption term only carries a
  token its invariant holds, and every exit row carries `offset_of == 0` (record 0065 item 18, record 0059 item 10
  amended). Stale held ghosts add false alarms only. Pins: the cm3 and mn_null pairs (and cg3, md if under 120 s), the
  o_alias pins. A trap for Part H1. *Alternative:* value rows at alias stores into owning leaves and globals (changes
  existing Viper: the owner's).
- **484 (Part A, short read B2 finding 2)** Fail closed (each verifies correctly): the copy guard covers place steps,
  not value roots; a copy through a comma (C23) and through a pointer local is lint-refused (S9, with 442; no test may
  hold it); a copy through `?:` lints clean only because the copy's base is opaque to the lint (an S9 admission;
  pinned). *Alternative:* reject a `?:` or comma root in the guard (a src change before Commit 4).
- **486 (Part B, short read B2 finding 3)** No soundness content: six committed self-test cases' expected message
  text gains "before the start or" with the wording fix; category, line and count unchanged (checked by the inverse
  rewrite): a re-point by name, listed in status.

### Settled with the advisor in M4.5e2 session 2 (questions 487 to 505, 2026-12-03)

Each says first whether it is fail closed or unsound; **none is unsound**. The taken answer is built (or listed
where it says so) and the alternative is given; each stands unless you write otherwise under it. Questions 499 and
501 are yours and are in the last subsection. Record 0065 (items 1, 7 to 11 and 14), records 0064 and 0028 and
`plan.md` carry what each decided; the reports are in `internal/pending/m4.5e2/s2/`.

- **487 (Step 0, mechanics)** No soundness content. The session ran on the Linux workstation (the owner's move of
  2026-12-03): where the plan says "the Mac" for a local compile it is this machine, the build lock is `flock`
  (`lockf` does not exist here), and the one local run of the session's new tests was made here; macOS was not
  exercised. *Alternative:* drop the local run, whose reason (a platform the box cannot show) is gone.
- **488 (Part X, the flip's re-run against the box's window)** No soundness content. The session started at 14:35
  UTC and the window opens at 21:00. Taken: audit round X and the flip proof at once; the baseline retaken on the
  proved X snapshot; the must-fail files whose error is at a call or return carrying a structure pointer re-run
  first, under the cap (only they can change outcome if the row is exactly Silicon's own check); the verified
  bulk held for the window unless it fits earlier; a file over 120 s re-timed alone on both builds before it
  sends X to its narrow form. *Alternative:* the whole re-run at once under the cap.
- **489 (order inside the first il-analyst)** No soundness content. X1 before spike S52 (the plan's Step 0 has the
  spike first): S52 gates only Part C, and X1 heads the flip's chain. S52's rows (a), (b) and (e) first; (c) and
  (d) are item 14's (Part D). *Alternative:* the spike first, as written.
- **490 (Part C, the measure)** Fail closed. Record item 7 lists a measure among the positions; the plan gives a
  measure's lowering and test to Part D (sub-step D5). Taken: Part C opens a `requires`, an `ensures`, a loop
  invariant and a `check`; in a loop measure and a function's `decreases` the new forms stay refused with a text
  naming Part D, behind a backstop keyed on the new forms only (`p[e]` and `*p` in a measure do not change).
  *Alternative:* open the measure in Part C.
- **491 (Part C, bases of the value form in a contract)** Fail closed. `p ± i` and `&p[e]` as a value in a contract
  take a pointer parameter as their base; a global or `static` array, an array member, a row and the result are
  rejected (M8, with theme (c)'s rest). In a `check` and an invariant the bases are the code's. *Alternative:* every
  base the contract's element reads take.
- **492 (Part C, a row pointer at an offset)** Fail closed: refused by record item 1's row-pointer row before any
  annotation form is read.
- **493 (Part C, a `pure` function's own contract)** Fail closed: it stays closed to pointer arithmetic,
  differences and orderings, with the pure body (M4.5f1, your answer 451): a pure function's contract is the pre-
  and postcondition of the one Viper function. *Alternative:* accept it as any contract.
- **494 (Part C, a base below the pointer)** Fail closed: `owns_range(p - k, n)`, `owns(*(p - i))` and
  `reads(*(p - i))` are rejected (M8); item 8 names `p + k` and `&p[k]` and states `0 <= k`.
- **495 (Part C, what an offset may name)** Fail closed: the offset `k` of a range atom and the index of an element
  atom are held to the count's rule (parameters and constants; no result, `old` or call), since partners need the
  same `k`. *Alternative:* also `result` in an `ensures`.
- **496 (Part C, `live` of an element)** Fail closed: `live(p + i)`, `live(&p[i])` and `live(p[i])` are rejected
  (M8); the record has no rule for them.
- **Checkpoint 3 (the split; no soundness content).** The session closed on Part X and Part C moved whole to
  session 3: at 16:48 UTC, 2 h 13 min were used, Part X's commit was estimated about two hours away (its re-run and audit
  fixes; it came at 18:07 UTC, from where the same sum is about 12.0 h, at the line), and 4.2 h + Part C's 5 h (a third added for its hours outside the box's window) + the close-out's 3 h is
  about 12.7 h. *Alternative, the owner's:* begin Part C's item 7 half and commit it alone (it divides a part).
- **497 (Part X, audit round X issue 2)** Fail closed. Where the argument (or the result) is not provably
  well-formed AND the callee holds an atom on that parameter (or is `free`, or the `ensures` has an atom on the
  result), the line now reports two errors where it reported one: the new row, then the atom's own row. Both are
  true reports; no existing test has the shape. Taken: as built (the placement the plan gives: the row before the
  callee's rows), said in record 0065 item 11 and on the Memory page. *Alternative, for your review:* no row where
  the callee's own unguarded atom row already asserts the same formula for that parameter (it needs its own
  argument for guarded atoms and for `free`, and it narrows "Uniform").
- **498 (Part X, test mechanics)** `range_struct_past_end_live.c` (new this session) registers both rows at its
  call line, since the shape of 497 draws two by design; its `Pins:` comment is corrected.
- **500 (Part X, audit round X should-fix 5)** Fail closed (exit 3, older than Part X): `gw(&v[c ? 1 : 0])` over a
  structure with a matrix member stops with "'if' cannot be used in patterns". Its cure (pass the row's bound local
  as the call's argument) is not taken: the lint does not read the binding, which is harmless only while nothing
  but the row reads it. Listed for M4.8. *Alternative:* take the cure with a lint rule for the binding.
- **502 (Part C, a read at an offset over a non-parameter base)** Fail closed: `*(g + 1)` in a contract over a
  global or member base stays refused with the value forms (M8), although `g[1]` is accepted.
- **503 (Part X, the binding)** No soundness content: the binding (`var b__<n>: Ref`, `b__<n> := <argument>`) the
  row needs where the pointee's shape quantifies is part of Flips X; the flip is additions only (rows, their map
  entries, bindings), proved by the exact inverse rule.
- **504 (Part X, round X's small items)** Taken: the self-test's exclusion of Part X rows keyed tighter; C tests
  of the binding, of a `?:` argument and of NULL; the row stays a plain conjunction (the lint pins the quantified
  row's formula); the older exit 3s the round found are listed (M4.8, and Part D's facts).
- **505 (Part C's lint, for session 3)** Fail closed either way (it decides whether a lint rule may be written, not
  what verifies). The lint refuses every range row that starts at `offset_of(p) + k` at one test ("the range does
  not start at `offset_of(X)`"). The plan sends to you "any edit that would loosen an amount, guard, kept-flag or
  offset-zero rule of the lint". Taken: a second, separately pinned production for `offset_of(X) + K`, with the
  upper bound tied to the lower, is record 0065 item 25's planned shape ("an offset in a range atom's bounds") and
  not a loosening, on three conditions: the zero form's branch stays byte for byte as it is and `lintcmp` shows no
  existing file newly clean; the lint-owner first compares the ten sites that hard-code the zero form with the
  plan's list of offset-zero rules (the rules about a block's owner: `owner_assignment_ok`, `has_offset_zero`,
  `forperm_exemption_problem`, `carried_term_family`, any test of `offset_of(..) == 0`); those stay untouched, and
  a rule that could only be written by touching one stops and comes to you. *Alternative:* your question before
  any lint work of Part C.

### Settled with the advisor in M4.5e2 session 3 (questions 506 to 544, 2026-12-03/04)

Each says first whether it is fail closed or unsound. **One is not "no soundness content" and is yours: 529**, in
the last subsection with 506 (whether the session-length rule stands). The taken answer is built (or listed where
it says so) and the alternative is given; each stands unless you write otherwise under it. Record 0065 (items 1
and 7 to 11) carries what each decided; the reports are in `internal/pending/m4.5e2/s3/`. The advisor was the
`advisor` tool in every call.

- **506 (session length)** No soundness content. Your first message lifted the twelve-hour cap and left the length
  to the planner and the orchestrator. Taken: the decision is made only at a split point; a part that has begun
  runs to its commit; the next part starts only if the orchestrator's context has not compacted, or has compacted
  once with the state log current and re-read; never after a second compaction; no hour limit. *Alternative:* a
  fixed hour limit. Asked of you in the last subsection.
- **507** Question 501 was not the advisor's to settle; it was asked of you with 499 (your answers: "Retire with
  Part C" and "This session, as Flips X2").
- **508** Fail closed: `owns_range(k + p, n)` (the offset written first) stays rejected, M8, with a pin.
  *Alternative:* accept both spellings.
- **509** Fail closed: an atom at an offset in a `pure` function's own contract stays rejected (M4.5f1); `p - c` as
  a quantifier's or an application's pointer argument stays rejected (M8); C++'s `&*(p + 1)` as such an
  argument stays rejected (M8) while C23, whose front end folds it, accepts it. Pins per mode.
- **510** Fail closed: a global or `static` array plus a constant (`g + 1`, `&g[1]`) as a value in a `check` or a
  loop invariant is built, in the folded and in the written spelling with one verdict (the front end's original
  expression is peeled and the unchanged argument-form test applied); an integer constant the front end folds
  from two addresses stays rejected; `check(g + 1 != NULL)` stays rejected. *Alternative:* refuse both and amend
  items 7 and 10.
- **511** Fail closed: `owns(p[0])` in one clause against `owns_range(p, 1)` in the other stays rejected, with a
  text of its own ("the same range spelled differently"); `owns(p[i])` pairs with `owns(p[i])` and with
  `owns(*(p + i))`.
- **512** Fail closed: a constant negative offset is rejected at its C line in an atom's base and in a
  quantifier's or an application's argument; a symbolic `k` is guarded by the shape line's `0 <= k`, and a caller
  that passes a `k` that may be negative fails at the call's shape row.
- **513 (the offset's shape in VIR)** Unsound if a consumer of a range atom misses the offset (Silicon is no
  backstop). Taken: the offset is an operand of the range atom beside the count and the base stays the bare
  parameter; the consumers are found with the compiler (the type or name of what they read changes), each first
  fails loudly on a non-zero offset and is then built with one dropped-offset mutation that fails a named case;
  the table goes to audit round C-b. *Alternative:* a derived base expression, which every rule keyed by the
  parameter would have to see through.
- **514** No soundness content: the order of the session's first steps; the encoder half re-proved closed on the
  new baseline before any composed tree.
- **515** Fail closed: in a contract's count, offset, index and trailing quantifier argument the new value forms
  are rejected (M8, with pins); in the index of a `check` or an invariant they are rejected too (the case pair
  that would have shown the one-object obligation firing there became one pin row).
- **516 (the marker experiment)** A check on 513, outside the test budget: on a copy of the tree every range atom
  the Builder makes gets a marker offset and the whole self-test corpus is lowered without Silicon. At the first
  sub-step: 866 cases with a range atom, none lowered silently. It is rerun when the last consumer is built, and
  its result blocks audit round C-b.
- **517** Test mechanics: the second run of the two new pin files; `p + 0` as a function in an existing positive;
  two files restored on top of the cap for invariant 2; the Builder drops a constant-zero offset, so the zero
  form's text never changes.
- **518 (the lint's scope for Part C)** Fail closed (it decides which emitted text the lint refuses, not what
  verifies): rules P1 (a range's bounds at `offset_of(X) + K`), P2 (the shape group), P3 (partners) and P5 (the
  tie of a quantifier's two read classes); what the lint leaves unread is pinned by name for S9.
- **519** The audit rounds' lists: C-a reads the partner guards first and the encoder's item 7 sites; C-b items 8
  to 10; a third round if the lowering's diff for the offset alone passes 700 lines.
- **520** Mechanics: go on under another tenant's load; a timeout under load is neither a pass nor a failure.
- **521** Flips X2 (your answer to 499) runs after Part C's commit, on a baseline retaken at that commit; item
  11's "leaves at any depth" is re-surveyed first and the record amended before code.
- **522, withdrawn, and 528 (the overflow row of a pointer difference in an annotation)** 522 dropped the row
  everywhere; the auditor's revised report showed that this opens an internal error (a `pure` application's
  parameter-range row rests on the argument's own rows) and lets values outside the type through conversions and
  operators. Fail closed as taken (528): the row is dropped only where the difference is itself the operand of a
  comparison with a signed operand of its type or wider (`p <= q && q - p == k` verifies under `live`); everywhere
  else the user sees an `overflow` row (`(q - p) + 1 == k` reports it). The auditor's five-function probe passes.
  *Alternative, yours:* the model states that an object has at most `PTRDIFF_MAX` elements, which changes every
  program's Viper (the last subsection).
- **523 (the box went down at about 23:18 UTC)** Mechanics, then overtaken by your two messages: the advisor
  settled a narrow local fallback; your messages made every run of the session local.
- **524** `ptr_arith_reject_pure_arg.c` has one row, not several as question 501's text said: all four staging
  pins are deleted with Part C (the last subsection says so).
- **525** Fail closed: `check.cpp` refuses a range over rows at an offset, with a rejection case; the lowering's
  internal error stays behind it.
- **526** The self-test's hook on the production Builder (`set_test_range_offset`) is not in Part C's committed
  tree (audit round C-a, finding 9).
- **527** Fail closed: the element read `*(p ± i)` in a `requires` and an `ensures` is record 0060 item 5's read
  with the form carried; `*(p - i)` is never a negated index.
- **529 (audit round C-a, finding 2)** NOT "no soundness content": an annotation that C makes false is reported
  verified, and no code is affected. Kept as built for this session; yours, first in the last subsection.
- **530 (finding 6)** Fail closed: the value form (`result == p + i`, `&p[i]`) over a pointer to structures in a
  contract and a loop invariant is built (it was only record 0064's rule to lift); `(p + i)->x` in a contract
  stays rejected (M8: write `p[i].x`).
- **531 (finding 8)** Fail closed: a pointer difference across qualifiers in a contract is rejected with a pin
  (record 0040 item 2's guard against handing back a writable pointer to a `const` object).

- **532 (the lint's amount rule and a range at an offset)** Fail closed either way. Not the advisor's: yours, in
  the last subsection. Part C's commit waits on it.
- **533 (sites settled as guards by reading)** Fail closed (each stays an internal error on a non-zero offset).
  About two dozen readers of a range atom in the lowering were settled as "no program reaches this with an
  offset" from the code, with the excluding test named in a comment and no case that reaches them. Accepted for
  building as "guard, read not shown"; the marker rerun names the site of every case that still stops, and the
  second audit round reads each reason. *Alternative:* a hook case per site.
- **534 (the audit rounds of Part C)** Round C-b runs on a composed snapshot when the offset's consumers are
  complete, while the quantifier's base is built; a third round reads everything between C-b's snapshot and the
  joined tree; the lint's diff gets a read of its own before the commit.
- **535 and the orchestrator's answers to the lowering agent's two questions (test mechanics)** Fail closed. The
  lowering chain took the callers' leftovers before loops, and one attempt at a caller that holds a kept
  fraction (the one program that would give four needle-only mutations a Silicon verdict). What stays caught
  only by a text check, or by nothing, goes to round C-b by name as "reason read, not run".

- **536 (a quantifier's or an application's pointer argument at an offset)** Fail closed. The offset is an integer
  constant (`forall(f, p + 1, n)`, `g(&p[2], n)`); `p + k` with a variable is rejected (M8). Record item 10's
  "`c` reading no memory" could be read either way; every example and test uses a constant, and the same fact
  is stated over a second pointer parameter placed with `q == p + k`. The record's amendment followed the code
  by minutes (a deviation, in the status entry). *Alternative:* expression-valued offsets in the quantifier's
  read classes and in the tie between two classes.
- **537 (audit round C-b, W1: a negative constant offset written with an operator)** Not unsound (an
  unsatisfiable `requires`: the function verifies whatever its body does and no caller can call it, as with
  `requires(1 <= 0)`). The front end does not fold operators over constants inside an attribute's argument,
  so `owns_range(p + (0 - 1), n)` passes the encoder's test of question 512. The advisor declined to refuse
  every operator expression over constants (it would also refuse `owns(p[N - 1])`) and declined an evaluator
  in the encoder. Taken: the checker refuses it if VIR already has a constant evaluator; if not, question
  512's rule is narrowed to "a constant as the front end delivers it" and the form is a recorded limit, pinned
  by a caller failing its shape row. `(unsigned)-1` and `-1u` are refused as a negative constant offset (the
  encoder agent's fail-closed choice, kept, with a record sentence and a pin).
- **538 (what happens if question 532 is unanswered when the rest of Part C is ready)** Refusing callers of a
  `reads` range at an offset in order to commit is a cut outside the plan's list: yours, never built without
  you. The full check is not run before your answer, since either answer changes the tree.

- **539 (`1 + p` as a quantifier's or an application's pointer argument)** Not unsound: the third audit round showed
  the emitted Viper is byte for byte that of `p + 1`. Accepted, although an atom's base keeps rejecting `k + p`
  (508): refusing it would have meant new encoder code after the last audit. Recorded after the code (a
  deviation, listed). *Alternative:* refuse it for consistency.
- **540 (what the Viper lint refused of Part C's real text)** Fail closed. Two refusals came from rules the lint
  agent wrote this session (a compound offset at a call; a false alarm of the loop rule) and were fixed; one
  from an unreachable self-test case, removed; one from an older rule that reads the slot of a scalar ghost
  tie and accepted only `offset_of(p) + e` (the lowering writes a slot below the pointer as `offset_of(p) -
  e`): not a reserved rule, admitted with twins. The amount line and the two kept-fact intervals are reserved
  rules: yours, question 532.
- **541 (a constants-only offset the checker cannot compute)** Fail closed, and it changes outcomes: such an
  offset is rejected (audit round C-c's V1: a negative one made the function verify vacuously). In C++20 this
  takes away the last spelling of an enumerator as an atom's offset (`p + (int)N` verified before the rule: a
  probe); shifts and 128-bit operands are rejected in both modes; five spellings that drew an error row are
  rejections now. Record 0065 item 8 lists them. *Alternative:* extend the checker's evaluator to enumerators
  and shifts.
- **542** Mechanics: question 532 restated to you as a class question while agents ran; the question dialog when
  nothing else moves.
- **543 (a `pure` application at an offset whose callee's contract holds a quantifier)** Fail closed, and a
  narrowing of record item 10 for your review. The third audit round found an internal error there that was a
  regression; its repair was re-read and two more shapes still ended in an internal error. After two findings
  in one rule the plan's default was taken: the construct is rejected at the application's line (M8), and for
  such a callee Part C changes nothing. The workaround is a second pointer (`q == p + 1 && g(q, n)`).
  *Alternative:* accept it when every quantified clause of the callee is in the plain form a written
  quantifier at an offset must have; that is a predicate whose completeness only probes can show.
- **544 (the last re-read's finding on 543's rule, and whether to change code again in this session)** Fail closed.
  Round C-f found the rule still rejects one form the base verified (an array under a written pointer cast
  for a parameter the callee's quantifier does not touch). Taken: NO more code in this session (about
  seventeen hours, one compaction); the finding blocks Part C's commit and is the next session's first step,
  with option (2) (accept every element address for such a parameter) as the recommended default and a
  re-read of its own; option (3) (keep the rejection, M8) is yours. *Alternative:* fix it now.

### Questions for the owner (after M4.5e2 session 3, 2026-12-04)

Each says first whether it is fail closed or unsound, and gives a recommended default.

**1. Question 532: ANSWERED.** **THE OWNER ANSWERED QUESTION 532 IN THE SESSION'S LAST DIALOG (2026-12-04, between 13:41 and 13:42 UTC): "Admit (Recommended)".** It is kept here in full for the record; nothing more is asked. The next
session applies the three patch pairs and has an auditor read the lint's whole diff before Part C's commit.
**The question as it was put (fail closed either way: it decides which emitted Viper the lint refuses, not
what `cerastes verify` reports):**
The Viper lint is an allow-list over the text cerastes emits; the full check runs it over every test's Viper
and over the VIR self-test's output. Three of its OLDER rules, of the kinds the plan reserves for you ("any
edit that would loosen an amount, guard, kept-flag or offset-zero rule of the lint"), refuse text that Part C
emits for programs that verify:
- **the amount line** (the amount rule, record 0060 item 6): when code CALLS a function whose `requires` holds
  `reads_range(p + k, n)`, `reads(p[i])` or `reads(*(p + k))`, the share lent to the callee is computed from the
  range's first element, which is now at `offset_of(p) + k`; the rule knows that element only at
  `offset_of(p)`. Refused today: six C programs (the Memory page's example `element_atom.c`,
  `ptr_spec_elem_atom_get_set.c`, `ptr_spec_range_offset_var.c`, `ptr_spec_range_offset_loop.c`,
  `ptr_spec_second_pointer_value.c` and its twin) and 13 self-test cases;
- **the kept-fact intervals** (two guard-interval rules, records 0061 and 0062): a function whose own contract
  holds a `reads` range at an offset beside a `pure` application or a quantifier over that range: the fact
  kept from `requires` to `ensures` is guarded by the range's interval, which now starts at an offset. Refused
  today: 7 self-test cases; no C test has the shape;
- **the application guard** (`app_guard_quantifier_problem`, record 0062): a quantified clause read through a
  second pointer placed with `q == p + 1`, where the elements are held by `p`'s range. Refused today: the test
  of the very workaround the checker's message recommends
  (`ptr_spec_apply_quantified_callee_second_pointer.c`) and its twin.
No `owns` form at an offset produces any of these lines.
*Options.* **(a) Admit a range at an offset in those three rules (recommended).** Each production exists as a
patch pair on a copy, never applied: the old form's branch byte for byte; reachable only for the call or the
function that holds that range at that offset; a mutation class that adds an offset to ordinary lines leaves
no mutant clean, and a deliberately ungated variant admits them; with all six patch files the full check's
two lint commands give 0 refused over the final tree's tests and self-test output, the lint's own suites
pass, and the old corpus (7,832 files) is unchanged. Two things you should know before saying yes: the
application-guard patch's call-site gate is not shown by the old corpus to decide anything (no old line where
only that gate decides), and it reads the atoms of the next method call anywhere later in the body, not of
the call the row belongs to; and no auditor has read the lint's diff yet (it is the next session's first
audit, after your answer). **(b) Keep the rules.** Part C then commits without: a `reads` range or element at
an offset in a function that code calls; a `reads` range at an offset beside a `pure` application or a
quantifier in a function's own contract; a quantifier or an application through a second pointer over
another pointer's range. Each needs a rejection with a diagnostic (new code, a new audit read), the six
programs and the workaround's test leave the set, and the Memory page loses `element_atom.c`. **(c)** another
emitted shape for those lines: a lowering change and a new proof.

**1a. Round C-f's finding F1, option (3) only (fail closed; the commit also waits on this finding's fix).** The
rule taken for question 543 (a `pure` function whose contract holds a quantifier is not applied to a pointer
at an offset) is built so that it also rejects an array or an element address under a written pointer cast
for a parameter the function's quantifier does not touch (`mu(a, (const int *)b, 3)` in a `check` or an
invariant), which the tree before this milestone verified; no test has the form; a pointer variable works.
The next session fixes it by accepting such arguments (option (2), the recommended default: the rule becomes
the base's own) or by moving the refusal into the encoder (option (1)); both are fail closed and the advisor's
to choose. **Yours only if you prefer option (3): keep the rejection and list the cast form in M8.**
*Recommended:* do not take (3).

**2. Question 529 (audit round C-a, finding 2). NOT "no soundness content": an annotation that C makes false is
reported verified; no code is affected.** An ordering in an annotation is a statement, "both point into one
object and are ordered", and "one object" is one BLOCK of the memory model. Two members of one structure are
two blocks, so `check(!(&s.x < &s.y))` (through pointer variables) verifies, although C says `&s.x < &s.y` is
true. Code is not affected: an ordering in code is a checked operation and is reported. *Recommended:* keep as
built for M4, list it in M8 with the record's wording corrected (done), and decide with M4.8's differential
set whether "one object" should become "one outermost object"; the il-analyst's cost paragraph is in its
report 8. *Alternative:* build the outermost-object meaning now (a change to every ordering statement's
Viper).

Follow recommendation.

**3. Question 506: does the session-length rule stand?** No soundness content. You lifted the twelve-hour cap.
The rule taken: decide only at split points; a part begun runs to its commit; the next part starts only if
the orchestrator's context has not compacted, or once with the state log re-read; never after a second
compaction. This session ran about seventeen hours on one part; the orchestrator's context compacted once. *Recommended:* keep the rule, and add "a part that has had three audit rounds is closed at the next
clean snapshot even if its commit is blocked" (this session's situation).

Follow recommendation, you can decide what your cap needs to be based on how you operate. Be able to explain why for example this session took 17 hours.

**4. The model bound of an object's length (question 528's alternative).** Fail closed today: a pointer
difference used other than as the direct operand of a comparison must fit its type, and cerastes can show
that only where a range bounds both pointers (`return q - p;` under an ordering alone is reported as
`overflow`). *Alternative:* state in the model that no object has more than `PTRDIFF_MAX` elements; it
changes every program's Viper (a flip of its own). *Recommended:* leave it; revisit with H1 (heap arrays),
where the allocation's size gives the bound.

Follow recommendation.

**5. Narrowings of record 0065 taken with the advisor, for your review** (each fail closed; §8's session 3
subsection has them in full): 536 (a quantifier's or application's argument offset is a constant); 541 (a
constants-only offset the checker cannot compute is rejected: **in C++20 no spelling of an enumerator is an
atom's offset any more; `p + (int)N` verified before the rule**); 543 (a `pure` function whose contract holds a
quantifier cannot be applied to a pointer at an offset: rejected after two internal-error findings in one
rule); 539 (`1 + p` accepted as such an argument though an atom's `k + p` is rejected).

**6. Question 501's text was wrong.** It said `ptr_arith_reject_pure_arg.c` kept other rows; the file has one
row. By your answer ("Retire with Part C") all four staging pins are removed with Part C.

**7. Older than this session, found by its audits, each fail closed; recommended home M4.8** (`plan.md`'s M4.8
row has them): (a) a `pure` function whose quantified clause has an unindexed read, applied to a bare
argument in a `check`: an internal error (round C-c's N1); (b) a call from code of a function whose `requires`
applies a quantified-clause callee to a pointer parameter that no written quantifier of that `requires`
subscripts, with an argument that is not a variable: an internal error ("the pointer a quantified read
subscripts is not a variable"); (c) a loop invariant with two `pure` applications over one local array does
not finish in 300 s, at offset zero too (N2), and a failing `check` over a `pure` function with a quantified
clause is as slow (one of this session's own tests hit the limit under load and was cut down).

**8. Older than this session, in the lint and the pages** (recommended: S9 for the first, the next docs commit
for the second): the zero-form amount rule accepts the liveness term of ANOTHER variable (48 mutants over the
old corpus; the lint agent's reading, not verified: only a false alarm can follow); the pages render `<=` and
`->` inside a plain code span as arrows (`i ⇐ n`, `p→q`) in older text (this session's new text avoids it);
the lint's application-guard rule refuses the Viper of a `pure` function with a quantified clause applied in
a loop invariant over a LOCAL array, which verifies (no test can have the form; S9's list).

**9. The cleanup: NOT done, and no script was written** (the session closed on a blocked commit; everything it
made may still be needed by the session that finishes Part C). When Part C is committed, these can go, each by
its exact path: in the worktree `.claude/worktrees/m4.5e2-s3`: `build/m4.5e2/lint/{m5,m6,m7,m8,m9,m10}`,
`build/m4.5e2/lint/{vir-il64,vir-il68,vir-il72,probe56k,prev-lint46,cur47a,cur47b}`, the directories `regen` and
`vir` under `build/m4.5e2/audit-C-{b,c,d,e,f}` (about 1.2 GB), `build/e2s*`; the scratchpad's `root`, `hits`,
`hits2`, `pr`; the worktrees `.claude/worktrees/m4.5e2-s3-local` (the local lane: it holds the local baseline
`build/e2s3-base/`, which the next session's proofs still read) and `.claude/worktrees/m4.5e2-audit`; the refs
`refs/tmp/e2-*40` and up. **The box** (`matt@clang4.cpp.al`) was down from about 23:18 to 07:45 UTC and was
rebooted; its containers are stopped (the six `cerastes-e1e2-*` and `cerastes-fullcheck-ubuntu-26.04` are
the project's; nothing was started); its lanes hold only this session's first snapshots. Every run of this
session after 23:18 was made on this workstation, by your two messages; slow-test times in this entry are
local times under load.

**Still open from earlier sessions, written out in full in the next subsection:** 453 and 454 (before Part H1), 462. Answered there: 499 ("This session, as Flips X2": NOT built yet: it follows Part C's commit), 501 ("Retire with Part C": done in the uncommitted tree), 460 ("Follow recommendation").

### Questions for the owner (after M4.5e2 session 2, 2026-12-03; 499, 501 and 460 are answered: see above)

You asked on 2026-12-02 that questions be written out in full with their options. Each below says first whether it is fail closed or unsound and which session needs the answer. **None is unsound.** Two are new from session 2 (499 and 501, first below); 501 is needed before Part C's tests are final (session 3), and 499 is needed by no session. Four are open from session 1 and are repeated as they were asked, with the session each is needed by moved one later (453 and 454: Part H1, now session 5; 460: Part D, now session 4; 462). Three items at the end are for your review only. Write an answer inline under the question, as before; a recommended default is marked and is what a session builds if no answer is written by the time it needs one.

#### 499 — the internal error that remains when a structure passed or returned BY VALUE holds an out-of-range structure pointer (fail closed; no session waits on it)

**What this is about.** Part X (session 2) built the explicit check you asked for in question 448: when a function passes a pointer to a structure to another function, or returns one, cerastes now checks at that line that the pointer points at a structure the function holds (or is null), and reports `permission` if it may not. Before, such a program stopped with an internal error (exit 3), which is never "verified" but is not a diagnostic either.

**What the audit found.** One route still ends in the internal error: the out-of-range pointer is not the argument itself but a MEMBER of a structure that is passed or returned by value, written in place:

```c
struct holder { struct point *q; int k; };
void takes(struct holder h);
void f(struct point *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n)) …
{
  takes((struct holder){&p[n], 0});      /* internal error, exit 3, in C and C++ */
}
struct holder g(struct point *p, int n) … { return (struct holder){&p[n], 0}; }   /* the same */
```

Through a local variable (`struct holder h = {&p[n], 0}; takes(h);`) there is no internal error (the store is reported, as before). **Nothing is reported as verified in any of these**: this is fail closed. No test, port or vlibc function has the shape.

**Why the session did not just fix it.** The fix is the same row for each structure-pointer member of a by-value structure argument and result. Written uniformly, it adds rows to the Viper of every existing program that passes or returns such a structure, and your pre-approval of Flips X covered "each structure-pointer argument" and "a return of a structure pointer", not members. A change to existing programs' Viper beyond a pre-approved flip is yours to approve.

**Options.**
1. **M4.8 takes it with the other internal errors (recommended default; this is what `plan.md` says now).** The Memory page keeps one sentence for this narrower form. Cost: none now; the internal error stays until M4.8.
2. **Session 3 builds it first, as a flip of its own ("Flips X2"), with its own commit.** About an hour: one lowering sub-step, the proof that the change is additions only, a re-run of every test whose Viper changes, a short audit read. It adds to a session that already holds all of Part C.
3. Leave it listed with no home. Not recommended: M4's acceptance asks for diagnostics in source terms.

Follow option 2. I think we are defering too much to M4.8.

#### 501 — four pins from session 1 that Part C will lift are not on the plan's pre-approved list (invariant 1; no soundness content; session 3 needs the answer before Part C's tests are final)

**What this is about.** A "pin" is a test that expects a rejection, so that the rejection cannot go away unnoticed. Session 1 wrote four "staging pins" for forms that had no pin at all, each with the comment "staging pin, retired by Part C": `tests/memory/negative/reject_contract_pointer_add.c` (`p + 1` in a contract), `reject_range_at_offset.c` and `reject_range_at_element_address.c` (`owns_range(p + 1, …)`, `owns_range(&p[1], …)`), and `ptr_arith_reject_pure_arg.c` (its row for `pick(p + 1, 0)` in a `check`). Part C makes exactly these forms work, so each must then lose its `expect: rejected` row. The plan's list of pre-approved expectation changes for Part C (section 11, "Flips C") names the older pins of these forms but not these four, because they were written after the plan. Invariant 1 says no `expect:` line is edited to make a test pass without your word.

**Options.**
1. **Retire them with Part C (recommended default):** each file is deleted when its form is built (the three whose rows are all lifted), and `ptr_arith_reject_pure_arg.c` loses that one row and keeps its others, exactly as the plan's Flips C treats the older pins; each lifted form gets a positive test with a failing twin. Session 1 retired its two staging pins for Part B the same way, by name in the plan.
2. Keep them rejected: not possible together with Part C; it would mean leaving those four forms unbuilt.

Follow recommendation.

#### 453 — the shape of `calloc`'s zero facts for the programs that work today (fail closed either way; Part H1, now session 5)

**What it is about.** When a program calls `calloc`, cerastes gives the new block a fact that every value in it is
zero. Today it writes that fact as one line per value ("cell 0 is zero, cell 1 is zero, …"), and because each line
costs Silicon work, it caps it at 24 values: `calloc` of a structure holding more than 24 values (for example a
structure with a 100-element array member) is rejected today (question 354; `struct_array_heap_calloc_over_cap.c`).

**What M4.5e2 builds regardless of your answer.** Heap arrays (`calloc(n, sizeof(int))` with any `n`) and
structures above the cap get a single *quantified* zero line instead: "for every slot k from 0 to n, the value is
zero". So after M4.5e2, `calloc` can represent more than 24 values in every case you can write. Your answer
("if the alternative is that path, take it") was conditional on that, and the condition is already met by the
default.

**The actual choice** is only about the `calloc` calls that work today (one scalar, or a structure of at most 24
values):
1. **Keep their one-line-per-value form** (the planner's default). Their emitted Viper does not change; the lint
   pins two shapes (per-value and quantified).
2. **Use the quantified line for every `calloc`.** One shape everywhere (simpler code and lint), but the Viper of
   every existing `calloc` program changes: a flip of its own (its own commit, every affected test re-run, any
   changed outcome back to you). Quantified permissions are the harder case for Silicon's default algorithm (see
   454), so small structures may get slower.
3. **Decide by measurement (recommended):** spike S53 (c), which already runs before H1, also times both shapes on
   the existing `calloc` tests; take (2) if no test is more than 10% slower with it, otherwise (1). The result and
   the choice are reported to you; a flip under (2) is its own commit as above.

Follow recommendation

#### 454 — one form of `free` for every heap program, or only where a type is allocated as an array (fail closed either way; Part H1, now session 5)

**What it is about.** Today every heap block holds exactly one object, so `free(p)` checks and gives up exactly one
cell, written as plain (unquantified) permission rows. Once `malloc(n * sizeof(T))` exists, `free(p)` must check
and give up all `n` cells of the block, which needs *quantified* rows ("for every slot k below the block's
length …"), and a one-object block is just the case `n == 1`.

**The two forms.**
1. **Per type (the planner's default).** Only a type that the translation unit allocates as an array somewhere
   (a counted `malloc`/`calloc`, a `realloc`, an aligned allocation, or a counted `owns_block`) gets the quantified
   `free` rows and quantified loop places; every other heap program keeps its Viper byte for byte.
2. **Uniform.** Every heap program uses the quantified form for every type; the Viper of every existing heap
   program changes (a flip of its own: own commit, every affected test re-run, any changed outcome back to you).
   One shape: less code in the lowering and the lint.

**What the paper says** (Eilers, Schwerhoff, Müller, "Verification Algorithms for Automated Separation Logic
Verifiers", CAV 2024; read from the PDF you linked). It compares five verification algorithms implemented in
Viper. Silicon's default (symbolic execution over a partial heap, "SE-PS") "shows the best completeness and
performance" overall. Two findings bear on this choice: "the heavy use of heap-dependent functions framed by
quantified resources is problematic for partial heap algorithms" (Silicon's default was incomplete on 15 of 16
examples of that group), and for programs with "comparably few quantifiers, no quantified resources … SE-PS
performs the best in terms of both completeness and performance". Quantified permissions such as `forall k ::
acc(loc(b, k).v_int)` are exactly those "quantified resources". The paper also recommends running a *portfolio*
of algorithms (for example Silicon and Viper's other back end, Carbon) in parallel; that is a much larger change
(a second back end and its pins) and is not proposed here.

**What the paper does and does not settle.** Its negative finding is about heap-dependent *functions framed by*
quantified permissions, on an older Viper (23.07) and Z3 (4.8.7); cerastes pins Z3 4.16.0 and a newer Silicon, and
the `free` rows in question are not functions. So the paper suggests form (1) would be the faster, but it cannot
stand in for a measurement on cerastes' own Viper. Your answer asks for the most efficient encoding even at the cost
of rework.

**Options.**
1. Per type, as the default (expected to be the faster by the paper).
2. Uniform, accepting the flip.
3. **Decide by measurement (recommended):** spike S53 (a), before H1, times both forms on the existing heap tests
   and on new heap-array programs; the faster form is built (if that is (2), the flip is its own commit as above),
   and the numbers are reported to you. A portfolio of back ends is recorded as an M8/M9 entry for you to schedule,
   not built.

Follow recommendation

#### 462 — pulling the sorting ports into M4.5e2 (no soundness content)

**What it is about.** You asked to pull sorting into M4.5e2 if it can be done by the end of the milestone. The
plan has one sort in M4.5e2 (an array insertion sort written for cerastes, Part D) and lists VeriFast's
`examples/quicksort.c` and `examples/mergesort_and_binarysearch.c` as candidates for M4.8's comparison with
VeriFast.

**What those VeriFast examples prove, and what they need** (read in `~/Documents/verifast` at `0fb63506`): both
prove that the result is sorted AND that it is a permutation of the input, using ghost lists (`list<int>`), multiset
counting (`count_eq`, `mplus`) and about twenty lemmas; `quicksort.c`'s `partition` returns its range split into
three parts of one array (`a[lo..result]`, `a[result]`, `a[result + 1..hi + 1]`). In cerastes terms that needs
ghost sequences and lemmas (M4.5f3) and two or more range atoms on one parameter (M4.8, your answer to question
466). Neither is in M4.5e2.

**What M4.5e2 can do by its end (a sketch, not yet tried):** sorts that prove *sortedness* (and, for quicksort, that every element stays
within the bounds it started in, which is what the recursion needs without a permutation proof), written for
cerastes with `cerastes_forall`, ranges based at an offset (`owns_range(a + lo, n)`, Part C) and, for merge sort,
a temporary array on the heap (Part H1).

**Options.**
1. **(Recommended)** M4.5e2's close adds a sortedness-only quicksort and merge sort written for cerastes (tests,
   each with a wrong twin), beside the insertion sort; the full VeriFast ports with the permutation proof stay in
   M4.8's comparison set, after M4.5f3.
2. As planned: the insertion sort only in M4.5e2; both ports in M4.8.
3. Pull the split of one range into several (question 466's M4.8 deferral) into M4.5e2 too, so `partition`'s
   contract reads like VeriFast's; about one more session, and the permutation proof still waits for M4.5f3.

Follow recommendation

#### 460 — the fact a "walking pointer" needs in a loop, and whether existing loops change (fail closed either way; Part D, now session 4)

**What it is about.** A common C loop walks a pointer instead of an index:

```c
void zero(int *a, int n)            // requires owns_range(a, n)
{
    int *q = a;
    // invariant: a <= q && q <= a + n
    while (q < a + n) { *q = 0; q++; }
}
```

To verify `*q = 0`, Silicon must find the permission for the cell `q` points to among the loop's permissions,
which are held as "every slot k of `a`'s block from `a` to `a + n`". Spike S51 (c) (this session, files
`tests/viper-smoke/memory/s51_c_*.vpr`) measured what that takes. Silicon needs two facts about `q`: (1) `q` is a
well-formed pointer, that is `q` *is* the slot `loc(block_of(q), offset_of(q))` of its block (in the model every
pointer value is such a slot or null, but Silicon does not know that about an arbitrary `Ref` unless told), and
(2) `q` is in `a`'s block within `[a, a + n)`. The user's invariant `a <= q && q <= a + n` together with the loop
condition gives (2). Nothing in the program gives (1).

**What gives fact (1).** Two places verified the loop in S51 (c), each in about 8 seconds:
- an **automatic loop invariant** `WF(q)` (the well-formedness fact) that cerastes adds for a pointer the loop
  assigns; or
- making a pointer ordering in an annotation (`a <= q`) also *mean* "both are well-formed slots" (record 0065
  item 7 would then say so).
Without either, `*q` is reported (`permission`) although the program is correct: a false alarm, never a wrong
"verified".

**Where cerastes stands today.** Heap programs already get an automatic `WF` invariant for every pointer a loop
assigns (record 0047 item 10); programs without heap blocks get none, because until now no loop could move a
pointer inside an array (there was no `q++` or `q = q + 1`). Existing loops that assign pointers (for example
`q = p` or `q = &x`) verify today without it.

**The choice.**
1. **(Recommended)** Add the automatic `WF(q)` invariant only for a pointer that the loop assigns with the new
   forms (`q++`, `q += i`, `q = q + 1`, `q = &q[1]`, ...). No existing program's Viper changes. Two kinds of loop
   then differ in what they carry (heap loops: every assigned pointer; other loops: only stepped ones), which the
   lint and the record have to state.
2. **Add it for every pointer every loop assigns, in every program.** One rule, simpler to state and audit, but
   the Viper of every existing program with such a loop changes (a flip of its own: own commit, every affected
   test re-run, any changed outcome back to you), and each such loop carries one more invariant (a small cost per
   loop). The planner had sent this to M4.8.
3. **Put the fact in the meaning of an ordering in annotations** (`a <= q` also says both are well-formed). No
   automatic invariant at all. A loop whose invariant places `q` by an equality with an arithmetic term (`q == a +
   i`) gets the fact anyway, from the model's axiom that a slot's block and offset name it (`loc_inv`, record 0028
   item 2); a loop that places `q` only by a difference (`q - a == i`) would need the difference's meaning to say
   it too. The cost: the meaning of an ordering in annotations grows, and every annotation ordering carries it.

Fail closed either way: each option only decides which correct loops verify without help from the user, and
none can make a wrong program verify (the `WF` fact is true of every pointer the encoder forms).

**A related fact from session 2** (audit round X, probes `x24` and `x25` in `internal/pending/m4.5e2/s2/audit-X/`;
not measured against the three options): today a pointer to `int` that a loop assigns and that is then passed to
a function, or returned, in a correct program, is reported with a false `lifetime` error followed by an internal
error (exit 3). It is fail closed and older than M4.5e2. An automatic `WF` fact for loop-assigned pointers
(options 1 and 2) is the kind of fact the callee's check then needs; Part D measures whether the option taken
removes it.

Follow recommendation

#### 497 — for your review: where a line now carries two reports (fail closed; no decision is waiting)

You chose "Uniform" for question 448: the new check is written at every call that passes a structure pointer. Where the callee ALSO asks for what the pointer points to (`requires(cerastes_owns(*q))`, `cerastes_live(q)`, a range; or the callee is `free`), a pointer that may be out of range was already reported at that line by the callee's own requirement ("calls `own`, which needs to own `*q`, without owning it"). It is now reported twice at that line: first the new check ("passes `&p[n]`, which may point outside the structures this function holds"), then the callee's requirement as before. Both reports are true and the program fails either way; before there was one. No existing test has the shape (all 425 changed tests were re-run with unchanged outcomes); two new tests pin it, and the Memory page says so. Where the older report at that line had the same category, its text can change to the new check's (the audit saw this in one probe, a callee that takes a range of count 0; among the existing tests no printed message changed: all 216 must-fail tests whose Viper the flip changed were run once more and their output compared).

**Options.** (1) Keep as built (recommended; the advisor settled it so, as the placement the plan gives). (2) Write no new check where the callee's own unguarded requirement already asserts the same thing for that parameter. This narrows "Uniform", needs an argument of its own for requirements under a condition and for `free`, and changes which programs' Viper Flips X touched (a new proof and re-run). Say if you want (2); otherwise (1) stands.

Follow recommendation

#### 498 — for your review: the one `expect:` correction of session 2 (invariant 1; no decision is waiting)

`tests/memory/negative/range_struct_past_end_live.c` is new in session 2. It was registered before its first run with one row, `error permission` at its call line; the run printed two errors at that line (question 497's shape: the new check, and the callee's own `cerastes_live` requirement), and the file now registers both (`// expect: error permission @ L26` twice; the second row moved the call from line 25 to 26). The standing answer 160 lets a new test's row be corrected after its first run "when it fails for its designed reason at another line or a neighbouring category"; a second row at the same line is a count, which that wording does not name, so the advisor settled it (question 498) and it is listed here. It adds a report on a wrong program and weakens nothing. No `expect:` line of a test committed before session 2 changed.

#### 455 — for your review: what a stepped owner reports, against your "Keep" (fail closed either way; no decision is waiting)

Question 455 said that an owner never holds an interior pointer, and that a store of `p + 1` into an owning pointer and a step of one (`p++`) are reported as `permission`. You answered "Keep". **As built, the category differs for most owners.** For an owning local, a cell, a global and a local structure's member, the first row to fail at the step is the owner's *ending* row, `leak`, because the block the owner held is lost by the step. That row comes before the value row, so the program gets one report, at the step's line. For an owning member reached through a pointer (`p->q++`) there is no ending row, and the report is the value row, `permission`. Either way the wrong program is reported at the line of the step; only the category's name differs from what 455 said (record 0065 item 6). **Options:** (1) keep as built (recommended: the report names the real loss, a block nobody owns); (2) make every stepped owner report `permission` first, which needs the order of the owner rows the lowering writes at an assignment changed, and so, likely, the Viper of existing owner programs (to be measured; a flip of its own commit).

#### 485 — for your review: why an owner moved through an alias cannot hide a leak in a loop (fail closed: no missed leak was found; no decision is waiting; it matters again in Part H1, now session 5)

**What it is about.** An owning pointer (`owning` on a local, a global or a structure member) must hold the start of its block or null; cerastes checks that with a *value row* where an owner is assigned. Part B lets a program step a pointer (`q++`), so an owner can now be moved into the inside of its block. Stepped by its own name, the owner is reported at the step (`leak` or `permission`). Stepped through another pointer to it (`int **pp = &s.q; (*pp)++;`, and the older `*pp = &(*pp)[1]`), an owning member or global reaches no value row at that line (audit round B, finding 3); in straight-line code the next use of the owner reports it (a hand-back, `free`, the end of the scope or of `main`).

**The doubt.** Loops carry what an owner holds with *exemption terms* that leave out the offset (record 0059 item 10), and the records justified them by "every owner update passes a value row", which the alias route shows is false. If a loop could then carry an interior pointer out unseen, a leak could verify: unsound.

**What was found.** Short read B2 probed exactly that (177 verify runs, both modes: owners as globals and as members reached through a pointer, alias stores and steps, loops that touch memory, with and without `free`, a fresh `malloc` on every iteration with and without freeing the old block). **Every wrong program was reported.** The reason is another one: each exemption term only carries a permission token that the loop invariant already holds (it neither creates nor drops one), and every exit row carries `offset_of == 0`, so an interior pointer in an owner is caught where the block would leave. The advisor settled it (question 485): both records restate the argument, the probe's programs are pinned as tests (`tests/memory/ptr_step_*alias_loop*.c`, `ptr_step_owner_alias*.c`, `ptr_step_main_null_loop*.c`), and it is a trap for Part H1, where an owner first holds a block of n slots.

**Options.**
1. **Keep as built (recommended).** The argument holds and the pins guard it; the alias route is reported at the owner's next use rather than at the store.
2. **Add value rows at alias stores into owning members and globals now,** so the store itself is reported. This changes the Viper of existing programs that store through an alias into an owner (your approval; a flip of its own commit, every affected test re-run). It is listed in M4.8's row today.

Keep as built
