# Plan: M4.5e1e2, what is left — the type witness, the rest of three dimensions, a matrix of structures, Part F (record 0064)

> **AMENDED on 2026-12-01 by the re-plan of M4 (`.claude/plans/m4-replan-order-and-homes.md`; the owner's
> answers are `internal/handoff.md` §8, question 420). Read this block first; where the text below differs
> from it, this block holds.**
>
> - **One session runs from this plan: Step 0 (section 6), Part W (section 8) with audit round LW and
>   Commit 1, then the close-out (section 9).** Its first message is `M4.5e1e2, Part W
>   (.claude/plans/m4-5e1e2f-arrays-of-structures.md)`. It is the last session under the name M4.5e1e2.
> - **Parts G and M are not built from this plan.** The owner moved them to the row M4.5e4 of `plan.md`
>   (after the critical path, before M4.8). **Part F is not built from this plan either:** it is the row
>   M4.5e3. Neither is cut; M4.8 needs both. Each gets a planning of its own, which re-surveys the tree:
>   the text on them below (sections 5.2 to 5.4, 7, 8, 10, 11 and 12, and the probe and spike tables P85,
>   S49 and S50) is the material those plannings start from, not instructions for this plan's session.
>   No part of it is to be built, probed, measured, flipped or written into record 0064 by that session.
> - **What changes for the Part W session,** each marked in place below with "the amendment of 2026-12-01":
>   the records to read; Step 0's items 3 and 6; what the il-analyst does after sub-step W3; the order, the
>   split points and the close-out of section 9; the test cap, the Flips and the pages that apply; the
>   acceptance's last item; the briefings' common block. Questions the advisor settles are numbered from
>   **429** (420 to 428 are the re-plan's).
> - **What does not change:** the ensemble (section 2), the method (section 3), the box rule and the test
>   budget for Step 0 and Part W (section 4), section 5.1, the witness's design in section 7, Part W's row,
>   its proof and audit round LW in section 8, Flips W, the stop rules of section 13, and 357's boundary
>   (no amount, guard or kept-flag rule of the lint is loosened).
> - **At the close:** `plan.md`'s Done row for M4.5e1e2; record 0064 accepted for the items built; the
>   handoff says that a planning session for M4.5e2 is next (`plan.md`, "The order of what is left").

**Written on 2026-12-01 at a session that only planned** (the owner, 2026-11-30: "a short planning session is
what is needed to move forward correctly"), after the fourth session of M4.5e1e2's continuation, **and
approved by the owner that day** (this file: `.claude/plans/m4-5e1e2f-arrays-of-structures.md`). **It replaces
`.claude/plans/m4-5e1e2b-arrays-of-structures.md` for everything not yet built**; that plan stays as the history
of Parts R to E. **Record 0064 is the rule text**: this plan cites its items and carries what changes in them
(section 7). It was written as one plan for several sessions under the twelve-hour rule (question 310), five
expected; **since the amendment of 2026-12-01 one session runs from it, Part W** (the block above; section 9).

**Written for this ensemble** (the owner, 2026-12-01): an **Opus orchestrator at `xhigh`**, the main session,
started with `claude --agent orchestrator --model opus --effort xhigh` (the flags are needed: a saved effort
level wins over the agent file's, and the owner's saved default model is Fable since 2026-12-01; whether the
file's `model:` wins over a saved default was not verified); **four Sonnet agents** (`edg-backend`,
`il-analyst`, `test-mutator`, and a **lint-owner**: a second `test-mutator` instance that holds the lint; the
owner, question 407); the **Opus `soundness-auditor` at `xhigh`**; the advisor. Section 2 assigns every task
and section 14 holds each agent's briefing, ready to send.

**What the orchestrator reads before acting:** this plan, all of it; the entry "M4.5e1e2, the continuation's
fourth session" of `internal/status.md`; `internal/handoff.md` §1, §2 and the rules of §4, §6 and §8; **record
0064 items 1 to 5 and 17** (since the amendment of 2026-12-01: items 7, 9, 10, 13 and 14 and the records 0061, 0062,
0043 and 0044 belong to Parts G, M and F and are read by the plannings of M4.5e4 and M4.5e3, not by this
plan's session). **Execution starts at section 6** (Step 0). The first
message of the session names this file: `M4.5e1e2, Part W
(.claude/plans/m4-5e1e2f-arrays-of-structures.md)` (since the amendment of 2026-12-01; no later session runs from this plan).

Branch `m4.5e1e2f-arrays-of-structures`, worktree `.claude/worktrees/m4.5e1e2f` (the planning commit creates
both from local `main`), `build/m4.5e1e2f/`, the box lanes `~/cerastes-e1e2/{base,il,edg,work,lint,audit}`
(the earlier sessions' five, reused, and a sixth, `lint`), snapshot refs `refs/tmp/e1e2f-*`, record
`internal/decisions/0064-arrays-of-structures-and-arrays-of-arrays.md` (no new record), probe **P85**, spikes
**S49** and **S50**, self-test cases in `src/viper/selftest_cases39.inc` with the prefixes `e1e2w_`,
`e1e2g1_`, `e1e2g2_`, `e1e2g3_`, `e1e2m_` and `e1e2q_` (`e1e2f_` is taken by the fourth session's cases),
questions from **429** (407 to 419 are this planning's, section 15; 420 to 428 are the re-plan's of
2026-12-01, `internal/handoff.md` §8). Since the amendment of 2026-12-01 probe P85, spikes S49 and S50 and the self-test
prefixes other than `e1e2w_` are not used by this plan's session.

## 1. Context

**Where things stand** (the tree at `2e622c8f`, local `main`; `origin/main` is still `58a6ca88`: the fourth
session's branch is pushed as `origin/m4.5e1e2e-arrays-of-structures` and not yet merged there; the full check
passed at `8bcf06d7`, and the commits after it touch only `internal/`, `plan.md` and `.claude/`).
- **Built:** record 0064's Parts A to E through two dimensions in every storage; three dimensions for automatic
  locals of both shapes (`T c[N][R][C]`; `struct W { …; T m[R][C]; … } v[N]`) and for a parameter that takes
  matrices; the lint step.
- **Not built, each rejected with a diagnostic and a pin:** three dimensions under a range over structures, in
  static storage and as members; a matrix of structures; quantifiers and `pure` applications over structure
  members, member arrays and contract-position global arrays (Part F).
- **Nothing unsound is known.** The lint's type-keyed table cannot tell which structure type a global's group
  or a pointer formal has (question 405; lint only).

**Owner decisions.**
- **In the message that asked for this plan (2026-12-01):** "I concur with each of the answers from last
  session" (402 to 406, 396, 397, and the third session's 374, 377, 381 to 384, 391, 393, 394 stand as taken);
  the order "three dimensions in static storage, as members and under a range over structures; a matrix of
  structures; Part F"; the orchestrator and the auditor are Opus at `xhigh`; **the box rule** (section 4).
- **At this planning, in the question dialog** (logged in handoff §8 as 407 to 413):
  - **407** the team: **"Add a lint holder"**: four Sonnet agents may be alive at once.
  - **408** question 357's amount: **"Admit, audited"**, in the lint session of 409, not in this plan.
  - **409** the lint tightening the owner concurred with (the three guard and amount weaknesses, the
    regrouping weakness at `alloc_struct_*` and `copy_arr_*`): **"Own short session, after"** M4.5e1e2.
  - **410** question 396, whole structure values at three dimensions: **"Leave rejected; M4.5e2"**; a
    long-tier test for the copy through a pointer is added here (Part G1).
  - **411** a matrix of structures: **"Every storage"** (automatic local; row parameter with ranges over rows
    and contract reads; global and `static` local; member), the element a structure of scalar leaves.
  - **412** Part F: **"Neither: item 14 as written"** (no member array of structures as the argument, no row
    of a matrix as the argument).
  - **413** the type witness: **"Approve, as this plan's first part"**: existing programs' `.vpr` text changes
    by a head-line comment, proved to be that and nothing else (Flips W).
- **Standing:** 310 (the twelve-hour rule; nothing is cut to hold a session short), 69 (no EDG work), 160 (a new
  test's expect line may be corrected after its first run, each listed in status), 176 (the owner handles CI),
  193 (session tools are committed), 277, 285 and 299 (slow tests: `tests/long/` with a short twin), 357's
  boundary (no amount, guard or kept-flag rule of the lint is loosened in this plan), 404 (a staging pin whose
  rows are all lifted is deleted); `check.sh` once per session, at its end, on the box; every test run on the
  box; no test runs while a fix is queued; no Claude trailer; commits stay local.

**Scope, in this order** (record items in brackets). **Since the amendment of 2026-12-01 only Part W is this plan's:
Parts G and M are M4.5e4's and Part F is M4.5e3's (`plan.md`). Their entries stand below as written, for
those plannings.**
- **Part W — the type witness** [17]: the lowering names the structure type of every structure-pointer formal
  and result and of every structure global on the head line of the method; the lint reads each row group
  under its own type's table; the lint's mutation battery becomes a committed tool.
- **Part G — the rest of three dimensions** [13]: **G1** a range over structures with a matrix member
  (`struct W *p`, `owns_range(p, n)`, `p[e].m[j][l]`); **G2** both shapes as a global and a `static` local;
  **G3** both shapes as a member of a structure.
- **Part M — a matrix of structures** [13, 2, 3]: **M1** automatic locals (after probe P85 and spike S49);
  **M2** the row parameter `struct P a[][C]` with ranges over rows; **M3** static storage and members.
- **Part F — quantifiers and `pure` applications** [14]: **F1** members of the indexed element under the
  binder, in two slices (after spike S50): **F1a** in contracts, **F1b** in loop invariants and checks;
  **F2** an array member of scalars as the pointer argument; **F3** a named global array in a contract.
- **The pages** with each part; the tutorial's "Arrays in aggregates" extended by Part M and "Arrays and
  quantifiers" by Part F (record 0049 item 4).
- **Not here, each rejected and pinned, its message naming the session:** whole structure values at three
  dimensions (410: M4.5e2); a range atom under a guard at three dimensions unless G1's measurement admits it
  (397; section 8); an array compound literal of arrays at any depth (`(int[2][3]){…}` has no model at two
  dimensions either; question 414: M8, its stale text "M4.5e1e2c Part E" re-pointed); an element of a matrix
  of structures with an array member (`m[i][j].a[k]`), `struct P c[2][2][2]`, a structure value that holds a
  matrix of structures (M4.5e2); under a binder: a second index, a row or a member array of structures as the
  argument, a memory-reading argument (M4.5e2), a `pure` function that reads a structure (M4.5f1); the lint
  tightening and question 357's admission (the lint session, 409); questions 377, 381 to 384, 346, 345, 365,
  393 and 394 as they stand.

**Size** (`src/` and `include/` insertions without the VIR self-test cases; the lint beside it). Calibrated on
what landed: the fourth session's two slices came to 1,271 `src/` lines and 687 of lint in ten hours; Parts
C1, C2 and D landed at 1.3 to 1.9 times their upper estimates; the fresh survey sizes Part F at more than
twice the old plan's figure.

| Part | Content | `src/` | lint (without its self-test) |
|---|---|---|---|
| W | the witness; the battery as a tool | 80–200 | 400–800, and 500–900 of tools |
| G1 | a range over structures with a matrix member | 400–750 | 150–350 |
| G2 | static storage, both shapes | 450–850 | 200–400 |
| G3 | members, both shapes | 450–850 | 200–400 |
| M | a matrix of structures, every storage | 900–1,600 | 400–800 |
| F | quantifiers and applications | 1,550–2,600 | 500–900 |

**3,800 to 6,850 `src/` lines and 1,850 to 3,650 of lint. Five sessions are expected** (W and G1; G2 and G3;
M1 and M2; M3 and F1a; F1b, F2 and F3), four if the slices land low, six if high; section 9 has the rule that
decides at each commit. **Since the amendment of 2026-12-01: one session, Part W (80–200 `src/` lines; 400–800 of lint
and 500–900 of tools).**

## 2. The ensemble

| Role (model) | Owns | Never touches |
|---|---|---|
| **Orchestrator** (Opus, `xhigh`; the main session) | Step 0's first item; record 0064's amendments, written before each part's code from section 7; the verdict on each joined proof; the user pages in `doc/` and the tutorial sections; status, handoff, `plan.md`; every commit (the joined tree exactly, `git commit-tree`); briefing (section 14), resuming and replacing the agents; `build/m4.5e1e2f/orchestrator-state.md` (kept current, every time from `date -u`) | `src/`, `tests/`, `scripts/` (their owners make every change there, the small ones too) |
| **edg-backend** (Sonnet) | `src/backend/**`, `src/driver/**`; the build system, `scripts/box_lane.sh`, `scripts/check.sh`; the box lanes, their job counts and the baseline; **every composed snapshot, end-to-end probe and joined proof**, with `scripts/regen_vpr.py` and `scripts/vprdiff.py`; `internal/encoding.md`, the developer guide's paragraphs | `tests/`, `scripts/lint_*`, `src/vir`, `src/viper` |
| **il-analyst** (Sonnet; a chain of instances, section 3) | `src/vir/**`, `src/viper/**` (with `emit.cpp`, `lowered.*`, `selftest.cpp`, `selftest_cases39.inc`); P85, S49 and S50 under `build/m4.5e1e2f/{p85,s49,s50}/` and their paragraphs in the chapter `## M4.5e1e2` of `internal/il-inventory.md` | `src/backend`, `tests/`, `scripts/` |
| **test-mutator** (Sonnet) | `tests/**` (tests, twins, pins, exactly the Flips of section 11), `tests/mutants-equivalent.txt`, compiler measurements, `scripts/run_tests.py`, `scripts/rejections.py` and their self-tests, the example files under `doc/modules/ROOT/examples/` | `src/`, `scripts/lint_*`, `scripts/testdata/` |
| **lint-owner** (Sonnet; spawned as `test-mutator`, named `lint-owner`) | `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/testdata/**`, the new `scripts/lint_mutate.py` and `scripts/lintcmp.py` with their self-tests; every lint measurement and mutation battery | `src/`, `tests/`, the other scripts |
| **soundness-auditor** (Opus, `xhigh`, read-only) | the rounds of section 8, each on a composed snapshot in `.claude/worktrees/m4.5e1e2f-audit` and the box's `audit` lane, each before its part's commit; **a fresh instance per round**, briefed with the earlier reports | everything (never edits) |
| **Advisor** | every question first (section 13), and the checkpoints below | — |

- **At most four Sonnet agents alive at once:** edg-backend, the current il-analyst, the test-mutator, the
  lint-owner. Adding a role or a fifth agent is the owner's.
- **Every role is a chain of instances.** Each agent keeps `build/m4.5e1e2f/<role>-state.md` current (what is
  done, what is in progress, the files it holds, the exact next step). A fresh instance starts from that file,
  this plan, record 0064 and the last snapshot. **Replacement is by numbers, not by judgement:** an il-analyst
  at the first sub-step boundary after 400,000 tokens (the notification's count) and at every part's end; the
  other roles at 450,000 tokens or at a part's end, whichever comes first; never in the middle of a sub-step
  or of a run it started (wait for it, or stop the run and say so in the state log).
- **The advisor** is the `advisor` tool. **Each call forwards the whole transcript, so calls are batched:** the
  orchestrator collects open questions and asks once, unless a question blocks every agent. Checkpoints: (1)
  the record's amendments of a part, with P85's, S49's or S50's outcomes mapped to their tables, only when a
  row lands outside its first branch; (2) questions (section 13); (3) each split point; (4) any cut; (5)
  before the box check. The status entry says how many calls were made.
- **File holders.** `lower.cpp`, `check.cpp`, `vir.*`, `lowered.*`, `emit.cpp` and the self-test files have one
  holder: the current il-analyst. `scripts/lint_viper.py` has one holder: the lint-owner. An agent that needs
  a change in another's file asks the orchestrator, who passes it on. **The il-analyst that starts from an
  audit round's snapshot applies that round's fixes to its files.**
- **Work ahead.** While the il-analyst builds a slice, edg-backend builds the next slice's encoder half on a
  snapshot ref of its own (`check.cpp` still refuses the construct, so nothing is accepted early), and the
  test-mutator writes the next slice's tests from the record, registering every `expect:` row before any run.
- **Every agent:** reads `CLAUDE.md`, the plan sections its briefing names, the record items named and the
  files it is assigned; edits only its own files; sends any question to the orchestrator and goes on with what
  the question does not block; writes each report to `build/m4.5e1e2f/<role>-report-<n>.md` as well as
  returning it (the auditor cannot write: the orchestrator saves each audit report to
  `build/m4.5e1e2f/auditor-report-<round>.md` **and copies the auditor's probe files into
  `build/m4.5e1e2f/audit-<round>/` the moment the report arrives**); runs no test that section 4 does not
  list; follows the box rule; writes tool code in the owner's style (`scripts/format.sh` over its own files
  only); adds no Claude attribution to anything.
- **At each session's close** `build/m4.5e1e2f/` (reports, briefings as sent, state files, the state log) is
  committed under `internal/pending/m4.5e1e2f/` (the third session's was lost with its worktree).

## 3. The method (what worked in the third and fourth sessions; follow it, do not improvise another)

1. **The lowering is built in proved sub-steps of 15 to 45 minutes.** Each ends in a snapshot ref
   `refs/tmp/e1e2f-il<nn>` and a row in the state file's snapshot table with **five conditions run**: (a) the
   Mac compile through the lock and the format check on the il-analyst's own files; (b) the VIR self-test
   with 0 problems and its two counts; (c) the sub-step's new cases through `scripts/run_tests.py
   --expect-passed <n>` in lane `il`, over a directory that holds exactly those cases; (d) every older
   self-test output byte-identical to the previous snapshot's (or the differences listed by name with the
   reason); (e) one mutation of the new code that makes a named new case fail. A sub-step that cannot show
   all five is not a snapshot.
2. **Silent sites first.** The first sub-step of every slice makes each site of that slice's "traps" list
   (section 5) either built or loud (an internal error with a case that reaches it, or a `check.cpp` refusal
   with a case), **before any gate or refusal upstream is lifted**. Then the question-392 family is probed in
   every slice: the array as the FIRST member; two atoms of each kind over two pointers; a call with two
   `reads` atoms; an unatomed pointer to the cell's type beside the object; a pointer member in the structure.
3. **The encoder's half** is re-read against the record position by position and proved neutral with its
   gate closed (`rejections.py --base`), on a snapshot ref `refs/tmp/e1e2f-edg<nn>`.
4. **An end-to-end probe before the tests are final.** As soon as a slice's lowering snapshot and the
   encoder's half exist, edg-backend composes them (a tree built from the two refs, `git commit-tree`) in lane
   `edg`, opens the gate there and runs six to ten single-file C programs of the slice through the real
   encoder (`build/cerastes verify <file> --keep-vpr`). Their outcomes go to the test-mutator and their
   emitted `.vpr` to the lint-owner. **The self-test's text does not predict the C-level text**: both are
   real text for the lint.
5. **The lint is measured as each lowering snapshot lands**, not at the end: the lint-owner runs the lint over
   that snapshot's self-test output and over the end-to-end probes' Viper, and writes each rule from real
   emitted text. Every rule's proof is: a refusing twin on real text in `scripts/test_lint_viper.py`; **the
   set difference of the lint's problem lines** against the previous lint over the whole regeneration, the
   self-test output and the kept audit corpora (`scripts/lintcmp.py`: no real file newly refused, nothing
   newly clean but the rule's own shapes); and **the mutation battery over the trusted methods and the row
   groups the rule reads** (`scripts/lint_mutate.py`: no mutant clean that the previous lint refused, and the
   rule's own mutants refused). A rule proved only "clean on everything we have" is not proved.
6. **Tests.** A test's `expect:` rows are registered before any run. Every must-fail twin is shown to verify
   with the right value before it is counted (question 388). One function per expected error (Silicon stops
   a path at its first failing row). Cost shapes the tests (record item 13, "Costs measured"): `[2][2][2]`
   cubes, zero-filled arrays, one initialized object per function, two-leaf structures, at most two arrays of
   aggregates per function.
7. **A joined proof per slice** (edg-backend, lane `work`, on a composed snapshot `refs/tmp/e1e2f-j<n>`, a
   fresh name each time, `git status --short` empty in the lane first): the build; `regen_vpr.py` and
   `vprdiff.py` against the baseline (**no existing program's `.vpr` or `.map` differs or is missing**, but
   for Flips W at Part W); the VIR self-test's output against the baseline's; `rejections.py --base` (only
   section 11's rows differ); the lint over both outputs with its self-test (the lint-owner). Then, builds
   held, the test-mutator runs the slice's new tests once, timed.
8. **An audit round per slice, and lint rounds** (section 8), each on a composed snapshot. One auditor reads
   about 500 lines of lowering diff with the encoder's and the checker's diff in full; a slice whose
   lowering diff passes 700 lines gets two rounds, cut at a proved sub-step. Blocking fixes are re-read by
   the next round or by a short read of the fix's diff. **No lint change ends a session unread:** a lint
   round that covers every change to `scripts/lint_viper.py` since the previous lint round comes before each
   session's LAST commit (so a session that closes after G1 runs a lint round on W's and G1's lint, not
   only round LW; since the amendment of 2026-12-01 the session closes after Part W, and round LW is that round: every
   change to the lint after round LW's snapshot is read again before Commit 1). A commit earlier in a session whose lint rules no round has read yet says so in its
   message and in the status entry ("lint of this commit read by round <name> at <commit>"): question 403's
   hole sat in exactly such a commit.
9. **The commit is the joined tree exactly:** the tree of the final snapshot ref, whatever the worktree
   holds by then.

## 4. The box rule and the test budget

**The box rule** (the owner, 2026-12-01: "for any testing the rest of the week on the ssh clang4 machine you
need to keep it to -j24 or you may also use all resources between the hours of 1600-2400 US eastern time").
- **The window** is 21:00 to 05:00 UTC (16:00 to 24:00 US Eastern, UTC−5; 22:00 to 06:00 on the box's own
  clock). **Outside it the sum of the job counts of everything this session runs on the box is at most 24**
  (this plan's reading of "-j24": a total, not a count per lane; question 415). Inside it there is no cap and
  the earlier numbers apply (32 a lane, the check at 32).
- **It holds "the rest of the week": through Sunday 2026-12-06.** A session that runs later keeps the cap
  until the owner says otherwise, and asks in its first report.
- **The table outside the window:** `il` 4, `edg` 4, `work` 6, `lint` 6, `audit` 4; `base` runs only at Step 0.
  The orchestrator may move counts between lanes while the sum stays at or under 24, and logs each move with
  its time. The full check (`~/cerastes-s8/p-ubuntu-26.04`) runs at 24 with every lane idle, or at 32 inside
  the window.
- **How it is enforced** (edg-backend, Step 0): `scripts/box_lane.sh` takes a job count per lane from
  `build/m4.5e1e2f/box.env` (`CERASTES_BOX_JOBS_<LANE>`, and a second set for the window), exports
  `CERASTES_JOBS` with it on every lane command (the lane containers were created with 32 baked in) and passes
  `-j` to its own `ninja` call; a subcommand `quota capped|window` switches the six lanes between the two
  tables. With its self-test. **The cap is a job count, as the owner gave it; no CPU quota is set** (one job
  is a JVM with its Z3, and a quota would distort every measured time). An incremental lane build compiles
  two to five translation units and is within any lane's count; a from-scratch lane build runs alone or
  inside the window.
- **A time that decides a branch is measured alone.** S49's, S50's and a slow test's times (30, 60 and 120 s;
  the driver's 300 s) are taken with the file running alone in its lane and the other lanes idle or inside
  the window, and the report says the box's load (`uptime`) beside each.
- **Before each run the orchestrator's log has `date -u` and the table in force.** The heavy runs are placed
  inside the window when the session reaches them there: the mutation batteries, an audit round's probe
  sweep, a slice's new tests, the preflight, the full check. **A session started near 17:00 UTC has its last
  eight hours inside the window** (handoff §2 says so to the owner).
- Times in this plan measured at 32 jobs are lower bounds at the capped table: a slice's test run and an
  audit round take about twice as long outside the window, the full check about 100 minutes.

**The test budget** (the owner, 2026-11-25: "a wasteful amount of testing is occuring"). Every run a session
makes is in the table below with its reason; a run that is not there is not made.
1. **Byte identity replaces re-running.** After each slice the regeneration is compared with the baseline
   (method item 7). While it holds, no existing test is run before the box check. **Part W is the one
   listed exception** (Flips W): its proof is byte identity after the head-line comment is stripped, and the
   baseline is retaken at Commit 1.
2. **A new test runs once,** when its slice is joined, and again only if `vprdiff` shows its Viper or map
   changed, or its expectation was corrected. A slice's run never includes earlier slices' tests.
3. **Every new test is timed at its first run, on the box.** Over 60 s: reported. Over 120 s: a smaller
   program, or `tests/long/` with a short default-tier twin (question 285), settled with the advisor at that
   slice.
4. **Counts are capped** (section 10). An audit's requested pins and twins come on top; a slice that needs
   more for another reason goes to the advisor.
5. **The VIR self-test:** a slice's new or changed cases go through `run_tests.py --expect-passed <n>` over a
   directory that holds exactly those cases (the harness counts errors; a sweep that compares sets of error
   lines is not that run: question 330).
6. **Never cut:** invariant 2's pairs, the audit of each `src` commit before it lands, the neutrality gate,
   the mutation battery of a lint rule, the one full `check.sh` per session.

| Run | Who, where | When | Why |
|---|---|---|---|
| baseline: `regen_vpr.py` and the VIR self-test output at the session's base | edg-backend, lane `base` | Step 0 (again at Commit 1) | the reference for rule 1 |
| R1 (today's rows of every pin section 11 names) and R3 (`rejections.py`) on frozen binaries | test-mutator, lane `work` | Step 0 | the Flips' starting point |
| the lint's corpora: the regeneration, the self-test output, the kept audit corpora of the earlier sessions | lint-owner, lane `lint` | Step 0 | the reference for the set differences |
| P85 (front end only), S49, S50 (single `.vpr` files through Silicon, each alone): **not run since the amendment of 2026-12-01** | il-analyst, lane `il` | before M1; before F1 | their decision tables |
| the compiler cells for P85 (b)'s initializer spellings: **not run since the amendment of 2026-12-01** | test-mutator, lane `work` | before M1 | the rejection follows the compilers (item 16) |
| each sub-step's five conditions | il-analyst, lane `il` (the compile on the Mac) | each sub-step | method item 1 |
| the encoder half's build and `rejections.py --base` | edg-backend, lane `edg` | each slice | method item 3 |
| the end-to-end probe: six to ten single files | edg-backend, lane `edg` | each slice, before its tests are final | method item 4 |
| the lint over each lowering snapshot's self-test output and the probes' Viper; `lintcmp.py`; `lint_mutate.py` for each rule; `test_lint_viper.py` | lint-owner, lane `lint` | as each snapshot lands; each rule | method item 5 |
| the joined proof | edg-backend (the lint runs: lint-owner), lane `work` | each slice, once; once more after the last fix, for what the fix changed | method item 7 |
| the slice's new tests, once, timed | test-mutator, lane `work`, builds held | after the joined proof | invariant 2; rule 3 |
| the auditor's probes (one that runs past ten minutes is stopped and reported as a timeout) | soundness-auditor, lane `audit` | each round | its judgement |
| **preflight**, once per session: `format.sh --check`; `py_compile`; `run_tests.py --check-headers`; `mutate.py --validate`; the self-tests of `run_tests.py`, `lint_viper.py`, `lint_mutate.py`, `lintcmp.py`, `box_lane.sh`; the regeneration and the lint over it; the VIR self-test, its lint, the session's cases through the harness, `VIR_CASES_MIN`; the steps of `check.sh` that follow the self-test; `rejections.py --base`; `build_docs.sh`; `check_doc_examples.py` (source and `--html`) | test-mutator, lint-owner and edg-backend, lanes `work` and `lint` (the docs on the Mac) | after the last audit's fixes | so the one check cannot fail late on its own steps |
| the session's new test files, once, on the Mac | orchestrator | at the session's last `src` commit | a platform outcome the box cannot show (question 395's cause); minutes |
| `CERASTES_LONG=1 CERASTES_JOBS=<24 or 32> scripts/check.sh` | orchestrator, `~/cerastes-s8/p-ubuntu-26.04` | once per session, after the last code change | the full check (invariant 8 of `plan.md`) |

**Not run:** a full `run_tests.py` outside `check.sh`; any existing test whose Viper is unchanged; `mutate.py`'s
mutation run (M4.8's); the fourth session's probes again; anything on the Mac but compiles, the docs build and
the one row above.

## 5. Survey facts (tree at `2e622c8f`; read, not run, by three read-only surveys on 2026-12-01; the claims marked ✔ were checked against the tree by the planner)

`E` is `src/backend/encode.cpp` (30,196 lines), `L` is `src/vir/lower.cpp` (30,601), `C` is `src/vir/check.cpp`
(7,165), `V` is `src/vir/vir.cpp`, `H` is `src/vir/vir.h`, `P` is `scripts/lint_viper.py` (11,756; its self-test
18,192 lines). A line number is where a function starts unless a range is given; **an agent re-locates by name
before it edits.** Nothing needs the EDG fork; `include/cerastes.h` does not change.

**5.1 Part W.**
- **Names the Viper already holds.** A structure type is `struct_<id>_<tag>` (`H` 204–218); its allocation is
  `alloc_struct_struct_<id>_<tag>` (`L` `struct_suffix` 3435; 1691), arrays of it `alloc_arr_struct_…` and
  `zero_arr_struct_…` (1228, 1260). Fields exist per cell type only (`v_<t>`, `d_<t>`, `lv`); the one field
  that carries a structure name is `v_ptr_struct_<id>_<tag>`. Globals are `GB_<name>__<id>`; formals are
  untyped `Ref`. So a local's and a loaded pointer's type can be read from the text; **a formal's, a result's
  and a global's cannot.**
- **The emitter** ✔ (`src/viper/emit.cpp` 369–388): a method's head is one line; `m.tags` are written as
  lines of their own after it (the precedent `cerastes:owning-global`, `L` 1867–1877, read by `P` 3477–3500
  and 3879–3964). **A tag line shifts every later line and so every `.map`; a comment at the end of the head
  line does not.** A function's head already carries one (`// cerastes:result`, emit 450).
- **Where the witness is written:** `program_start_method` `L` 1849–1998 (its groups 1904–1970); `function()`
  `L` 27942 (formals 27976–27981, the bodiless reason 28085) and every other place that builds an `LMethod`
  from a C function's parameters (its `__wf` method, `wf_method`): found by a search for the construction.
- **The lint's table:** `struct_array_counts` `P` 1407, `_ONLY_ALLOC` 1423–1427, `_alloc_selected` 1430,
  `scalar_array_members` 1435–1464, `matrix_member_shapes`, the module tables 7183–7192,
  `element_array_members` 7195–7215, `member_array_counts` 7850 (still a union over the unit's allocations),
  `_allocation_variants` 11053–11067, `_receiver_of_line` 11090, `lint_vpr` 11117–11193 (the clearing lines
  11158–11160 and 11169–11170), the readers `array_global_group`, `matrix_global_group` and
  `matrix_member_global_group`. Self-test classes: `AuditL3TwoTableTests` 14511, `LintStepTaskCTests` 17835,
  `AuditC4OneRowTests`; fixtures are `.vpr` and `.vpr.map` pairs under `scripts/testdata/`.
- **The tools to promote** (`internal/pending/m4.5e1e2e/tools/`): `mutlint.py` (regex mutants of one file,
  linted by two lints), `variant_check.py`, `lintcmp.sh` and `shardlint.sh` (set differences over corpora, in
  parallel), and under `audit-L3/`: `ensfalse.py` (`ensures false` in place of each row), `regroup.py`,
  `mutalloc.py`, `mutlines.py`. **The scripts behind the audit reports' headline counts were not saved**
  (`twotable_battery.py`, `h1_serial.py`, `regroup2.py`): the battery is rebuilt from the reports' descriptions.

**5.2 Part G** (record item 13; the lowering owners' notes are `internal/pending/m4.5e1e2e/reports/
il-analyst-state.md`, "2i" and "Facts"; the 19 refusals are its report 6, corrected in 7).
- **The encoder's switches** ✔ (`E` 10515–10520): `kOpenDepth3StructRange`, `…Static`, `…Member`, `…Literal`
  are false. `StructRange` is read by `struct_element_pointee_reason` 1795 (callers 1608, a contract's `p[e]`,
  and 2087, code) and `range_element_reason` 1819 (callers 6137, `owning(n)`, and 13813, the range atom): **one
  switch opens four positions.** `Static`: `global_array_vtype` 1098. `Member`: 29396. The initializer and
  value-tree code is depth-generic (`collect_matrix_elems` 2993, `build_value_tree` 11359; measured once with
  the single gate open, edg-backend report 2). `value_depth_closed` 10566 keeps a structure that holds a cube
  member or a `struct W` array from being a value, by design. The folded-decay text heuristic at 2177–2195 was
  written for two dimensions (a wrong index may be printed for a C global cube with constant indexes:
  suspected, wording only).
- **G1, the model `p[e].a[j]`** (`L`): `range_leaves` 3157 and `range_rleaves` 3190 (the structure branch stops
  loudly on a matrix member through `elem_leaves_ext` 2912, 2933); `elem_leaves_deep` 3085 (`ElemEntry`,
  `ElemMat`); `range_atom_value` 10203 (10236); `site_fields` 9465; `memory_fields` 12466; `elem_holds_field`
  12921; `range_covers_cell` 12946; `leaf_in_range` 12768 (its `cells2` branch walks any path); `call_atoms`
  14451 and `call` 15418 (15816, 15866); `range_returns` 19096; `range_places` 20269 (20383–20398);
  `contract_read` 11817 (11886–11898); `member_of_param_elem` 7654 (one index after the member), `elem_ref`
  7907, `elem_base_key` 7750, `same_elem_base` 7781; `inv_member_elem` 6403. `C`: `range_atom_operands`
  2046–2052; `p[e]` in code 4842–4849; `p[e].m[j][l]` in a contract 4761–4766; the contract insertion
  4141–4185; **must keep firing:** 4836–4840 (377), 1711–1720 (397's backstop), `E` 5560–5567 (383).
- **G2, the model a global matrix and `gv[i].a[j]`** (`L`): `program_start_method` 1849,
  `array_global_start_rows` 2004 (dispatch: `agg_array_start_rows` 2055, loud on `W` at 2062;
  `matrix_start_rows` 2192; `array_start_rows` 2279, where a cube lands and `use_cell_type` stops it),
  `global_facts` 10901, `main`'s loop places 22914–23006, `elem_array_global` 10815, `contract_row` 7650 (a
  global with one index only), `inv_row_elem` 6320. `C`: 796–798, `global_array` 909, `matrix_row_values` 971,
  `struct_element_values` 1007 (1059), the contract insertion 4159–4166. `V`: `row_base`'s Global case 1244.
- **G3, the model a matrix member** (`L`): `alloc_struct_method` 1686 (the member-array-of-structures branch
  1737, loud on `W`; the matrix branch 1773; a cube falls to 1805, loud), `alloc_struct_site` 3520,
  `struct_lens` 3880, `object_leaves` 2841 (loud on a cube member), `leaf_arrays` 3773, `part_leaves` 9600,
  `array_leaf_start_rows` 2024, the structure loop places 22871 and 22919, `member_of_member_elem` 7671,
  `pure_member_root` 7630. `C`: 473–476, 851–853, 871–882, 4735–4777.
- **The predicate six sites share** ✔ (`C` `element_arrays_direct_scalars` 626): the member (473), global
  (796), structure-global leaf (851), range atom (2047), `p[e]` (4843) and guard-backstop (1716) sites.
- **Traps of Part G** (each must be closed by its slice's first sub-step):
  1. ✔ **`row_whole_argument` (`C` 5782–5817).** Its `GlobalAddr` branch accepts the row-0 address of any
     global whose element is an array; its `MemberAddr` branch tests only that the pointee is an array of
     arrays and **never looks at the root**, so once element positions open it accepts `f(p[e].m)` (G1),
     `f(gv[i].m)` (G2), `f(k.c)` and `f(t.v[i].m)` (G3). The `ElemAddr` branch demands a `Named` root.
  2. ✔ **The contract key of `p[e].m[j][l]` (unsound if done wrongly).** `row_base` (`V` 1228–1271) stops at
     the `MemberAddr`, so the element index `e` is not in `rb.indexes`, and the every-index loop of
     `same_elem_base` (`L` 7798–7808) never compares it; `pure_member_root` 7630 and `same_row_root`
     7736–7747 allow only a Formal, Global or Result root (today loud through `elem_base_kind_ok` 7605).
     **Widening the root test without `e` in the key makes two elements share one ghost.** The state file's
     "same_elem_base already compares every index step" does not hold for this place.
  3. **One level of length facts by code shape:** `global_facts` (`L` 10935–10949) has only an `is_row` branch
     and `struct_lens` (3897–3921) no cube branch; both would drop the nested facts without a word (masked
     today because `array_start_rows` and `object_leaves` stop first; the result would be unprovable
     programs, not unsound ones).
  4. `elem_array_global` (`L` 10824, `indexes.size() == 1U`): a store to a global cube cell by name falls to
     the field-wide write (the same test in `elem_array_var` was a silent bug fixed in slice 1).
  5. `part_leaves` (`L` 9600–9616) hands back a matrix element as a scalar leaf with an empty path.
  6. `C` initial values: `global_array` sends an array element to `matrix_row_values` (945–950), which treats
     a matrix as a row; an uninitialized cube global would get no per-row check; the structure-leaf path at
     877 has the same shape.
  7. Editing `element_arrays_direct_scalars` itself opens G2 and G3 with G1 and switches off 397's refusal.
- **An array compound literal of arrays has no model at two dimensions** ✔ (`E` 17943–17947 refuses
  `(int[2][3]){…}`; C++ refuses every array literal): the `Literal` switch stays false.
- **Not determined by reading:** whether `owning(n)` over `struct W *` reaches `C` 2047 as an implicit range
  atom; the bodies of `inv_member_elem`, `mat_array_alloc_method`, `array_scope_exit`, `leaf_meets`; whether
  `collect_deep_slots` (`L` 22171) is depth-generic; whether the encoder's Static and Member paths need more
  than their switch (one gate-open probe says no).

**5.3 Part M.**
- **The gates** ✔: `E` `vir_row_of_structures` 10616 with `matrix_of_structures_text` 10625 (`unsupported_type`)
  at `array_vtype` 712–723 and 733–739 and `row_pointer_vtype` 588–594; a typedef'd row is stopped earlier
  (706–710). `C`: `local_matrix_type` 674–678 requires its row to pass `array_local_type` 558–566 (scalar
  elements only); `row_param_type` 569 and `matrix_param_type` 575; the texts `automatic_array_reason`
  730–731 (raised at 3173, 798, 476, 853) and `pointer_reason` 549.
- **Initializer code already exists behind the gate** ✔ (`E` `matrix_initializer` 3075–3082 sends a structure
  leaf to `deep_array_initializer`; 11554–11557 call `read_deep_array_global_init`, whose comment names a
  matrix of structures). It has never run for this shape.
- **The address composes** (by reading): `elem_addr` (`L` 13924–14059) uses the block `member(b, 0)` with the
  index for a row base, and the member address is at 13916, so `m[i][j].x` lowers to
  `loc(member(loc(member(loc(B, i), 0), j), k), 0)`: item 3 applied twice. `row_base` and `named_local_elem`
  (6849) do not test the row's element type. The VIR walkers `collect_paths` and `collect_cells` (`V`
  278–370) are general.
- **No leaf type orders its steps so** (index, member 0, index, then the member path): `ElemLeaf.count` is
  member then index; `ElemMat`, `deep_slot` and `RLeaf.count2` are index, member path, index, member 0,
  index. **A new, distinct leaf type** is needed (the row count and the element's `ElemLeaf` list), as
  `MatLeaf` was made distinct (the advisor's ruling of the fourth session: never a flag on an older leaf).
- **The sites that need a case** (`L`): `array_alloc_site` 3568 and `array_alloc_method` 1536 (a row of
  structures reaches the row builder and stops); `array_scope_exit` 5808–5900; the loop places 22780–22870;
  `array_global_start_rows` 2004 and `global_facts` 10920–10948; `prologue` 27545–27640; `split_candidates`
  17983; `range_atom_value` 10203–10256, `range_places` 20340–20375, `range_returns` 19112; the call accesses
  15805–15870 and `call_atoms` 14451 and 14612; `site_fields` 9470–9490; `range_covers_cell` 12947,
  `elem_holds_field` 12921, `same_type` 12872; `overlap_pairs` 9549 and `arr_disjoint` 9629; `struct_lens`
  3880–3945; `contract_row` 7624–7651 and `member_of_param_elem` 7654.
- **Traps of Part M:**
  1. `global_facts` (`L` 10920–10948): no branch fits a row of structures, so only `len(GB_g()) == R` would be
     stated (masked today: `array_start_rows` 2283 stops in the same unit).
  2. `struct_lens` (`L` 3893–3945): a member that is a matrix of structures would get only its outer length.
  3. **`prologue` (`L` 27626; by reading, to be confirmed first):** for a global matrix of structures each row
     node has no initializer of its own, the loop skips it, and every cell's check of its initializer as
     written would be dropped without a word.
  4. `split_candidates` (`L` 17983–17998): no candidate for rows that are not scalar (completeness only).
  5. ✔ `row_whole_argument` never tests the cell type: once the parameter type opens, `g(m)` is accepted.
  6. ✔ `whole_value_too_deep` (`E` 10605) counts index steps only: `t = m[i][j]` has two and is admitted, and
     `struct_store` (`L` 7044) would run it.
  - Loud today (each stops with an internal error): `cell_suffix` 3448, `use_cell_type` 3506,
    `elem_cell_suffix` 3269, `elem_fkey` 3281, `fkey` 12300, `row_leaf`, `row_suffix`, `elem_leaves_ext`,
    `range_leaves` 3168, `range_atom_value` 10251; the nine `aggregate_element` handlers (3530, 9519, 9569,
    12511, 18028, 27677 and others); the `agg_t` places (12010, 14849, 15129, 15234, 15372, 15812, 15860,
    18932, 19188, 28580); the "structure or row" places (12061, 18904, 18977, 20309, 22897, 22933).
- **Pins today:** `tests/memory/negative/matrix_struct_reject.c` (L16 a local, L21 a parameter; its header
  says "one row per storage", it has two); self-test cases `e1e2e_rej_matrix_of_structures_local`
  (`selftest_cases37.inc` 712), `…_parameter` (925), and a member inside an element (`selftest_cases38.inc`
  1064). **A name collision:** `tests/memory/matrix_struct_local*.c` are structures WITH a matrix member; this
  plan's files are `matrix_of_struct_*`.

**5.4 Part F** (record item 14; the old plan's site list is stale: 0061's and 0062's machinery met Parts C1 to
E since).
- **The encoder's gate chain** for `p[i].x` in a contract: `read_forall_function` `E` 14896–14905 (the leaf of
  every parameter type must be a `bool` or an integer) → `contract_element_address` 1601–1607 (a `ForallArg`
  pointee that is a structure) → `contract_struct_element_base_ok` 12963–12991 and 13066–13071 →
  `forall_body_ok` 14941–14980 (no `MemberAddr` in the whitelist) → the class walkers. In a loop or a
  `check`: 14904 → `subscript_address` 2080–2086 → 2100–2118 with `struct_range_carried` 1845 (a `ForallArg`
  draws a misleading rejection) → 14941 → `forall_loop_body_ok` 15011–15070. The argument:
  `reject_named_array_in_contract` 1233–1259 (callers 8139, 15296), `application` 8049–8261 (8143–8193 local
  and global arrays only; 8152–8157 is dead code; 8220–8236), `forall_base_ok` and `forall_deref_ok`
  14525–14571, `forall_site` 15169–15459 (15287, 15296, 15300–15339, 15355). The class walkers:
  `forall_classes_in` 14661, `forall_multi_class_why` 14687, `forall_class_order` 15073,
  `forall_later_class_arithmetic` 15104. **Stay, re-pointed:** the reads of a global or a member named inside
  the function's body (1487–1506, 1939–1997, 2232–2281, 2359–2364), the row forms (1543–1548, 2026–2031,
  2307–2312), `pure_function_rules` 7495–7504 (a structure-pointer parameter: M4.5f1).
- **`C`:** `marked_reads` 2202–2240 (its quantifier branch peels only `ElemAddr`); `array_of_named` and
  `forall_loop_base` 2772–2801; `forall_shape`, `forall_classes_in`, `forall_first_class` 2830–2974; the body
  whitelist 3807–3832; the `Deref` rule 4131–4139; the `MemberAddr` contract root 4560–4575 and
  `contract_struct_element` 5130–5143; `apply` 5888–6006; the texts at 1433–1441 and 6135–6140 say "Part F"
  for forms that are M4.5f1's and M4.5e2's.
- **`L`:** `FqClass {arg, c, binder, ghosts}`, `FqRead`, `Fq` and `wf_hvq_` 10998–11035; `fq_base_formals`
  11126–11168; `fq_collect` and `fq_binder_class` 11217–11277; `fq_ival`, `fq_slot` 11315–11350; `hvq_name`
  11355; `forall_expr` 11376–11614 (`trigger_of` 11420–11435 requires a `Var` base); `fq_loop_read`
  11629–11713; `fq_check_rows` 11718–11796; `contract_read`'s class branch 11847–11874, its structure-element
  branch 11906–11938 (an internal error when a quantifier is open, 11926), the binder exclusions 12010–12013
  and 12061–12064, the `f__wf` branch 12145–12176; `leaf_in_range` 12768, `leaf_meets` 12915,
  `range_covers_cell` 12947, `array_place_hit` 6510 and `range_place_hit` 20170 (each recovers a slot through
  `parent_of(block_of(q))`, a computed term under a binder); `inv_range_chain`, `inv_read_at`,
  `inv_interval_frame`, `inv_framing_any` 6570–6790 (binder exclusions at 6582, 6595, 6697, 6710, 6757,
  6768); `is_named_array` 10833 (an `AddrOf` or a global, not a member array); the member-array loop places
  22880–22935; `split_invariant` 11105; `pf_atom_quants` 28403; `apply_frame` 28554–28601 (skips a site with a
  path, 28572, or an aggregate pointee, 28580); `apply_node` 28822; `apply_inv` 28926–29067 (a `Var` base,
  28955); `apply_check` 29071–29210 (29106); `wf_keep_facts` and `wf_application_facts` 29447–29630;
  `wf_method`'s ghost facts (a) 30268, (b) 30292 (its skip at 30301–30305 names Part F), (c) 30329, (d) 30350.
- **`P`:** `USER_QUANT_RE`, `HVQ_TAIL_RE` 8292–8306; `quantifier_problem` 8355–8409 (the trigger must be exactly
  `loc(block_of(X), q<j>)`, 8378); `computed_loc_problem` 8431–8452 (it already admits
  `loc(member(loc(block_of(X), q0), j), 0)`); `wildcard_row_problem` 8455–8478; `wf_fact_verdict` 8738–8878
  (the formal parsed from the ghost's name; (a) and (c) need a single field, 8834 and 8874);
  `classify_quantified_lines` 9187; `lint_quantified_rows` 9652; the `pure`-function rules 10157–10870.
- **Traps of Part F** (the first two are unsound if a gate is lifted before they are closed):
  1. ✔ **One ghost per formal.** `wf_hvq_` is keyed by (formal, state) (`L` 11035) and `hvq_name` (11355) has no
     leaf path: `p[i].x` and `p[i].y` would be one `hvq_<m>__p_pre(slot)`, and `f__wf` would assume them
     equal. Line 12152 also overwrites the stored type, so fact (a) would assume the last leaf's range for
     every leaf. The lint does not catch it when both leaves have one cell type.
  2. ✔ **A non-formal argument becomes parameter 0.** Line 12150 reads `->index` of the argument, which is 0
     for a `GlobalAddr` or a member decay: its elements would take formal 0's ghost and its ties.
  3. Fact (c) (`L` 30329–30346) equates two formals' ghosts when their cell fields match; with per-leaf
     ghosts it must compare the leaf paths too (the lint at 8869–8877 checks fields only).
  4. **The class key lives in eight walkers** (`E` 14661, 15073; `C` 2830, 2922, 2949; `L` 11126, 11217,
     11256), each matching only `Deref(ElemAddr(ForallArg))`. Widening one without the others merges leaves
     into one class or mis-frames a read on class 0's binder.
  5. Receivers without the path (`L` 11665, 11730, 11785, 11792, 11873) build `loc(block_of(base), q)` with the
     leaf's type: the element slot, a location no structure range grants.
  6. A member array is not "named" for `is_named_array`: `fq_loop_read`, `fq_check_rows`, `apply_inv` and
     `apply_check` would write pointer rows and no bound row (a read past the bound reported as `permission`).
  7. Undoing the binder exclusions naively writes a computed `loc(…parent_of…)`, which the lint refuses; Part
     F needs the syntactic rule (same base and same leaf path: an interval test on the binder alone).
  8. `marked_reads` (`C` 2218–2228) misses `p[i].x`: only the encoder's `reject_marked_read` (1749) stands
     behind 0061 item 7's marked rule.
- **Contradictions in the tree, settled here** (question 416): a `pure` function that reads a structure is
  M4.5f1 (record items 1 and 14; `C` 1440's "part F" is re-pointed); a second index or a row under a binder is
  M4.5e2 (item 1; `C` 6139, two self-test texts and a pin that say "Part F" are re-pointed); a global or a
  member named inside the function's body stays rejected (M4.5e2, with 0061's base forms), since item 14
  lifts the argument position only.
- **False-alarm pins that Part F explains but does not flip** (their programs write no quantified invariant):
  `array_struct_loop_keep_false_alarm.c`, `range_struct_loop_keep_false_alarm.c`,
  `struct_array_loop_malloc_fill_false_alarm.c`. Each gets a positive beside it that states the invariant.
- **Docs today:** `memory.adoc` `#three-dimensions` 930, `#matrix-storage` 899, `#arrays-of-structures` 723,
  `#ranges-of-structures` 1087, `#quantifiers` 1176–1257 (1256: "structure members and array members under
  the quantifier" among the unsupported forms), `#array-values` 1259, `#global-arrays` 1364, `#not-yet` 2387;
  `annotations.adoc` (pure functions 761–870, `forall` 991–1120); `tutorial/arrays.adoc` ("What is next"
  253–265).

## 6. Step 0 (execution starts here; a later session runs it again on its own base, without item 4's tools)

1. **Orchestrator.**
   - **The base.** `git fetch`. The session's branch and worktree exist (the planning commit made them). **The
     base is the branch's tip; it must contain `8bcf06d7` (the commit the last full check passed on) and this
     plan** (`git merge-base --is-ancestor 8bcf06d7 HEAD`); if not, stop and say so. If `origin/main` or local
     `main` holds commits the branch lacks, merge them into the branch (a merge, never a rebase; a conflict
     goes to the owner). Say in status which commit the base is, and which model and effort this session
     runs at.
   - **The worktree.** Submodules with `--reference` to the main checkout's module stores (edg, silicon, then
     silver); `scripts/bootstrap.sh`. Older worktrees and refs are left alone. `npm ls @antora/logger` in
     `doc/` shows one hoisted copy. CI is recorded only (`gh run list --workflow ci.yml --limit 5`).
   - **The date and the box rule.** `date -u`; which table is in force; whether the date is past 2026-12-06
     (section 4).
   - One batched question to the advisor, to check that it answers.
2. **edg-backend.**
   - `build/m4.5e1e2f/box.env` (`CERASTES_BOX_DIR=cerastes-e1e2`, `CERASTES_BOX_PREFIX=cerastes-e1e2-`, the six
     `CERASTES_BOX_JOBS_<LANE>` of section 4's capped table and the window's), with the comment that every
     shell call sources it. **`scripts/box_lane.sh` gains the per-lane job count and `quota capped|window`**
     (section 4), with its self-test (the dry-run text).
   - The lanes: `df -h` first; make `lint` (a copy of `work`); the lint-owner copies the kept audit corpora it
     needs into `lint`. **The fourth session's `build/e1e2e-*` directories in the lanes are left alone** (the
     audit rounds' kept Viper exists only there; removing them is the owner's step, handoff §2) unless the
     disk is too short for the `lint` lane and the baseline: then say so, name what would be removed, and
     wait for the orchestrator. Ship the base to each lane, make `git status --short` empty there, rebuild.
     One ship–build–run round trip is timed.
   - The baseline before any change to `src/`: `scripts/regen_vpr.py` and the VIR self-test's output into the
     `base` lane's `build/e1e2f-base/`; frozen binaries kept in `work` (`build/e1e2f-frozen/`).
3. **test-mutator, on the frozen build** (lane `work`, both modes): **R1**, today's rows of every pin file
   section 11 names (each must be what section 11 says; a difference goes to the orchestrator before anything
   is flipped); **R3**, `scripts/rejections.py build/m4.5e1e2f/s0/rejected-base.txt`. (Since the amendment of 2026-12-01: R1 has no row to check,
   because Flips W names no pin file, and the `owning(n)` measurement for Part G1's table is not made.) These are the
   only `run_tests.py` runs before Part W's joined proof.
4. **lint-owner** (the first session only): **the tools.** `scripts/lint_mutate.py` (mutation classes over a
   `.vpr`: `ensures-false` in place of a row; a count restated at another declared type's count; a clause
   regrouped; a row dropped; a row doubled; a witness entry renamed; **a witness entry dropped**; a whole
   witness comment dropped) and `scripts/lintcmp.py` (the set difference of two lints' problem lines over
   corpora, in parallel under the lane's job count), each with a self-test that `check.sh` runs
   (edg-backend adds the two lines), promoted from `internal/pending/m4.5e1e2e/tools/` (section 5.1). Then
   the reference: the current lint's problem lines over the regeneration, the self-test output and the kept
   audit corpora. **And a count, reported before Part W's lint is begun:** how many texts inside
   `scripts/test_lint_viper.py` (18,192 lines) and how many fixtures under `scripts/testdata/` hold a
   formal-, result- or global-rooted group that will need a witness entry. If the count would take Part W
   past its 3.5 hours, the orchestrator takes it to the advisor; **the answer is never a softer rule**
   (section 7: no fallback for such a group).
5. **il-analyst-1** starts Part W's sub-step 1 (section 8) at once; it needs nothing of items 2 to 4 but its
   lane.
6. **In parallel:** the orchestrator writes record 0064's amendment for Part W from section 7 (invariant 6:
   before its code). Since the amendment of 2026-12-01 Part G's amendments are not written by this session.

## 7. Record 0064: what the orchestrator amends before each part's code

The orchestrator makes these amendments and no others; an audit round's blocking finding amends the record
again. The header's status line says what this plan builds and names the owner's answers 407 to 413.

**Before Part W — item 17, "The type witness" (question 405; the owner, 413).**
- **The rule.** On the head line of every emitted method whose formals come from a C function's parameters
  (the function's own method, its well-formedness method, a declaration without a body), and on
  `program_start`'s, the lowering writes, after the head's text, the comment `// cerastes:struct-types
  <ref>=<type> …`: one entry, in declaration order, for each `Ref` formal and each `Ref` result whose C type
  is a pointer to a verified structure (from Part M2 also a pointer to a row of structures), and on
  `program_start` one for each global and `static` local whose type is a structure or an array, of any
  depth, whose cell is a structure. `<ref>` is the Viper name of the formal, result or `GB_` function;
  `<type>` is the structure's name `struct_<id>_<tag>`, the string its `alloc_struct_` method's name holds.
  A method with no such entry gets no comment and its text is unchanged.
- **It adds no line.** The position map is keyed by Viper line; a comment at the end of an existing line
  leaves every `.map` byte-identical.
- **What the lint does with it.** A row group whose receiver is rooted at a formal, a result or a global and
  that a structure type's table must explain is read under the table of the type its head names: a group
  whose root has no entry, an entry that names no `alloc_struct_` method of the file, a root named twice,
  and an entry for a name the head does not declare are refused. **Such a group never falls back to the
  per-variant runs of the fourth session:** a dropped entry or a dropped comment is a refusal, in a file
  with one structure type too (otherwise question 405's mutants pass again by deleting the witness). The
  per-variant runs stay only for roots no entry can cover (a local, a loaded pointer), if any need them. A
  file with two global arrays of structures of two element types lints clean when its text is right.
- **What it does not do.** The lint cannot know the C type: a file whose witness AND rows were both written
  for another type passes. The tie to C is the lowering's (the entry is written from the VIR type of the
  formal or the global, not from the rows' walker) and is pinned by self-test text checks in a two-type
  unit.
- **Consequence:** the `.vpr` text of existing programs with such methods changes by that comment and by
  nothing else (Flips W, approved by the owner).

**Since the amendment of 2026-12-01 the three blocks below (before Part G, before Part M, before Part F) are not
written into record 0064 by this plan's session.** They are the drafts that the plannings of M4.5e4 and
M4.5e3 start from. The record's status header says where those items are built.

**Before Part G — item 13, "The rest of three dimensions, as planned on 2026-12-01".**
- **The slices, in order:** G1 (the second half of (2)), G2 ((3)), G3 ((4)). Each opens its encoder switch and
  its `check.cpp` refusals together, in one joined snapshot.
- **G1** builds, for `struct W *p` with a matrix member: `owns_range(p, n)` and `reads_range(p, n)`;
  `p[e].m[j][l]` and `p[e].x` in code; the contract read `p[e].m[e2][e3]` in `requires`, `ensures`, a measure
  and under `cerastes_old` where item 7 allows `p[e].a[e2]`; calls with a local `struct W v[N]` and with a
  forwarded parameter; returns; the tie of question 367 under `reads_range`; loops over the range with
  `p[e].x` in their invariants; two places in one contract. **The contract key of `p[e].m[e2][e3]` holds the
  formal, the element index, the member path and both inner indexes**; two reads with different element
  indexes never share a ghost (trap 2). `owning(n)` on such a pointer follows what Step 0 measured at two
  dimensions (section 8, G1's table). **Stay rejected, with the tags they have:** a loop-invariant read of
  `p[e].m[j][l]` under a range (377), a marker over such a range (383), the `cerastes_old` forms of 346 and
  381, whole values (410).
- **The whole argument** (position (iii)): a matrix passed whole to a row parameter from each new position
  (`f(p[e].m)`, `f(gc[i])` and `f(gv[i].m)`, `f(k.c[i])` and `f(t.v[i].m)`) and a row passed to a range
  callee are built by the slice that builds the position, as slice 1 built them for an automatic local;
  **until that sub-step lands, `row_whole_argument` refuses the root** (trap 1), and each slice's audit round
  re-argues its branch.
- **G2:** a global and a `static` local of both shapes: `program_start`'s row group per leaf path with three
  bound variables, the nested length facts, the initial values per cell with C's zero fill and linkage as
  item 9 has them, both escape directions per pointer cell; `owns(g)` and `reads(g)`; reads and writes by
  name in `main` and under an atom elsewhere; loops; the contract reads `g[e][e2][e3]` and `gv[e].m[e2][e3]`
  where item 13 built `g[e][e2]` and `gv[e].a[e2]`.
- **G3:** a member of both shapes (`struct K { T c[N][R][C]; }`, `struct T { struct W v[N]; }`) in the
  storages and under the atoms item 13 built for a matrix member (a local, a global, behind a pointer under
  `owns(*p)` and `owns(p->c)`); question 348's six positions reject `struct K` and `struct T` as they reject
  a structure with a matrix member; such a structure is never a value (`value_depth_closed`).
- **Question 397, measured in G1:** if the Viper of `z == 0 || owns_range(p, n)` over structures with a
  matrix member, and over rows that are matrices, **lints clean under the unchanged lint** (no guard, amount
  or kept-flag rule edited) and each verifies with its wrong twin failing, the guarded range atom is
  accepted at this depth as it is at two dimensions, with a pair each; otherwise it stays rejected (M4.5e2).
- **Item 1's table:** "an array compound literal of arrays, at any depth: M8" (question 414; the encoder's
  text is re-pointed); "whole structure values at three dimensions: M4.5e2" (410).

**Before Part M — item 13, "A matrix of structures" (question 363; the owner, 411), with P85's and S49's
outcomes mapped to their tables.**
- **Which types.** `struct P m[R][C]`, where `P` is a structure that item 2 accepts as the element of a
  one-dimensional array of structures in the same storage and that has no array member at any depth of its
  by-value nest. Its leaf path is two index steps, then member steps. **Rejected, each at its C line with a
  pin (M4.5e2):** an element with an array member (`m[i][j].a[k]`); three dimensions of structures; a matrix
  of structures inside an element of an array; a structure VALUE that holds a matrix of structures (a
  by-value parameter or result, a copy of the holder). **M8:** a compound literal of such a type; the
  address of a row (`&m[i]`).
- **Layout.** Item 3 applied twice, with no new term: the row `m[i]` is the block `member(loc(B, i), 0)` of
  length `C`; the element `m[i][j]` is the slot `loc(member(loc(B, i), 0), j)`; the cell of its member path
  is the chain of `member(<slot>, k)` steps that an element of a one-dimensional array has, ending in
  `loc(…, 0)`. The length facts are item 3's: for every slot of `B` the row's length `C`, and for every
  element slot the nested facts 0043 item 4 states for `P`; hypotheses discharged by an allocation, by
  `program_start` or by a caller, never axioms.
- **The trusted allocation** of an automatic matrix of structures is `alloc_arr_row_struct_<id>_<tag>_<C>(n)`
  with `zero_arr_row_struct_<id>_<tag>_<C>(r, n)`: the name holds the element's structure name and the row
  bound, so two types never share a method. Its clauses are those of `alloc_arr_row_<t>_<M>` with, per leaf
  of `P`, one quantified permission per (receiver, field) over two bound variables, each pair once; the
  length facts written nested.
- **Rows in code.** One bound row per index step, each against its own block, the words of two dimensions;
  one past the end only at the last index of an address taken as a value; null and liveness rows once per
  access; sequencing keys and `f__wf`'s ghost keys hold both indexes and the member path. `&m[i][j]` is a
  pointer to one structure; a row `m[i]` decays to a pointer to its element 0 and may be passed to a callee
  that holds a range over structures (S49 (b)). **An element is read and written as a whole** (`t = m[i][j];`,
  `m[i][j] = t;`, `m[0][0] = m[1][1];`, a by-value argument) by item 12's rules for an element of an array of
  structures, cell by cell.
- **The row parameter** `struct P a[][C]`, `struct P a[N][C]`, `struct P (*a)[C]` and the spellings through a
  typedef (P85 (c)) follows item 13's rules for a row parameter word for word (its three positions; "a row
  parameter is read only so"; `sizeof`; no markers; `restrict` rejected), with `owns_range(a, n)` and
  `reads_range(a, n)` over `n` rows, the contract read `a[e][e2].x`, the tie of question 367, and **pairing
  rows that compare first cells** (a row slot carries no permission chunk).
- **Static storage and members** as item 9 and item 13 have them for a matrix of scalars, per leaf: the
  `program_start` row group with two bound variables per leaf, every cell's initializer checked as written
  (trap 3), `owns(g)` and `reads(g)`; a member `struct T { …; struct P m[R][C]; … }` wherever item 13 built a
  matrix member, with question 348's positions rejecting `struct T`.
- **Carried over as written:** the truth tests of item 5, the markers, the guarded atoms of 384 and 397, 383,
  346 and 381, 377, 365, 345.

**Before Part F — item 14, refreshed (the owner, 412), with S50's outcomes mapped to its table.**
- **The class key** is (argument, offset, member path): 0061 item 6's class with the leaf's member steps.
  Two reads with different paths are two classes with two binders' rows, never one.
- **Ghosts.** `f__wf`'s ghost functions are per (root, member path, state), named injectively from them; the
  root is the formal, or for an argument that is not a formal the global or the member place it names. No
  ghost is shared by two leaves or two roots, and fact (c) equates two ghosts only when root type, path and
  field agree.
- **The argument that is not a formal** (a member array of scalars `p->a`, `s.a`; a named global array in a
  contract, of scalars or of structures of scalar leaves) is never resolved through a parameter index; its
  block is the member's or the global's block term in a contract line and its bound local in code; it is
  framed by the atom that covers that block (`owns(*p)`, `owns(p->a)`, `owns(g)`, `reads(…)`), and a read
  past its declared bound is `out-of-bounds`, not `permission`.
- **Framing under a binder** is syntactic: same root and same leaf path give an interval test on the binder
  alone; no row recovers a slot from a quantified location.
- **Rejected, re-pointed where a text says "Part F":** a `pure` function that reads a structure (M4.5f1); a
  second index, a row or a member array of structures as the argument, `p->q->a`, a memory-reading argument,
  a global or a member named inside the function's body (M4.5e2); a marked parameter read under the binder
  as 0061 item 7 has it.

**No existing program's Viper or map changes in any session, but for Flips W.** Every other item adds rows
only for a program that holds a construct rejected today; `vprdiff` shows it after every slice.

## 8. Parts, owners, proofs

`E`, `L`, `C`, `V`, `H`, `P` and the line numbers are section 5's. Each cell names the functions; the record's
items say what each must do. Every slice follows section 3 without being told again.

### Part W — the type witness

| edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|
| Step 0; the joined proof **with the stripped comparison**: `vprdiff` against the baseline shows `.vpr` differences only, no `.map` difference, and after removing ` // cerastes:struct-types …` from head lines every `.vpr` is byte-identical; then the baseline is retaken. `scripts/check.sh` runs the two new self-tests | **W1** `lowered.*`: a head comment on `LMethod`; `emit.cpp` 369–384 writes it on the head line. **W2** `L`: the entries for `program_start` (1849) and for every method built from a C function's parameters (`function()` 27942, the `__wf` method, a bodiless declaration), each from the VIR type of the formal, result or global. **W3** cases `e1e2w_*`: **two-type units** (two structure types with array members at one member index and different counts: a global array of each; a declared function with a range over each; a defined function with both formals), each with a text check that pins the entry to the right type; the head-line text pins of older cases updated by name | the witness read and checked (the refusals of section 7); every reader of a formal-, result- or global-rooted group takes its table from the entry (`array_global_group`, `matrix_global_group`, `matrix_member_global_group`, the range rows' readers, Rule A's row; `lint_vpr` 11117–11193 and `_allocation_variants`); `scripts/testdata/**` fixtures given their head comments (regenerated from source where a source exists, else edited, each listed). **Proof:** question 405's two cases refused; audit L3's `ensures-false` battery over the two-type units: 0 clean; an entry renamed to the other type with the rows left: refused; **an entry dropped, and the whole comment dropped, in one-type and two-type units: refused**; `lintcmp.py` shows no real file newly refused and nothing newly clean but two-type global units | `tests/memory/lint_two_types_*` (cap 6): two global arrays of structures of two element types in one unit, read and written in `main` and under atoms, with error twins: programs the lint refused before (they verify today; their Viper becomes lint-clean) |

**Audit round LW** (lint and lowering, one round): the witness written for a formal the rows' walker would
type differently (a typedef'd structure pointer, a pointer to `const` structure, a result, a `static` local, a
structure global with no array member, a pointer to pointer: no entry); a method the search missed; the
stripped comparison reproduced on a sample; the battery reproduced (mutants per class, clean counts) and
extended to one class the lint-owner did not run; whether any admission got wider (every newly clean line of
`lintcmp.py` explained); question 357's boundary (no guard, amount or kept-flag rule edited); the fixtures
edited by hand. **Commit 1** (Part W, the tools, the record's item 17). **Split point 1: since
the amendment of 2026-12-01 the session goes to the close-out here.**

**The lint is Part W's critical path, the lowering is not:** once W3's snapshot is proved the
il-analyst stands by for the audit's fixes (since the amendment of 2026-12-01 it does not go on to G1's sub-steps). Commit 1's tree is composed from Part W's snapshots only
(the il-analyst's W3, the lint-owner's, the test-mutator's), never from the worktree.

### Part G1 — a range over structures with a matrix member (not run from this plan since the amendment of 2026-12-01: M4.5e4)

| edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|
| `kOpenDepth3StructRange` (`E` 10517) opened; **if Step 0 found `owning(n)` rejected at two dimensions for an element with an array member,** `range_element_reason`'s caller 6137 keeps its rejection by a test of its own; 383's rejection (5560–5567) and 397's keep firing; the texts of 410 and 414 re-pointed; the folded-decay text heuristic 2177–2195 checked for `p[e].m[j][l]` | **G1-0 traps:** `row_whole_argument`'s `MemberAddr` branch tests its root (refuses a range element's member until G1-4). **G1-1** `C`: a new predicate beside `element_arrays_direct_scalars`, used at 2047 and 4843 **only** (trap 7; 1716 keeps the old one). **G1-2** `L`: `range_rleaves` on `elem_leaves_deep` with `count2`; `range_atom_value`, `site_fields`, `memory_fields`, `elem_holds_field`, `range_covers_cell`, `range_places` off `elem_leaves_ext`. **G1-3** the contract read: the key of section 7 through `member_of_param_elem`, `elem_base_key`, `same_elem_base`, `contract_row` and `C` 4141–4185 and 4761–4766, with a case in which two element indexes must not share a ghost (trap 2). **G1-4** calls, returns, the whole argument and a row as an argument, the tie under `reads_range`. **G1-5** loops over the range (`RangePlace` per leaf, `inv_member_elem`'s `p[e].x`), two places in one contract with the first-cell pairing rows. **G1-6** the rejections that must still fire, each with a case: 377, 383, 346, 381, the guarded backstop | the three-binder range rows hanging on a structure's matrix leaf with a member path (requires, ensures, call rows, loop conjuncts), tied to the witness's type; the two-level length fact of the element's matrix; **question 397's measurement** on the end-to-end probe's Viper, with the unchanged lint | `tests/memory/range_struct_matrix_*` (cap 28), mirroring `array_rows_struct_elem{,_call,_loop,_seq,_wf,_index_one}.c`: writes under `owns_range`, reads under `reads_range`, each index outside (three twins), contract reads with `old`, the alias traps (`f(v, 2, &v[1].m[0][0])`, two overlapping ranges, a forwarded parameter), a loop with `p[e].x` in its invariant; Flips G1; the pins that stay; **`tests/long/`: the whole copy through a pointer with a read back**, into a local array of structures with a matrix member (410; 532 s measured with `--timeout=1200`, and its wrong twin 541 s; a short twin with a constant element in the default tier; if the harness does not admit `--timeout` among a test's `verify-options`, the advisor: the default is the 125 s constant-element form in the long tier and the symbolic form listed); 397's pair if admitted |

| G1's table | Outcome | What is built |
|---|---|---|
| `owning(n)` on `struct S *` whose element has an array member of scalars, at two dimensions (Step 0, R1) | accepted | `owning(n)` on `struct W *` is built with a pair |
| | rejected | it stays rejected at three dimensions by its own test, pinned (M4.5e2) |
| 397: the guarded range atom's Viper under the unchanged lint | lints clean, the pair behaves | accepted at this depth; the encoder's rejection lifted for ranges; a pair each |
| | any lint problem, or a wrong twin that verifies | stays rejected (M4.5e2); the measurement recorded in item 13 |

**Audit round A-G1:** trap 2 first (two reads `p[e1].m[j][l]` and `p[e2].m[j][l]` with one ghost; a contract
read framed although its element slot is outside the range); the whole argument's branch; the amounts (the
minimum over every leaf, the matrix leaf's cells among them); a callee's writes through such a range recorded
per leaf field (a loop that keeps a value such a callee wrote); the length facts (assumed and never
discharged); the pairing of a matrix leaf against a scalar leaf of the same cell type; question 392's family;
that 377, 383, 346, 381 and 397 still reject. **Commit 2. Split point 2.**

### Part G2 — static storage · Part G3 — members (not run from this plan since the amendment of 2026-12-01: M4.5e4)

| | edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|---|
| **G2** | `kOpenDepth3Static` (`E` 10518); the initial values of a cube and of a `struct W` array through `build_value_tree` and `read_deep_array_global_init` re-read cell by cell (both escape directions per pointer cell); the place text of a C global cube with constant indexes | **G2-0 traps:** `row_whole_argument`'s `GlobalAddr` branch refuses a cube's and a `struct W` array's root until G2-5; `global_facts` and `C`'s initial-value walk made loud for a cube (traps 3, 6). **G2-1** `C` 796–798, `global_array` 909, `matrix_row_values` 971, `struct_element_values` 1007: per-row checks for a cube and for `W`'s matrix leaf, an uninitialized cube included. **G2-2** `L`: `array_global_start_rows` with a cube branch (three binders, nested values) and a `W` branch on `elem_leaves_deep`; `global_facts`' nested length facts. **G2-3** names in code: `elem_array_global` (`!indexes.empty()`, trap 4), `main`'s loop places on the model of 22789 and 22836, an atom-held global elsewhere. **G2-4** `owns(g)` and `reads(g)`; the contract reads through `contract_row`, `elem_base_key`, `same_elem_base` and `C` 4159 with every index. **G2-5** the whole argument and a row as an argument. **G2-6** `static` locals | `program_start`'s groups with three binders and with a matrix leaf of an element, tied to the witness; a `static` local's rows; the global contract reads | `tests/memory/matrix_depth3_global*`, `matrix_depth3_member_global*`, `…_static*` (cap 32), mirroring `matrix_global{,_seq,_wf}.c`, `matrix_loop_global*.c` and `array_rows_struct_elem_{global,global_wf,static,start,loop_global}.c`: initial values with C's zero fill and a wrong-value twin per shape, `main` and a function under `owns(g)`, each index outside, a pointer cell's two escape directions; Flips G2 |
| **G3** | `kOpenDepth3Member` (`E` 10519, used at 29396); a member designator for such a member (0043's); `value_depth_closed` re-read for both structures | **G3-0 traps:** `row_whole_argument`'s `MemberAddr` root test extended to a structure object's cube member and member array of `W` until G3-4; `struct_lens` and `part_leaves` loud for a cube member (traps 3, 5). **G3-1** `C` 473–476, 851–853, 871–882, 4735–4777. **G3-2** `L`: `alloc_struct_method` (a cube branch beside 1773; the `W` branch at 1737 on `elem_leaves_deep`), `alloc_struct_site`, `struct_lens`' nested facts, `object_leaves`, `leaf_arrays`, `array_leaf_start_rows` (a structure global with such a member). **G3-3** atoms `owns(*p)`, `owns(p->c)`, `reads(…)` with their array parts; `member_of_member_elem`, `pure_member_root`; the structure loop places 22871 and 22919. **G3-4** the whole argument and a row as an argument. **G3-5** question 348's positions and the value positions still reject, each with a case | `alloc_struct_struct_*`'s clause sets with a cube member and with a member array of `W`; the structure atoms' array parts with three binders; a structure global's group | `tests/memory/matrix_depth3_in_struct*`, `matrix_depth3_member_in_struct*` (cap 32), mirroring `matrix_member{,_cell,_nested,_seq,_split,_wf}.c` and `array_rows_struct_elem_member{,_atom,_invariant}.c`: a local, a global and a pointer under `owns(*p)` per shape, each index outside, the member FIRST and after a scalar, a nested holder; 348 pin rows for `struct K` and `struct T`; Flips G3 |

**Audit rounds A-G2 and A-G3**, and **lint round L-G** on the lint as it stands at the last joined snapshot
of each session that built a slice of Part G (section 3, item 8: before that session's last commit). A-G2: the trusted `program_start` group (unsatisfiable; a (receiver,
field) pair given twice; a fact not true of C: the zero rest over the wrong cells, linkage); traps 3, 4 and
6; an initializer that elides braces across a row or a matrix; a pointer cell's escapes; the `GlobalAddr`
branch; two globals of two shapes in one `main`. A-G3: the allocation's clause sets (two members of two
shapes; the member first); `struct_lens` against the allocation; `owns(*p)` beside `&p->c[i][j][l]` and
beside a matrix passed whole; that neither structure can be a value; 348's positions; question 392's
family. L-G: every admission of Parts G against real text, the batteries reproduced, 357's boundary.
**Commit 3 (G2). Split point 3. Commit 4 (G3). Split point 4.**

### Part M — a matrix of structures (not run from this plan since the amendment of 2026-12-01: M4.5e4)

**It starts with P85 and S49** (il-analyst, lane `il`; the test-mutator measures P85 (b)'s compiler cells).
Each result is a paragraph in the chapter `## M4.5e1e2` of `internal/il-inventory.md`; S49's fixtures are
kept under `tests/viper-smoke/` only if a row's table says so, otherwise their summary is the paragraph.

| P85 (the front end alone, both modes; every claim with its `--il_display` or `--cerastes_walk` excerpt) | Expected | Otherwise |
|---|---|---|
| **(a)** `struct P m[2][2];` and `m[i][j].x` | an array of an array of the structure; a field selection over two subscripts, as `v[i].x` over one more subscript | the advisor |
| **(b)** initializers: fully braced; a row's elements with their braces elided; the whole list flat; `{0}` and `{{0}}`; a short list; in static storage too. The compilers' cells (clang and GCC, `-Wall`, `-Wmissing-braces`) for each spelling | the constants nest as P83 (b) found for an array of structures, one level deeper, and item 16's measured elision rule decides each spelling as it does for `struct P v[N]`: the encoder's existing deep initializer reads them | a spelling the IL does not show as the compilers read it is rejected (`unsupported_expression`), pinned (M8); never guessed |
| **(c)** the parameter spellings `struct P a[][2]`, `struct P a[2][2]`, `struct P (*a)[2]`, and through `typedef struct P prow[2];` | one adjusted pointer to the row's array entry, the bound readable as written (P83 (d), P84 (b)) | the spellings that differ stay rejected, pinned (M8) |
| **(d)** a row passed to a pointer parameter (`f(m[i], 2)` with `struct P *p`) and `&m[i][j]` | `array_to_pointer` over the subscript; an address of the element | the form stays rejected, pinned (M4.5e2) |

| S49 (hand-written Viper, at most 16 fixtures, each alone through Silicon in lane `il`; a positive, a wrong twin and where it says so a vacuity twin) | First form passes, under 30 s | 30 to 120 s | Fails, `qp.not.injective`, or over 120 s |
|---|---|---|---|
| **(a)** the trusted allocation of section 7 with its zero fill; `m[i][j].x` read and written; each bound; the scope exit; **a vacuity twin** (`assert false` after the allocation must fail) | built as written (M1) | built; M1's tests use `[2][2]` and two-leaf structures | the flat form of the length facts once; then **stop: the owner** (M1 is protected) |
| **(b)** a row `m[i]` passed to a callee with `owns_range(p, C)` over structures; the caller's rows; an alias twin (`f(m[0], 2, &m[0][1].x)`) | built (M1) | built, the test shaped small | a row as a range argument stays rejected, pinned (M4.5e2) |
| **(c)** a row parameter: `owns_range(a, n)` over rows per leaf with two bound variables; the contract read `a[e][e2].x` with `f__wf`'s ghost keyed by both indexes and the path; a caller with a local matrix; two ranges, the pairing by first cells | built (M2) | built; the pairing tests shaped small | the advisor (the default: the row parameter is built without two places in one contract, pinned M4.5e2) |
| **(d)** a global: `program_start`'s group per leaf with two bound variables, initial values, `main` reading and writing | built (M3) | built | the flat form once; then the advisor (the default: static storage stays rejected, pinned M4.5e2; **the owner is told**, since 411 asked for every storage) |
| **(e)** a member `struct T { int k; struct P m[2][2]; }` under `owns(*p)`: the length facts and the rows per leaf | built (M3) | built | as (d) |
| **(f)** a loop over the rows and cells with one place per leaf and an invariant read `m[e][e2].x` | built (M1) | built; one loop per function in the tests | loops over a matrix of structures stay rejected, pinned (M4.5e2), with the advisor |

| | edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|---|
| **M1** locals | the gates `array_vtype` 712–723 and 733–739 opened for an automatic local (a `DepthSite`-style switch per position: local, row parameter, static, member; the others closed); the typedef'd row at 706–710; `matrix_initializer`'s deep path and item 16's elision as P85 (b) decides; the element's whole-value positions (trap 6: built by item 12's rules, with `whole_value_too_deep` unchanged); the rejected types of section 7, each with its text | **M1-0 traps:** `row_whole_argument` tests the cell type (trap 5); `global_facts`, `struct_lens` and `prologue` loud for a row of structures (traps 1 to 3; trap 3 first confirmed by a case that would lose a check). **M1-1** the new leaf type and its slot, permission and suffix helpers; `C` `local_matrix_type` and `automatic_array_reason` for a row of structures (locals only). **M1-2** `array_alloc_method` and `array_alloc_site` (the trusted pair of section 7), `array_scope_exit`. **M1-3** reads, writes, `&m[i][j]`, the element copy through `struct_store`, sequencing keys. **M1-4** a row as a range argument (S49 (b)): `call_atoms`, the call accesses, `site_fields`, `overlap_pairs`, `arr_disjoint`. **M1-5** loops (22780–22870), `split_candidates` (trap 4), invariant reads. **M1-6** the question-392 family | the allocation's and zero fill's clause sets by generated sets (the nested length facts; a leaf row per (receiver, field) with two binders after a member-0 step); the scope exit tied to the allocation; loop rows | `tests/memory/matrix_of_struct_*` (cap 32): reads and writes, each index outside, initializers per P85 (b) with C's zero fill and wrong-value twins, the element copy and `i == j`, `&m[i][j]` passed to a structure callee, a row to a range callee with its alias twin, a loop, sequencing; a nested element structure; `bool`, enumeration and pointer leaves; pins for the rejected types; Flips M1 |
| **M2** the row parameter | `row_pointer_vtype` 588–594 opened; the spellings per P85 (c); `check_array_parameter_declarations`' inner bounds; the read-only-so rule, `sizeof`, markers and `restrict` as item 13 has them for a row parameter; the witness's entry for a pointer to a row of structures is the il-analyst's | **M2-1** `C` `row_param_type`, `accepted_pointer`, the three positions. **M2-2** ranges over rows of structures: `range_atom_value`, `range_rleaves`, `range_places`, `range_returns`, `range_covers_cell`, `elem_holds_field`, `same_type`. **M2-3** the contract read `a[e][e2].x`: `contract_row`, the key with both indexes and the path, the tie under `reads_range`. **M2-4** calls with a local matrix and a forwarded parameter (the whole argument, now with the cell type equal), returns, two places in one contract (first-cell pairing). **M2-5** loops over the range. **M2-6** the witness's entry (section 7) | range rows over rows of structures (two binders and the leaf), the length fact of a row parameter of structures, tied to the witness | `tests/memory/matrix_of_struct_param_*` (cap 28), mirroring `array_rows_param*`: the spellings, `owns_range` and `reads_range`, contract reads with `old`, calls, returns, the alias traps and two overlapping ranges, a loop, the pins of the read-only-so rule; Flips M2 |
| **M3** static storage, members | the static and member switches; `read_deep_array_global_init` and the static-local path; `struct_info` for a member; the value positions of the holder rejected (section 7) | **M3-1** `C` 796–798 and 473–476 for a row of structures; initial values per cell (trap 3 built, not only loud). **M3-2** `array_global_start_rows`, `global_facts`, `prologue`; `main`'s places; `owns(g)`, `reads(g)`; the contract read `g[e][e2].x`. **M3-3** `alloc_struct_method`, `struct_lens`, `object_leaves`, `leaf_arrays`; the atoms' array parts; `p->m[i][j].x`; 348's positions reject the holder. **M3-4** the whole argument from a global and a member | `program_start`'s group per leaf with two binders; `alloc_struct_struct_*` with such a member; the atoms' parts | `tests/memory/matrix_of_struct_global*`, `…_static*`, `…_in_struct*` (cap 28): initial values (a wrong-value twin; zero fill; linkage), `main` and under atoms, a member in a local, a global and behind a pointer; 348 pin rows; Flips M3 |

**Audit rounds A-M1, A-M2, A-M3, and L-M.** A-M1: **the trusted allocation's text** (unsatisfiable; a pair
given twice; a fact not true of C; two types sharing a method) **and S49's fixtures against it**; the address
of `m[i][j].x` (each bound against its own block; a key or a ghost that drops an index or the path); traps 1
to 6; an initializer spelling read differently from the compilers; the element copy; a row passed to a range
callee that keeps one element; every rejected type of section 7 actually rejected, in both modes. A-M2: the
three positions of `Ptr(Array(Struct))` and nothing else; an inner bound not read as written; a range whose
count the inner bound does not match; the contract key; the pairing by first cells; a row parameter
forwarded; the witness entry. A-M3: the trusted `program_start` group; trap 3 (an initializer cell never
checked); the member's length facts against the allocation; that the holder is never a value. L-M: as L-G.
**Commit 5 (M1). Split point 5. Commit 6 (M2). Split point 6. Commit 7 (M3). Split point 7.**

### Part F — quantifiers and `pure` applications (not run from this plan since the amendment of 2026-12-01: M4.5e3)

**It starts with S50** (il-analyst, lane `il`; at most 8 fixtures; S48 (j)'s three are the base).

| S50 | First form passes, under 30 s | Otherwise |
|---|---|---|
| **(a)** two leaves under one binder (`p[i].x >= 0` and `p[i].x <= p[i].y`) in a `requires` and an `ensures`, with `f__wf`'s variant M and one ghost per leaf; a twin in which a shared ghost would verify a wrong `ensures` | built (F1) | one leaf per body is built; a body that reads two leaves is rejected (`forall_function`), pinned (M4.5e2), with the advisor |
| **(b)** a leaf class in a loop invariant: the split per conjunct with the framing, bound and flag rows of 0061 items 8 to 10 against the leaf's range place; a fill over structures | built (F1) | the advisor (the default: contracts and `check`s only; the loop form pinned, M4.5e2; **the owner is told**) |
| **(c)** a member array as the argument: the block-term trigger in a contract under `owns(*p)`; the bound local in a `check` and an invariant; a read past the bound | built (F2) | the advisor |
| **(d)** a global array in a contract under `reads(g)`: the trigger over `loc(GB_g(), q)`; of structures, with a leaf | built (F3); the form over structures built if its fixture passes, else pinned (M4.5e2) | the advisor |

| | edg-backend | il-analyst | lint-owner | test-mutator |
|---|---|---|---|---|
| **F1** members under the binder: **F1a** is the encoder's contract gates with F1-0 to F1-2; **F1b** its loop and `check` gates with F1-3 and F1-4 | `read_forall_function` 14896 (a pointer to a verified structure of scalar leaves); `contract_element_address` 1601; `subscript_address` 2080 and 2100 with `struct_range_carried` (a `ForallArg` resolved to the site's argument first); `contract_struct_element_base_ok` 12963 and 13066; `forall_body_ok` 14941 and `forall_loop_body_ok` 15011 (`MemberAddr` over the indexed element); the class walkers 14661, 14687, 15073, 15104 with the path; `reject_marked_read` kept | **F1-0 traps, before any gate:** the key (argument, offset, path) through `C` 2830, 2922, 2949 and `L` 11126, 11217, 11256 (trap 4); ghosts per (root, path, state) with `wf_hvq_` and `hvq_name` (trap 1) and fact (c) (trap 3); `marked_reads` sees `MemberAddr` chains (trap 8); each with a case, the shared-ghost case first. **F1-1** `C`: the whitelist 3807, the `Deref` rule 4131, the contract root 4560 and 5130 for a `ForallArg`. **F1-2** contracts: `forall_expr` and `trigger_of` with the leaf's receiver (trap 5), `contract_read`'s class branch and structure-element branch (11926), the binder exclusions 12010 and 12061 replaced by the syntactic rule (trap 7), `f__wf`. **F1-3** loops and checks: `fq_loop_read`, `fq_check_rows`, the `inv_*` exclusions, `split_invariant`. **F1-4** nested member steps (`v[i].t.x`) and a local array of structures in a `check` | the user-quantifier trigger with member steps (`quantifier_problem` 8378), `wildcard_row_problem`, `wf_fact_verdict` (a ghost's name with a path; (a) and (c) per leaf), `HVQ_TAIL_RE`, the ghost domains; **the battery over `f__wf`'s facts** | `tests/memory/forall_struct_*` (cap 30), mirroring `forall_fill_range.c`, `forall_check_owns_range.c`, `forall_neighbours.c`, `forall_set_one_old.c`: a fill over structures with its invariant (twins `invariant-preserved`, `postcondition`), a `check` over a local array, two leaves in one body per S50 (a), `p[i ± 1].x`, `old`, an unframed read (`permission`), the positives beside the three false-alarm pins; Flips F1 |
| **F2** a member array as the argument · **F3** a global array in a contract | `reject_named_array_in_contract` 1233 (lifted for a member of scalars with a pure chain, and for a global in a contract); `application` 8049 (the member decay and `GlobalAddr`; the dead code at 8152 removed); `forall_base_ok` 14525; `forall_site` 15287–15355; the generated qualification cast peeled; the texts that stay, re-pointed (section 5.4) | **F2-0 trap:** a non-formal argument is never read through `->index` (trap 2): loud first, with a case. **F2-1** `C`: `array_of_named`, `forall_loop_base` 2772, `apply` 5888. **F2-2** the member array in a contract (its block term; framed by `owns(*p)` or `owns(p->a)`); in code through its bound local (22880–22935), with a bound row (trap 6: `is_named_array`). **F2-3** applications: `apply_frame` 28554 (a site with a path), `apply_inv`, `apply_check`, `wf_keep_facts`. **F3-1** the global's block term and trigger, ghosts keyed by the global, `owns(g)` and `reads(g)` framing; of structures per S50 (d) | the block-term trigger, the member block grammar in user quantifiers, ghosts rooted at a global, the `pure`-function rules for such arguments (`hva_fact_problem`) | `tests/memory/forall_member_*`, `pure_member_*`, `forall_global_contract_*` (cap 24): `(f, p->a, 4)` under `owns(*p)`, `(f, s.a, 4)` in an invariant and a `check` (twins `precondition`, unframed `permission`, past the bound `out-of-bounds`), `sum(p->a, 4)` in an `ensures`, `first(g, 4)` in a `requires`, a global under `reads(g)`; the pins that stay (`p->q->a`, a row, a second index, a member array of structures); Flips F2 and F3 |

**Audit rounds A-F1a, A-F1b and A-F2, and L-F with the pages.** A-F1a: **traps 1 to 4 first** (a wrong
`ensures` that verifies through a shared or mis-rooted ghost; a class whose trigger or framing names another
leaf's place); a leaf read under the binder without an atom that covers it; the marked rule; a body with two
leaves and arithmetic across them (0061's multi-class limits unchanged); that loops and checks still reject.
A-F1b: the loop rows of 0061 items 8 to 10 per leaf (a conjunct framed by another leaf's place; a bound or a
flag row missing for a leaf; an invariant that survives a write to the leaf it reads); a `check` over a
local array of structures; nested member steps. A-F2:
trap 2 (an argument that is not a formal taking a formal's ties); a member-array or global argument read
without a covering atom, or past its bound; an application whose callee's `requires` is not discharged; the
peeled cast; the forms that must stay rejected. L-F: the quantifier and ghost rules against real text, the
battery over `f__wf`, and the pages' and the tutorial's statements about what is checked and what is trusted.
**Commit 8 (F1a). Split point 8. Commit 9 (F1b). Split point 9. Commit 10 (F2 and F3).** Between F1a and F1b
a quantifier over a member is accepted in contracts and still rejected, with its pins, in loop invariants and
checks.

## 9. Order of work, split points, cuts, sessions

**Order, since the amendment of 2026-12-01:** Step 0; Part W; the close-out. (As written it went on: G1; G2; G3; P85 and
S49; M1; M2; M3; S50; F1a; F1b; F2 and F3. Those are M4.5e4 and M4.5e3 now, each from a plan of its own.)
Within a slice the
il-analyst's sub-steps run in the order written; edg-backend and the test-mutator work ahead (section 2); the
lint-owner follows each snapshot (section 3). **The close-out, whatever commit is the session's last:** the
doc examples (test-mutator); the pages (orchestrator, drafted during the waits); `internal/encoding.md` and
the developer guide's trusted-method list (edg-backend); the amendment lines in the records the built items
amend; the last audit's fixes in one batch; the closing short read of what changed after the last round; the
preflight; advisor checkpoint 5; the box check; the session's new tests once on the Mac; record 0064
accepted for the items built; `internal/pending/m4.5e1e2f/`; status, handoff, `plan.md` (since
the amendment of 2026-12-01: M4.5e1e2's Done row, because Part W is its last session; the handoff says that a planning
session for M4.5e2 is next).

**Since the amendment of 2026-12-01 there is one commit and no split point to decide:** Step 0 (1 h), Part W (3.5 h),
the close-out (3 h). The table and the rule below are kept as written for the plannings of M4.5e4 and
M4.5e3. In this plan's session they decide nothing, except that the owner is asked if Part W itself would
pass the cap, and that the orchestrator still logs the sizes and the hours after Commit 1.

**Split points** (question 310). After each commit the orchestrator writes into its log `git diff --numstat
<base> -- src/ include/` without the self-test cases against section 1's sizes, the hours used, and the next
slice's estimate from this table (hours with all four agents working, tests, lint and its audit round
included; add a third outside the window):

| Step 0 | W | G1 | G2 | G3 | P85, S49 and M1 | M2 | M3 | S50 and F1a | F1b | F2 and F3 | close-out |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 (0.75 in a later session) | 3.5 | 3 | 3 | 3 | 4.5 | 3 | 3 | 3.5 | 2.5 | 4 | 3 |

**The next slice starts unless hours used + its estimate + the close-out would pass twelve;** otherwise the
session closes at this commit. The decision and its numbers go to the advisor (checkpoint 3) and into the
status entry; the owner is not asked. **The owner is asked** only if a slice already begun would pass the
cap, or if the orchestrator's own context will not carry what is left of it. Expected by these numbers:
**(1)** W, G1 (10.5 h); **(2)** G2, G3 (9.75 h); **(3)** M1, M2 (11.25 h); **(4)** M3, F1a (10.25 h); **(5)**
F1b, F2, F3 (10.25 h). **The next session** runs from this same plan, started
with the same command and `M4.5e1e2, what is left, from Part <X>
(.claude/plans/m4-5e1e2f-arrays-of-structures.md)`; the closing session writes its branch, worktree and build
names into handoff §2 (`m4.5e1e2g-…`, then `h`, `i`, `j`; the same lanes) and it runs Step 0 on the new base.

**Fail closed between slices.** What a later slice lifts is rejected by the encoder at its C line and
refused by `check.cpp`, with its pin. A session that closes at a split point leaves the later slices' pins
as they are.

**Cuts.** A cut is taken only by a table of section 8 or on an audit finding with the advisor; **time is never
a reason** (a slice that does not fit moves whole to the next session). The tables' "pinned" branches are the
pre-agreed cuts. Beyond them, in this order: (1) question 397's admission; (2) `owning(n)` at three
dimensions; (3) the typedef'd row spellings of a matrix of structures; (4) a global array of structures as a
quantifier's argument (F3's second form); (5) nested member steps under the binder (`v[i].t.x`).
**Not cut without the owner:** Part W; G1, G2 and G3 with calls, loops and the alias traps; a matrix of
structures as a local, a row parameter, in static storage and as a member (411); F1a, F1b, F2 and F3 (Part F
has moved through five sessions). **Since the amendment of 2026-12-01: the owner moved Parts G and M to M4.5e4 and Part F
to M4.5e3 (handoff §8, question 420). They are not cut, and M4.8 needs both rows. Of this list only Part W
is this plan's.**

## 10. Tests

In `tests/memory/`, negatives in `tests/memory/negative/`, `.c` in `c23, c++20` unless a row is one mode's;
each positive has a twin failing for one reason at one line. **Caps** (audit-requested files on top): W 6, G1
28, G2 32, G3 32, M1 32, M2 28, M3 28, F1a 16, F1b 14, F2 and F3 24: **240 in all.** **Since
the amendment of 2026-12-01 only W's cap of 6 applies.** The families and their models are
in section 8's test-mutator column. For every slice:
- one positive and one error twin per rule of the record's item, one pin row per rejected form of section 7;
- the alias traps and the question-392 probes of the slice as tests where the audit round's probes pass;
- section 3's item 6 shapes every program; the first run of each file is timed (section 4, rule 3);
- names never collide with `matrix_struct_*` (structures with a matrix member).

**The VIR self-test:** the session's cases in `src/viper/selftest_cases39.inc` (a later session: `40`, `41`,
…), one `#include` and one `define_*` call per group; `VIR_CASES_MIN` (`scripts/check.sh`, edg-backend's) is
3631 at the base and is set to the final count in each session's preflight. A case that pinned a refusal a
slice lifts is removed or re-pointed **by name in the il-analyst's report** (Flips S).

## 11. Flips (pre-approved with this plan; any other changed outcome goes to the owner)

Step 0's R1 checks each row on the frozen build before anything is touched. In a file with several rows a
lifted row keeps its line with a comment in place of its lost `expect:` line, and the lifted construct gets a
positive of its own with an error twin; **a pin file whose rows are all lifted is deleted** (404). Paths are in
`tests/memory/negative/`.

**Since the amendment of 2026-12-01 only Flips W is pre-approved for this plan's session.** The entries for G1 to G3, M1,
M2 and F1a to F3 below are not flipped by it; they are the lists the plannings of M4.5e4 and M4.5e3 start
from, to be checked against the tree again then.

- **W (the owner, 413).** The `.vpr` of every existing program whose methods have a structure-pointer formal
  or result, or whose `program_start` holds a structure global, changes by the head-line comment; no `.map`
  changes; no test's outcome changes. The lint self-test's tests that pinned "a unit with two global arrays
  of structures of two element types is refused" become positives, by name in the lint-owner's report; the
  fixtures under `scripts/testdata/` gain their head comments.
- **G1:** `array_rows_param_depth3_reject_struct_elements.c` L39 (`unsupported_annotation`), L41 and L42
  (`unsupported_expression`). Self-test: `e1e2f_rej_wmat_pointer_to_structures_element` and
  `e1e2f_rej_wmat_contract_read_through_a_pointer` (`selftest_cases38.inc` 1107, 1120) become positives;
  `e1e2c1_rej_range_over_a_struct_with_an_array_member` (`selftest_cases36.inc` 867) is re-pointed to an
  element that stays refused (its member array holds structures).
- **G2:** `array_rows_param_depth3_reject_declarations.c` L17, L20 and L44 (`unsupported_type`);
  `array_rows_param_depth3_reject_struct_elements.c` L21 and L33 (`unsupported_type`), L26, L27, L34 and L35
  (`unsupported_expression`); after G1 and G2 that file has no row left and is deleted. Self-test:
  `selftest_cases37.inc` 682, `selftest_cases34.inc` 36, `selftest_cases38.inc` 1086.
- **G3:** `array_rows_param_depth3_reject_declarations.c` L23 and L27 (`unsupported_declaration`); the file is
  then deleted. Self-test: `selftest_cases37.inc` 688 and 705, `selftest_cases38.inc` 1096,
  `e1e2c2_rej_member_element_with_an_array_member` (`selftest_cases36.inc` 2657).
- **M1:** `matrix_struct_reject.c` L16. **M2:** its L21; the file is then deleted. Self-test:
  `e1e2e_rej_matrix_of_structures_local` and `…_parameter` (`selftest_cases37.inc` 712, 925); the case at
  `selftest_cases38.inc` 1064 (a matrix of structures inside an element) stays, re-pointed.
- **F1a:** `forall_reject_member_array_code.c` L52 (`forall_function`; a contract). **F2:** its L23 and L35
  (`unsupported_annotation`), and `struct_array_reject_annotations.c` L62 and L75. **F3:**
  `global_array_reject_expressions.c` L52 and L57. `forall_reject_member_array_code.c` is deleted when its
  three rows are lifted.
- **Stay rejected; only the message or the `Pins:` comment changes:** `array_rows_param_depth3_reject_literal.c`
  (M8, question 414); `matrix_depth3_member_whole_values_reject.c` (M4.5e2, 410);
  `array_rows_param_depth3_reject_pure.c`, `reject_pure_struct_pointer_parameter.c`, `forall_reject_e_global.c`
  and the rows of the files above that this plan does not lift; the guarded-range pins unless G1's table
  admits them (then 397's rows are lifted in the pins that hold them, each named in the status entry).
- **Re-expected from a rejection to an error, or from verified to anything:** none. If a slice's
  `rejections.py` run or a joined proof shows one, **it goes to the owner before it is touched** (invariant 1).

## 12. Docs (invariant 8; every example is a test)

**Since the amendment of 2026-12-01:** Part W adds no construct, so the user pages change only where they describe the
lint's tags; `internal/encoding.md` and the developer guide gain the witness comment as a tag the lint
reads. The page changes below for Parts G, M and F are those sessions'.

- **`memory.adoc`:** `#three-dimensions` loses its not-yet items slice by slice (G1 to G3) and keeps the
  whole-value, guarded-range and compound-literal limits with their sessions; a new subsection "A matrix of
  structures" after `#matrix-storage` (M1 to M3: the rows, the row parameter, the storages, what is
  rejected); `#quantifiers` and `#array-values` gain members under the quantifier, member arrays and global
  arrays as the argument (F1 to F3), and line 1256's not-yet sentence is rewritten; `#not-yet` updated in
  every session.
- **`annotations.adoc`** (`forall`, pure functions: the argument forms and the rejected ones),
  **`verifying.adoc`** and **`error-messages.adoc`** (the bound rows' words for a matrix of structures; no
  new category or tag).
- **The tutorial** (record 0049 item 4): "Arrays in aggregates" gains a matrix-of-structures example with
  Part M; `tutorial/arrays.adoc` gains "Facts about structures in an array" (a fill over structures with a
  quantifier over `p[i].x`) with Part F, and its "What is next" is rewritten.
- **`internal/encoding.md`** and the developer guide's list of trusted methods (the new allocation pair; the
  witness comment as a tag the lint reads); **`internal/il-inventory.md`**: P85, S49, S50.
- In `doc/`, C++ in prose is `pass:[C++]`.

## 13. Questions, stops, acceptance

**Every question goes to the advisor first** (the owner, 2026-11-25). An agent's question goes to the
orchestrator; the orchestrator states it to the advisor with the facts and a recommended answer, **saying
first whether the matter is fail closed or unsound**; the agent goes on with what the question does not
block. Questions are batched (section 2).
- **The advisor settles:** a choice inside the record's stated rules; a choice between fail-closed
  alternatives; test mechanics, message wording and a question-160 correction; a table's "the advisor" row;
  a cut on section 9's list; a split-point decision; whether a slow test is restructured or moved.
- **Goes to the owner, and the work it blocks waits:** an `expect:` change outside section 11 and question 160
  (invariant 1); **any existing program's Viper or map changing, other than Flips W**; a golden changing; a
  cut that section 9 protects or that is not on its list; a table's "the owner" branch; a soundness finding
  with no fail-closed fix (a wrong program verified; a trusted method the auditor does not accept); **any
  edit that would loosen an amount, guard or kept-flag rule of the lint** (357's boundary; the lint session's
  matter); a fifth agent; a slice already begun that would pass the cap.
- **Each answer the advisor settles is logged** in `internal/handoff.md` §8, numbered from 429 (since
  the amendment of 2026-12-01: 420 to 428 are the re-plan's), the soundness
  statement first, the answer taken, the alternative. The status entry lists them.
- **While the owner is away** a question that is the owner's waits and the session goes on with everything it
  does not block. The overnight rule (build the fail-closed recommendation and log it) applies only if the
  owner gives it for that session.
- **A soundness finding that is not of this plan's parts** is reported at once, gets a fail-closed fix if one
  exists, and is the owner's otherwise; one fix cycle: a second finding in the same rule after its fix goes
  to the advisor with "reject the construct" as the default.

**Other stops:** an exit 3 or a time over 120 s not settled within its slice; a second failure of a joined
proof on the same cause; a denied permission (the action is not retried or worked around; it is reported).

**Acceptance, per session.**
- The preflight, once, after the last audit's fixes. Advisor checkpoint 5.
- `CERASTES_LONG=1 scripts/check.sh` **once**, after the last code change, on the box (the branch as a git
  bundle into `~/cerastes-s8/p-ubuntu-26.04`; 24 jobs with the lanes idle, or 32 inside the window): green. If
  the owner ends the session before it, status says "not run" in its first line.
- Record 0064 accepted for the items built, with P85's, S49's and S50's rows in its table when they ran (since
  the amendment of 2026-12-01 none of the three runs in this plan's session).
- The status entry (sizes against section 1, the hours per step, the deviations, the corrections under
  question 160, each cut and split taken, each advisor-settled question, each case re-pointed, every run
  outside section 4's table, the number of advisor calls) and the handoff with its "Questions for the owner"
  section, each question saying first whether it is fail closed or unsound and naming the session that fixes
  it. Commits stay local; the owner pushes.
- **When Part W has landed** (since the amendment of 2026-12-01; it read "When Part F has landed"): `plan.md`'s Done row
  for M4.5e1e2, and in the handoff the next session: a planning session for M4.5e2 (`plan.md`, "The order of
  what is left"; the lint session of 409 and 408 and M4.5e1f may run at any time).

## 14. Briefings (the orchestrator sends these; `<n>` is the report's number)

A briefing is all an agent knows. Each is sent as written, the bracketed parts filled in; a later task goes
to the same agent in the short form of 14.7. A fresh instance of a role gets its briefing again with "You
continue from `build/m4.5e1e2f/<role>-state.md`; read it first" and the last snapshot's name in place of the
first task. Every briefing as sent is saved under `build/m4.5e1e2f/briefings/`.

**14.0 The common block** (the first paragraphs of every briefing):

```
You are one agent in an execution session of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon
-> Z3). The session continues M4.5e1e2 (arrays whose elements are structures or arrays). What is left: a type
witness in the emitted Viper for the lint (Part W); three-dimensional arrays under a range over structures,
in static storage and as members (Part G); a matrix of structures (Part M); quantifiers and pure applications
over structure members, member arrays and global arrays (Part F). This session works on: [the slices].
[Since the amendment of 2026-12-01 the slices are Part W only; Parts G, M and F are later sessions' with plans of their
own, and nothing of them is built, probed or flipped here.]

Work only in the worktree .claude/worktrees/m4.5e1e2f (branch m4.5e1e2f-arrays-of-structures); name it in every
command, because a shell `cd` can leave it. The plan is .claude/plans/m4-5e1e2f-arrays-of-structures.md. The
design is internal/decisions/0064-arrays-of-structures-and-arrays-of-arrays.md: where the plan and the record
differ on a rule, the record wins and you tell the orchestrator. Read CLAUDE.md, the plan sections and the
record items named below before you change anything. Line numbers in the plan were read at commit 2e622c8f;
find each function by name before you edit it.

A wrong program reported as "verified" is the worst outcome this project has. Where the record does not state
a rule, do not choose one: ask. A construct the record does not accept is rejected with a diagnostic at its C
line, never approximated.

Rules for every agent in this session:
- Edit only the files listed as yours. A change you need in another file goes to the orchestrator.
- A question goes to the orchestrator. Give the facts and what you would do, say first whether the matter is
  fail closed or unsound, and go on with whatever the question does not block.
- Tests run on the x86-64 box only (matt@clang4.cpp.al), in your lane, and only the runs the plan's section 4
  lists for you. Time every new test at its first run and report the time. Run nothing on a build that a
  queued fix will replace.
- THE BOX RULE (plan section 4): outside 21:00-05:00 UTC everything this session runs on the box together
  uses at most 24 jobs. Your lane has a job count; scripts/box_lane.sh applies it. Never pass a larger -j or
  CERASTES_JOBS yourself, never start a second run beside your first, and never run in another lane.
- Every shell call that uses scripts/box_lane.sh starts with `. build/m4.5e1e2f/box.env &&`. The lanes are
  ~/cerastes-e1e2/{base,il,edg,work,lint,audit}. Other directories and containers on the box are not yours.
- Build on the Mac through `lockf build/m4.5e1e2f/build.lock cmake --build build/cmake`, and in your lane with
  scripts/box_lane.sh. The Mac compiles; it runs nothing.
- A snapshot shipped to a lane gets a name never used before (refs/tmp/e1e2f-<role><nn>). After a ship,
  `git status --short` in the lane must be empty before the lane's result counts.
- Keep build/m4.5e1e2f/<role>-state.md current: what is done, what is in progress, which files you hold, the
  exact next step. A fresh instance may have to continue from that file alone.
- Write every report to build/m4.5e1e2f/<role>-report-<n>.md and return it too. Report what happened: a check
  that did not run is "not run", and a failure comes with its output. Say "read" for what you read and
  "ran" for what you ran.
- A script that writes tests or fixtures lives in build/m4.5e1e2f/ and is never run again once a file it
  wrote is in the tree.
- Tool code follows CLAUDE.md's style; format only your own files.
- Never edit an `expect:` line of an existing test, except the Flips of the plan's section 11.
- Do not commit; the orchestrator cuts every commit. No Claude attribution on anything.
- If a permission is denied, stop that action, do not work around it, and report it.
```

**14.1 edg-backend:**

```
[14.0]
Your role is edg-backend. Yours: src/backend/**, src/driver/**, the build system, scripts/box_lane.sh,
scripts/check.sh, the six box lanes with their job counts, the baseline, every composed snapshot, end-to-end
probe and joined proof (scripts/regen_vpr.py, scripts/vprdiff.py), internal/encoding.md and the developer
guide's paragraphs. Never yours: tests/, scripts/lint_*, scripts/testdata/, src/vir, src/viper. Your lane is
~/cerastes-e1e2/edg; you also build `work` for joined proofs, and nothing builds there during a run.

Read: the plan's sections 1 to 6, the rows of section 8 for [the slices], sections 9 and 11; record 0064
items 1, 2, 13 [and 14 for Part F; 17 for Part W]. [Since the amendment of 2026-12-01: items 1, 2 and 17.]

Task 1, Step 0 (plan section 6, item 2): box.env; scripts/box_lane.sh with a job count per lane and
`quota capped|window`, with its self-test; the lint lane; the base shipped to every lane; the baseline in
`base`; frozen binaries in `work`. Leave the earlier sessions' build/e1e2e-* directories in the lanes alone;
if the disk is too short, say what you would remove and wait. Report 1: the lanes, their job counts, `df -h`,
the round-trip time, the baseline's counts.

Task 2, [the slice]'s encoder half (your column of the plan's section 8). Re-read every position the gate
guards against the record before you open it; the gate stays closed in every snapshot but the composed ones.
Proof: your build; scripts/rejections.py --base differs only by the plan's section 11. Snapshot
refs/tmp/e1e2f-edg<nn>. Report: what you changed, the proof's output, any existing file whose outcome changed
that section 11 does not list.

Task 3, the end-to-end probe (plan section 3, item 4), when the orchestrator names the lowering snapshot:
compose it with yours, open the gate there, run six to ten single-file programs of the slice (both modes
where the program is valid in both) with `build/cerastes verify <file> --keep-vpr`, and report each outcome
with the path of its kept Viper for the lint-owner.

Task 4, the joined proof (plan section 3, item 7), when the orchestrator says both halves, the tests and the
lint are ready. [For Part W: the stripped comparison of section 8, then the new baseline.]
```

**14.2 il-analyst:**

```
[14.0]
Your role is il-analyst[, instance <k>]. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*,
lowered.*, emit.cpp, selftest.cpp, selftest_cases39.inc), and [P85, S49 or S50 under build/m4.5e1e2f/ with
its paragraph in internal/il-inventory.md]. Never yours: src/backend, tests/, scripts/. You are the only
holder of your files. Your lane is ~/cerastes-e1e2/il.

Read: the plan's sections 3, 4, 5.[n] and 7, and your column of section 8 for [the slice]; record 0064 items
2 to 5 and 13 [14; 17]; internal/pending/m4.5e1e2e/reports/il-analyst-state.md ("Facts the next instance must
not rediscover", the silent-site sweep, "Instance 4 summary") and its reports 6 and 7.

You work in proved sub-steps of 15 to 45 minutes, in the order the plan gives. Each ends in a snapshot ref
refs/tmp/e1e2f-il<nn> and a row in your state file's table with five conditions RUN: (a) the Mac compile and
the format check on your files; (b) the VIR self-test with 0 problems and its two counts; (c) the sub-step's
new cases through scripts/run_tests.py --expect-passed <n> in your lane, over a directory that holds exactly
those cases; (d) every older self-test output byte-identical to the previous snapshot's, or each difference
named with its reason; (e) one mutation of your new code that makes a named new case fail. Tell the
orchestrator each snapshot's name as it lands: the lint-owner and edg-backend work from it.

The first sub-step of the slice closes its traps (plan section 5, "Traps"): each site is built or made loud,
with a case that reaches it, BEFORE any refusal upstream is lifted. A new leaf shape is a distinct type,
never a flag on an older one. A case that pinned a refusal you lift is removed or re-pointed by name in your
report. Probe, with cases, the family of question 392: the array as the first member; two atoms of each kind
over two pointers; a call with two `reads` atoms; an unatomed pointer to the cell's type beside the object;
a pointer member in the structure.

[For P85, S49, S50: run the rows of the plan's table; every claim cites the file and an excerpt you produced;
say which branch of its table each row took; anything outside a table goes to the orchestrator and you do not
build on it.]

Report after each sub-step group the plan names (e.g. G1-2): the snapshot table's new rows, the cases added,
the sites you changed by function name, the sites you looked at and left with the reason, and your token
count if you know it.
```

**14.3 lint-owner** (spawned with the agent type `test-mutator`, named `lint-owner`):

```
[14.0]
Your role is lint-owner. Yours: scripts/lint_viper.py, scripts/test_lint_viper.py, scripts/testdata/**,
scripts/lint_mutate.py and scripts/lintcmp.py with their self-tests. Never yours: src/, tests/, any other
script. You are the only holder of the lint. Your lane is ~/cerastes-e1e2/lint.

The lint is an allow-list over the Viper the tool emits: it must refuse text the lowering should never
write, in trusted (bodiless) methods above all, since nothing else checks those. A rule that admits more
than the real text it was written from is a hole.

Read: the plan's sections 3 (item 5), 4, 5.1, 7 and your column of section 8 for [the slice]; record 0064
item 17, all of it ("The lint step as built" and the listed weaknesses); internal/pending/m4.5e1e2e/reports/
auditor-report-L3.md, -C4.md and -H5.md.

The boundary (question 357): you do not loosen any rule about an amount, a guard or a kept flag. If a real
text can only be admitted by such a rule, stop and report it; the shape is then listed as one the lint
refuses, and no test may hold it.

Task 1, Step 0 (first session only; plan section 6, item 4): scripts/lint_mutate.py and scripts/lintcmp.py
with self-tests, promoted from internal/pending/m4.5e1e2e/tools/; copy the kept audit corpora you need into
your lane; then the reference problem lines of the current lint over the regeneration, the VIR self-test's
output and those corpora. Before you begin Part W's lint, report the count the plan asks for: how many texts
in scripts/test_lint_viper.py and how many fixtures under scripts/testdata/ will need a witness entry.

The witness rule has no soft form (plan section 7): a group rooted at a formal, a result or a global with no
entry is refused, in a one-type file too. If keeping an old self-test text alive seems to need a fallback,
give the text its entry instead, or report it.

Task 2, [the slice]: as each lowering snapshot and each end-to-end probe lands (the orchestrator names
them), run the lint over its real text and write the rules of your column. Each rule's proof, all three
parts: a refusing twin on real text in scripts/test_lint_viper.py; scripts/lintcmp.py against the previous
lint (no real file newly refused; every newly clean line explained by the rule); scripts/lint_mutate.py over
the trusted methods and row groups the rule reads (no mutant clean that the previous lint refused; the
rule's own mutant classes refused; counts in the report). Report: each rule, what it checks and what it
does not, the three proofs' numbers, every admission by name.
```

**14.4 test-mutator:**

```
[14.0]
Your role is test-mutator. Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py and scripts/rejections.py with
their self-tests, the example files under doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*,
scripts/testdata/. You hold scripts/run_tests.py's runner in lane ~/cerastes-e1e2/work.

Read: the plan's sections 3 (item 6), 4, 10, 11 and your column of section 8 for [the slice]; record 0064
item 13 [14], the paragraphs of the slice.

Task 1, Step 0 (plan section 6, item 3): R1 and R3 on the frozen build. A row that is not what section 11
says goes to the orchestrator before anything is flipped.

Task 2, [the slice]'s tests, written ahead from the record. Register every `expect:` row in your report
BEFORE any run. A must-fail twin fails for one reason at one line, and you show that the same program with
the right value verifies. One function per expected error. Keep programs small: [2][2][2] cubes, zero-filled
arrays, one initialized object per function, two-leaf structures. After the end-to-end probe's outcomes
arrive, correct only a new file's program or, under question 160, its new expectation, and list each
correction. When the orchestrator says the joined build is ready and builds are held, run the slice's new
files once, timed; report every time over 60 s and stop at any over 120 s.

Never change an existing `expect:` line outside section 11. A file whose rows are all lifted is deleted; a
lifted row in a file that keeps others keeps its line with a comment.
```

**14.5 soundness-auditor** (a fresh instance per round; the orchestrator fills the brackets):

```
You audit one snapshot of cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3), read-only.
A wrong program reported as "verified" is the worst outcome; say plainly what you ran and what you only read.

The snapshot is [ref] in the worktree .claude/worktrees/m4.5e1e2f-audit and in the box lane
~/cerastes-e1e2/audit (built; drive it with `. build/m4.5e1e2f/box.env && scripts/box_lane.sh run audit ...`,
at the lane's job count: the box rule of the plan's section 4 binds you too; stop a probe that passes ten
minutes and report it as a timeout). Its diff against [base ref] is the round's subject:
[files and line counts].

Read first: .claude/plans/m4-5e1e2f-arrays-of-structures.md sections 5.[n], 7 and the audit list of this
round in section 8; record 0064 items [..]; the earlier reports build/m4.5e1e2f/auditor-report-*.md and
internal/pending/m4.5e1e2e/reports/auditor-report-*.md where the round's list names them.

This round, [name]: [the round's list from section 8, verbatim].

For every item give a verdict (holds / does not hold / not determined) with the probe or the lines behind
it. Then: any wrong program that verifies (with the program); any internal error; any rejected form that is
accepted; any trusted text that is unsatisfiable, states a pair twice or states a fact not true of C; what
you did not read. Mark each finding blocking, should-fix or note. Put your probe files under
build/audit-[round]/ in the lane and name them in the report; you cannot write into the worktree.
```

**14.6 The advisor's question form** (batched; one call may hold several):

```
Question <n> ([slice]). Fail closed or unsound: [one sentence]. Facts: [what was run or read, with paths].
The record says: [item, sentence]. Options: (1) [recommended], (2) [alternative]. What each rejects or
admits: [..]. Is this the advisor's to settle under the plan's section 13, and if so which?
```

**14.7 The short task form** (to an agent that already has its briefing):

```
Task <n> for <role>: [what], from snapshot [ref]. Read: [plan section, record paragraph]. Proof: [which of
the plan's proofs]. Report <n>: [what it must contain].
```

## 15. Inputs, what each session leaves, and this planning's questions

**Inputs digested here** (from `internal/handoff.md` §3, "From the fourth session …" and "From the third
session …", which this plan consumes): the method (section 3); the facts of the lowering owners' state file
(section 5.2; the il-analyst's briefing names the file); what the audits teach about the lint (section 3,
item 5; section 8's lint rounds); the costs (section 3, item 6); the listed limits of record item 13, which
stand; the should-fix items not taken (sixteen rows of audit A3's probes that are not tests: they stay
listed, test-mutator report 11 of the fourth session).

**What a session leaves:** the commits of its slices on its branch; record 0064 as amended and accepted for
the items built; `internal/pending/m4.5e1e2f/` (or `g`, …); the lanes at the last joined snapshot; a status
entry and a handoff from which the next session starts cold, naming the slice it starts at.

**This planning's questions** (handoff §8; 407 to 413 the owner answered in the dialog, section 1; the rest
are the planner's defaults, for review):
- **414** (fail closed: rejected). An array compound literal of arrays has no model at two dimensions either
  (`(int[2][3]){…}`); it stays rejected at every depth and is listed for M8. *Alternative:* a part of M4.5e2.
- **415** (no soundness content). "-j24" is read as the total across this session's lanes on the box, by the
  table of section 4, enforced by a job count per lane. *Alternative:* 24 per run, several runs at once.
- **416** (fail closed: rejections kept). Three texts in the tree name Part F for forms record item 1 gives
  to M4.5f1 (a `pure` function that reads a structure) and M4.5e2 (a second index or a row under a binder; a
  global or a member named inside the function's body): the record stands and the texts are re-pointed.
- **417** (fail closed either way). Question 397 is measured in G1 with a table: admitted only if the
  unchanged lint passes its Viper.
- **418** (no soundness content). Five sessions are expected for what is left; the old plan's Part F estimate
  was less than half of what the fresh survey measures.
- **419** (fail closed: rejections). In Part M these stay rejected for M4.5e2: an element with an array
  member, three dimensions of structures, a matrix of structures inside an element, a structure value that
  holds one. A global array of structures as a quantifier's argument (F3) is built only if S50 (d) passes.

## What the planning session did after approval (2026-12-01; no `src/`, no tests, nothing run on the box)

One commit on local `main` (no Claude trailer; not pushed), then the branch `m4.5e1e2f-arrays-of-structures`
and the worktree `.claude/worktrees/m4.5e1e2f` from it (source only):
1. this plan, saved here;
2. `internal/handoff.md`: §1 and §2 rewritten for an execution session; §3's two consumed blocks reduced to
   a pointer to this plan with what stays live outside it; §4's team rule; §8: the owner's answers of
   2026-12-01 and questions 407 to 419, with "Questions for the owner (after the planning of 2026-12-01)";
3. `plan.md`: the M4.5 paragraph and the M4.5e1e2 row; row S9 (the lint session); what this plan defers
   written into the rows of M4.5e1f (394), M4.5e2 (410, 412, 417, 419; "a matrix of structures" removed
   from it), M4.8 (393) and M8 (414); the start command and the auditor's model;
4. the descriptions of `.claude/agents/orchestrator.md` and `soundness-auditor.md` (their `model:` and
   `effort:` lines are the owner's commit `2e622c8f`);
5. `internal/status.md`: the planning's entry, above the fourth session's.

## Verification of this plan's own claims

- Each line number of section 5 marked ✔ was read against the tree at `2e622c8f` in this session; the others
  are the surveys' and are re-located by name before any edit.
- Every Flip of section 11 was read from the pin files' `expect:` lines today; Step 0's R1 runs them.
- End to end, each session is verified by its acceptance (section 13): the preflight, the one full check on
  the box, and the session's new tests once on the Mac.
