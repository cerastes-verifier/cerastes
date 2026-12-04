# M4.5e2, sessions 4 and 5: land Part C, record 0067, Part D narrowed, the sorts, H1 narrowed

Planned 2026-12-04 by the re-plan `.claude/plans/m4-replan-2-efficiency.md` (the owner: "Follow your recommendation
for each of the 4 decisions and re-plan"), and checked by a cold read (30 findings, all taken). **This file replaces
`.claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md` for everything after session 3**; that plan stays the
record of sessions 1 to 3 and is cited below only by heading or line. Record 0065 is the rule text (item 1 as amended
on 2026-12-04 first); record 0067 is the lint's.

**Sessions used: 3 of 5 planned for the row** (`plan.md`, "Against depth", rule 3). This plan's estimate for what is
left: sessions 4 and 5, likely one more; so 5 (6).

## 0. Start (session 4)

- **Command:** first check `git -C /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3 rev-parse HEAD`
  equals `git -C /home/mborland/Documents/cerastes/cerastes rev-parse main` (else the worktree still has the old
  orchestrator file and `plan.md`); then
  `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3 && claude --agent orchestrator --model opus --effort xhigh`,
  first message `M4.5e2, session 4, from Step 0 (.claude/plans/m4-5e2-remaining.md)`.
- **Read at start (about 70 KB):** this plan; `internal/handoff.md`; record 0065 item 1 with its 2026-12-04
  amendment, the "As built (session 3)" paragraphs of items 7 to 10 and item 10's "Decided" paragraph (the rest of
  each item on demand), item 11 (X2's row), items 13 and 14; record 0067. Nothing else. `internal/notes/m4.5e2.md`
  holds sessions 1 to 3's notes: read a block when a step cites it.
- **Session directory:** `<session>` is `m4.5e2/s4`: the state log `build/m4.5e2/s4/orchestrator-state.md`, the
  agents' state files `build/m4.5e2/s4/<role>-state.md`, the reports `build/m4.5e2/s4/<role>-report-<n>.md`. The
  files directly under `build/m4.5e2/` are session 3's: never resume an agent from them.
- **Worktree and branch:** `.claude/worktrees/m4.5e2-s3`, branch `m4.5e2-s3` (session 4 continues in session 3's
  worktree because it holds Part C). Its working tree holds Part C, built, proved and audited, NOT committed: 179
  changed paths, exactly `internal/pending/m4.5e2/replan-2/wt-dirty-before.txt`; the same tree is the ref
  `refs/tmp/e2-wt09`.
- **If the working tree was lost:** in a worktree at the branch's tip, `git restore --source=refs/tmp/e2-wt09 --worktree -- src tests doc scripts internal/encoding.md`,
  then `git checkout HEAD -- scripts/edg_tree.py scripts/test_run_tests.py tests/README.md doc/modules/ROOT/pages/dev/edg.adoc doc/modules/ROOT/pages/dev/building.adoc doc/modules/ROOT/pages/dev/index.adoc`
  (record 0066 changed those six after the snapshot); check `git diff --quiet refs/tmp/e2-j46 -- src/` apart from the
  untracked `src/viper/selftest_cases43.inc` (`cmp` it) and that `scripts/lint_viper.py` equals `refs/tmp/e2-lint50`'s
  (md5 `83e29d5a801b5dd9519c329675e2460e`). Rebuild.
- **Where tests run:** this workstation (16 threads). The box only if its full-check setup is re-established first
  (`internal/notes/m4.5e2.md` says `run.sh check` no longer works) and `~/cerastes-s8/run.sh`'s `docker run` gains
  `--init` (it lacks it: the likely source of the thousands of zombie processes); box rule: at most 24 jobs outside
  21:00 to 05:00 UTC.
- **Builds:** `flock build/m4.5e2/build.lock cmake --build build/cmake` (`lockf` does not exist on this workstation).
  One build directory: S55 mutates Viper text and needs no build; no mutation table over `src/` is planned in session
  4 (one would need its own `-DCERASTES_OUTPUT_DIR` and bootstrap's other `-D` values: plan it first).
- **Advisor checkpoints:** after A1L's verdict (before Commit 1); at S55's branch; before Commit 5; before the close.

## 1. Scope, with each form's consumer

The consumer rule (`plan.md`, M4; decision 1). Evidence: `internal/notes/consumer-audit-2026-12-04.md`. **D2 and D3
are built under handoff §8's R1 option (1) unless the owner answers otherwise before D2 starts.**

| Item | What is built | Consumer |
|---|---|---|
| **C-land** | Part C as it stands (record 0065 items 7 to 10), question 532's three lint patch pairs, F1 by option (3) | M4.6's ports (`s + i` in specifications); the sorts |
| **X2** | question 343's explicit `permission` row (record 0065 item 11) for each structure-pointer MEMBER of a structure passed or returned by value (`takes((struct holder){&p[n], 0})`, today an internal error) | the owner's answer to question 499 ("Follow option 2") |
| **L** | record 0067: classification, `scripts/viper_mutate.py`, spike S55, the freeze | decision 3 |
| **S1** | the array insertion sort (`tests/memory/insertion_sort_array.c` and one wrong twin), sortedness only | the port replacing VeriFast's `insertion_sort.c`; question 462 |
| **S2** | a sortedness-only quicksort and its wrong twin | question 462 |
| **D2** | one local copy of a range parameter, `int *q = a;`, stepped by `q++` in a loop, read by `*q` (item 13, narrowed) | the tutorial's "Pointer arithmetic" |
| **D3** | `cerastes_old(a[k])` inside the `pure` function a loop invariant's `cerastes_forall` names (item 14, narrowed) | the tutorial's "An in-place loop" (`inc_all`) |
| **H1** (session 5) | `malloc(n * sizeof(int))`, `free` of the n-slot block, loops over it, in one function (items 16 to 19, narrowed) | the tutorial's "An array on the heap"; the merge sort |
| **S3** (session 5) | a sortedness-only merge sort with a heap temporary | question 462 |

**Not built (M8, fail closed, record 0065 item 1 as amended):** item 12, item 14's written range atom, a measure with a
pointer difference, item 15, items 20 to 24, `calloc(n, sizeof(T))` with its zero line. A form the work turns up that
is not in the table is pinned at once with M8 as its home (`.claude/agents/orchestrator.md`).

**Flips:** none beyond these. F1's pin, X2's twins and every sort are new files. D3 keeps the three
`tests/memory/negative/old_loop_invariant_reject_*.c` pins rejected; only their messages and `Pins:` comments may
change (handoff §4's pre-approval). No existing `expect:` line changes; if one would, stop and ask the owner.

## 2. Session 4

The serial path is about 9 hours WITHOUT the full check: Step 0 (0.5), C-land (3.5), X2 (1.5), D2/D3 (3.5); S1, S2 and
L run beside it. The full check took 1 h 40 min at 24 jobs on the box and has never been timed on this workstation's
16 threads. **Start the full check by hour 7.5** whatever is committed, so the session closes near hour 10; D2 and D3
will likely slip to session 5, and a part not committed by then waits for session 5.

### Step 0 (about 30 minutes)
1. The HEAD check of §0; `git status --short` equals `internal/pending/m4.5e2/replan-2/wt-dirty-before.txt`; rebuild;
   `build/cerastes-vir-selftest` states 4,079 lowering cases and 0 problems.
2. The baseline for C-land's proofs is session 3's, in `.claude/worktrees/m4.5e2-s3-local`: `build/e2s3-base/regen`
   (7,832 `.vpr`), `build/e2s3-base/vir`, and `build/e2s3-rejected-base.txt`.
3. Lane L and S1 start now, writing ONLY under `build/m4.5e2/s4/<lane>/` until Commit 1 exists; after Commit 1 they
   copy their files into the tree. S1 writes its tests now and runs them only on Commit 1's build.

### C-land: Commit 1, Part C (about 3.5 hours)
1. **532's patches** (lint-owner), from the worktree's root:
   `for f in amount amount-twins keepfact keepfact-twins appguard appguard-twins; do patch -p1 --no-backup-if-mismatch < internal/pending/m4.5e2/s3/lint/amount-patch/$f.patch; done`;
   then `python3 scripts/test_lint_viper.py` (1,613), `test_lint_mutate.py` (59), `test_lintcmp.py` (12).
2. **Audit A1L** (soundness-auditor, 60 minutes): `git diff aeffe16c -- scripts/lint_viper.py` with the six patches
   applied, the rules record 0067 puts in G first (keep facts, ties, amounts, the application guard's call-site gate:
   "it reads the atoms of the next method call anywhere later in the body", lint-owner report 8). This is the read the
   owner's "Admit" was given on (questions 532 and 534). A G rule found loosened is tightened before Commit 1.
3. **F1, option (3)** (record 0065 item 10, "Decided"): il-analyst corrects the comments (`src/vir/vir.h` L1234-1238,
   `src/vir/check.cpp` about L6480, `src/vir/lower.cpp` about L29700) and the checker's message for the cast form,
   and removes the dead branch of `mu_row` in `src/viper/selftest_cases43.inc`; edg-backend corrects
   `internal/encoding.md`'s phrase and raises `scripts/check.sh`'s `VIR_CASES_MIN` to the self-test's count;
   test-mutator pins `mu(a, (const int *)b, 3)` in a `check` and in a loop invariant (`tests/memory/`, the rows the
   checker reports, a `Pins:` comment naming M8); the orchestrator corrects record 0065 item 10's sentences "exactly
   what the base did not accept" and "Part C changes nothing" (and item 10's other uses of them), and item 13's "open
   with the owner" line to the owner's answer to question 460 ("Follow recommendation": option 1).
4. **Proofs:** `scripts/regen_vpr.py` into `build/m4.5e2/s4/regen` and `scripts/vprdiff.py` against
   `e2s3-base/regen`: only the files session 3's joined proof listed; `python3 scripts/rejections.py build/m4.5e2/s4/rejected-c.txt --base .claude/worktrees/m4.5e2-s3-local/build/e2s3-rejected-base.txt`:
   only session 3's 22 runs and F1's message change; the VIR self-test into `build/vir-selftest`: 0 problems; the two
   lint commands of `check.sh` over `build/m4.5e2/s4/regen` and `build/vir-selftest/*.vpr`: 0 refused; `check.sh`'s
   "lint" step alone (format, headers, doc examples, `mutate.py --validate`, `py_compile`: minutes); the F1 pin through
   `run_tests.py`.
5. **Audit A1** (30 minutes): step 3's `src/` diff and the pin.
6. **Commit 1** by an explicit list: every path of `wt-dirty-before.txt`, the patch targets, step 3's files, the F1 pin
   and record 0065 (`git add -- <paths>`; deletions staged here). Message "M4.5e2 session 4, Commit 1: Part C, pointer
   arithmetic in annotations (record 0065 items 7 to 10; question 532's lint patches; F1 by option (3))". Acceptance:
   no path of that list is left changed; files of lanes L and S1 are not in it. **Split point.**
7. **A new baseline at Commit 1** (edg-backend): `regen_vpr.py` into `build/m4.5e2/s4/base1/regen`, the VIR self-test
   into `build/m4.5e2/s4/base1/vir`, `rejections.py build/m4.5e2/s4/base1/rejected.txt`. Every later proof compares
   against it (session 3's base lacks Part C's 137 tests).

### L: record 0067 (lint-owner, beside C-land; about 4 hours)
1. **Classification** (record 0067 item 1). The unit is each function of `scripts/lint_viper.py` that can append a
   problem: list them first with `grep -n -E '^def (lint_[a-z0-9_]+|[a-z0-9_]+_problems?)\(' scripts/lint_viper.py`
   and state the count. Write `build/m4.5e2/s4/lint/lint-classes.md` (function, G or R, one line). **Audit A3** (60
   minutes): the classification, G first; no quantifier in an assumed position may be R.
2. **`scripts/viper_mutate.py`** (record 0067 item 2) from `lint_mutate.py`'s generator, with
   `scripts/test_viper_mutate.py` (a mutant that drops a known row of a fixture must be reported).
3. **Spike S55** (record 0067 item 4), **capped at 2 hours**: Part C's 69 new must-fail files and every 29th of the
   2,945 older must-fail files by sorted path (about 101). Project the thresholds from Silicon CPU-seconds divided
   by 16, not from wall time while other lanes run. Table to `build/m4.5e2/s4/lint/s55.md`. Past the cap: the
   sampled branch.
4. **Adopt (either adopt branch):** the freeze (R findings print as warnings; the exit status follows G only);
   `test_lint_viper.py` updated (each R test checks a warning, each G test still a refusal); Part C's survivors closed
   by twins (test-mutator) or listed with a reason. **Commit 3** (lint and tests only; after Commit 1). **Do not
   freeze:** the owner is asked at once; the lint-owner lane stays and writes the R rules X2's and D2/D3's Viper needs
   (record 0067 item 5), and Commits 2 and 5 wait for those rules.
5. **Order:** Commits 2 and 5 follow Commit 3 (or the do-not-freeze rules). After the freeze, X2's and D2/D3's new
   must-fail tests go through `scripts/viper_mutate.py` before their commits; survivors get twins.

### X2: Commit 2, Flips X2 (about 1.5 hours; after Commits 1 and 3)
il-analyst: the row of record 0065 item 11, uniform, for each structure-pointer member (any depth) of a structure
argument or result passed by value (the session 2 block of `internal/notes/m4.5e2.md`, question 499 in
`internal/questions.md`). **Proof:** adapt session 2's inverse-rule tool (`internal/pending/m4.5e2/s2/edg/inverse_regen.py`,
with `internal/pending/m4.5e2/s2/il/inverse.py`) to member rows and show against `base1` that every changed line is an
added row; re-run every test whose Viper changes through `run_tests.py`, keep the output and compare its messages;
**a changed outcome stops the flip and goes to the owner** (record 0065 item 11's stop rule). Twins for the C and C++
forms (the call and the `return`) and one positive; `viper_mutate.py` on them. **Page:** `doc/modules/ROOT/pages/memory.adoc`
(about L1264-1269) no longer says that form ends in an internal error; `scripts/build_docs.sh`. **Audit A2** (45
minutes). Commit 2. **Split point.**

### S1 and S2: Commit 4, the sorts (test-mutator; run after Commit 1)
Each sortedness-only over an `int` array, with one wrong twin (a comparison flipped or a bound off by one).
- **S1:** `void insertion_sort(int *a, int n)` with `owns_range(a, n)`; index loops; `cerastes_forall` sortedness with
  free arguments (as in `tests/memory/forall_sorted_loop.c` and `forall_search.c`); `decreases(n - i)` and
  `decreases(j + 1)`; no `cerastes_old`.
- **S2:** `void quicksort(int *a, int n, int lb, int ub)` with `owns_range(a, n)` and every element in `[lb, ub]`;
  sortedness by `cerastes_forall` over `a` itself (a quantifier's argument at a non-constant offset is rejected:
  question 536); recursion on `quicksort(a, p, lb, a[p])` and, through a local `int *r = a + p + 1;`,
  `quicksort(r, n - p - 1, a[p], ub)`; `decreases(n)`.
Each runs once, timed; over 120 s it is cut down or moved to `tests/long/` with a short twin (question 285). A form
either needs that is not built is pinned and the sort written around it, or the sort waits for session 5 with a note.
Commit 4. **Split point.**

### D2 and D3: Commit 5, Part D narrowed (about 3.5 hours; after Commit 3)
1. **D2 probe first** (il-analyst, 30 minutes) on Commit 1's build: does `int *q = a; for (int i = 0; i < n; i++, q++) { *q = 0; }`
   with the invariant `q == a + i && 0 <= i && i <= n` verify with no new rule (question 460's option-3 paragraph: the
   fact would come from the model's `loc_inv`), and its twin (`i <= n`) fail at the read? **If yes:** no code; D2 is
   tests and the tutorial section; expected regeneration differences: none. **If no:** item 13's automatic `WF(q)`
   conjunct (the owner's 460, option 1), only for a pointer local initialized from a range parameter and stepped by
   `++`; BEFORE the code the il-analyst lists the existing tests with that shape (at least
   `tests/memory/ptr_spec_invariant_walk.c`), and `vprdiff` against `base1` must equal that list. Passing `q` to a
   function or returning it stays as it is (an M4.8 entry).
2. **D3** (il-analyst; edg-backend for the encoder's gate): item 14's `cerastes_old` under a binder in a loop
   invariant, only in `inc_all`'s form (the old plan's "Part D — loops" and spike S52 (d) in item 14's facts: the
   off-by-one twin fails once only with `n >= 1` in the `requires`); every other `cerastes_old` in a loop invariant
   stays rejected, its message naming M8. Expected regeneration differences: none (the form was rejected).
3. **Proofs:** `vprdiff` and `rejections.py` against `base1` (the three `old_loop_invariant_reject_*.c` pins may change
   message only); the VIR self-test; `viper_mutate.py` on the new twins.
4. **Audit A4** (one full round, 90 minutes): D2's rule (if built) and D3; a fix gets a 30-minute re-read.
5. **Pages:** the Memory and ownership page and the tutorial's arrays chapter gain "Pointer arithmetic" (D2 and the
   sorts) and "An in-place loop" (D3), every example a test; the older text where `<=` and `->` inside a plain code
   span render as arrows (`i ⇐ n`, `p→q`) is fixed; `build_docs.sh` and `check_doc_examples.py --html build/doc`.
   Commit 5. **Split point.**

**Audit time boxes:** an audit that reaches its box hands back its findings so far; one extension of the same length
is allowed; then decision 4 applies to what fails closed and is still open, and a finding that could make a wrong
program verify blocks.

### Close-out of session 4
1. **The full check, once, by hour 7.5:** `CERASTES_LONG=1 scripts/check.sh` in the worktree. If it is red, a failure
   small enough for one targeted fix is fixed (with a 30-minute re-read if it touches `src/`) and the full check runs
   once more. A check that is still red goes to the owner at once (the question dialog, a push notification first):
   `CLAUDE.md` and invariant 8 require it green before a session ends, and no plan waives that.
2. **Cleanup on every machine** (`.claude/agents/orchestrator.md`, "Closing the session"). Pre-approved by the owner's
   cleanup rule of 2026-12-04 for what M4.5e2's own sessions created, once Commit 1 holds Part C's tree: session 3's
   lane directories (`build/m4.5e2/lint/{m5,m6,m7,m8,m9,m10}`, the `regen` and `vir` directories under
   `build/m4.5e2/audit-C-{b,c,d,e,f}`, `build/e2s*`), the worktrees `.claude/worktrees/m4.5e2-s3-local` and
   `.claude/worktrees/m4.5e2-audit` once no proof reads them, and the refs `refs/tmp/e2-*`. Anything older stays in
   the owner's script (`internal/pending/m4.5e2/replan-2/cleanup.sh`).
3. **Documents:** status entry (60 lines at most, with the start-up reading measured and the sessions used against
   5), handoff rewritten (250 lines at most), settled questions appended to `internal/questions.md`, `plan.md`'s row,
   record 0065's "As built" lines for what landed.

**If the session stops early,** it stops at a split point: Commit 1 alone is a complete result.

## 3. Session 5 (H1 narrowed, the merge sort, the row's close)

Started with `M4.5e2, session 5, from H1 (.claude/plans/m4-5e2-remaining.md)`; session 4's handoff names the worktree.
Read record 0065 items 16 to 19 (with item 1's amendment) and the old plan's section 5.5 (its lines 530 to 542: the
traps T1 to T7).
1. **Spike S53 first** (the owner's answer to question 454, "decide by measurement"): time both forms of `free`'s rows
   on the existing heap tests and new heap-array programs; build the faster (record 0065 item 17). Question 453
   (`calloc`'s zero facts) is moot: `calloc` is M8. The orchestrator updates items 13, 16 and 17's "open with the
   owner" lines to the answers given.
2. **H1** (il-analyst, edg-backend): `malloc(n * sizeof(int))`, the `n * sizeof(T)` spelling only, for one scalar
   `T`; the counted view (item 16; traps T3, T4); `free` of the n-slot block (item 17, S53's form); item 18's
   re-argument (an owner never holds an interior pointer) and the traps T1, T2, T5 to T7; loops over the block
   (item 19). Twins: `free(p + 1)`, an index at `n`, a read before a write, a leak, a double free. Not built:
   `calloc`, structures, pointer element types, `owning(n)`, `owns_block(p, n)`, passing the block to a callee. One
   full audit round (90 minutes), fixes under decision 4; `viper_mutate.py` on the twins. Commit.
3. **S3**, the merge sort: the temporary allocated, filled, copied back and freed in the merging function, recursive
   calls through locals; one wrong twin. The tutorial's heap chapter gains "An array on the heap". Commit.
4. **The row's close:** record 0065 accepted for the items built and marked M8 for the rest; `plan.md`'s row done.

## 4. Ensemble

The orchestrator (Opus at `xhigh`; it writes each briefing at spawn from this plan and the agent's state file; it owns
record 0065's corrections), the soundness-auditor (Fable at `xhigh`, a fresh instance per round), and Sonnet agents:
- **il-analyst:** `src/vir`, `src/viper` (one holder of `lower.cpp` at a time).
- **edg-backend:** `src/backend`, `src/driver`, `scripts/check.sh`, the build; `internal/encoding.md`; the
  regenerations, baselines and `rejections.py` runs.
- **test-mutator:** `tests/`, the harness, pins, the sorts, every twin, survivors' twins.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py`, its tests, `lint_mutate.py`, `viper_mutate.py`,
  S55; it ends with Commit 3 (or stays under "do not freeze").
Agents never call the advisor, write their reports under `build/m4.5e2/s4/`, and stop every process they start before
they hand back.

## 5. Test budget (session 4)

| Run | When | Expected |
|---|---|---|
| `test_lint_viper.py`, `test_lint_mutate.py`, `test_lintcmp.py` | after 532's patches; after the freeze | 1,613 / 59 / 12; after the freeze the updated counts |
| `test_viper_mutate.py` | when the tool is written | passes |
| `regen_vpr.py` + `vprdiff.py` | C-land (vs `e2s3-base`); X2, D2/D3 (vs `base1`) | the listed differences only |
| `rejections.py --base` | C-land (vs `e2s3-rejected-base.txt`); X2, D2/D3 (vs `base1`) | the listed differences only |
| the two `check.sh` lint commands over `build/m4.5e2/s4/regen` and `build/vir-selftest/*.vpr` | before Commit 1; after the freeze | 0 refused (G only after the freeze) |
| `check.sh`'s "lint" step | before Commit 1 | clean |
| the VIR self-test | C-land, X2, D2/D3 | 0 problems; the count into `VIR_CASES_MIN` |
| new and changed tests through `run_tests.py`, once each, timed | at their item, on a build no queued fix replaces | as written |
| S55's Silicon runs | lane L, capped at 2 hours | record 0067 item 4's table |
| `viper_mutate.py` on new must-fail tests | X2, D2/D3 (after the freeze) | no survivor, or a twin per survivor |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | X2, D2/D3 | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once, by hour 7.5 | green |

No other run.

## 6. Questions

Settled before the session (the owner, 2026-12-04): 532 "Admit" (with A1L); F1 option (3) by decision 4; the lint by
record 0067; the consumer verdicts above; 499 X2 now; 453, 454 by measurement (S53, session 5); 460, 462 "Follow
recommendation". A question goes to the advisor first; one that blocks a commit or a part goes to the owner at once
(the question dialog; a push notification first when the owner may be away). Open for the owner: handoff §8 (R1
decides D2 and D3; the others block nothing).

## 7. Acceptance of session 4

Commit 1 (Part C) on `m4.5e2-s3`, plus as many of Commits 2 to 5 as the stop rule allows; the full check green after
the last code change (a check that stays red is the owner's, as in the close-out); the cleanup reported per machine; the status
entry and handoff within their budgets; the sessions used stated against 5.
