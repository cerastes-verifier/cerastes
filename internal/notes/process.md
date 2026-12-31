# Process notes and the session rules as they stood before the re-plan of 2026-12-04 (operational know-how; read the bullet a step needs)

Moved verbatim from `internal/handoff.md` (`git show 2bd31a32:internal/handoff.md`) by the re-plan of 2026-12-04.
The bracketed origin of each note is kept. Read the block your session needs; nothing here is read at session start.

## From M4.8's last session (2026-12-31): joining six rows

- **Lint the joined tree's whole output before the full check.** The code of the rows met without a fault; the lint's rules met in 20 files of one shape (M4.8's ordering rule and S21's guarded leak rows). Found by one run without Silicon (15 minutes), not by a red part of the check after three hours.
- **A test that is added after the frozen build stands in no proof.** Two of fifteen were red in the lint only. Regenerate and lint them on their own before they are committed.
- **Compare every function of the merged scripts with its row's** (`internal/pending/m4.8/s3/tools/astcheck.py`): a text merge had lost two `return` lines without a conflict.
- **A runner of 12 jobs needs 36 GB.** Under 16 GB seven runs were killed by the memory limit and read as failures; the kernel's log told the difference.
- **The pages need two readers.** The first corrected seven sentences and named what it had not reached; the second found ten more there, two of which promised more than the tool proves.
- **A row's drafts while agents run:** the status entry, the handoff and the plan's closing edit were written with gaps for the numbers in the first two hours; nothing of the close waited for the check's end.
- **"Silicon did not produce a verdict (exit status -6)" can be Java's own crash.** Once in the check's second round: an assertion of the C library in a thread of Java's compiler (`internal/pending/m4.8/check/jvm-abort-backtrace.txt`), no memory event, not the 256 MB stack (that is another thread's). How it was told apart: the core's trace (`apport-unpack` on the file in `/var/crash`), the kernel's log, the same Viper alone and in the first round. The part ran again whole at the same commit; a second one like it is a reason to look at the machine or at Java's version before a third run.
- **A new VIR self-test case goes through `scripts/run_tests.py` before its commit.** The generator's "0 problems" compares rows, not Silicon's answer. S21's report said "as expected" of six cases that the harness had not run; three expected the wrong row, and the one full check of six rows was red after two hours and forty minutes for it. The orchestrator asks for the harness's count ("10 passed"), and before a joint check runs every new or changed case once (765 cases: a few minutes with 6 jobs).

## Where a session's time and usage go (measured 2026-12-28, from the transcripts since 2026-12-23)

The reason for the rules of 2026-12-28 in `plan.md` ("Running a session") and `.claude/agents/`. Prices were fitted to
the cost lines of 35 transcripts, so the shares are approximate; the token counts are exact, over ten sessions of 12-27 and 12-28.
- **Time.** A session was open 8.4 hours at the median and worked 6.7. A part's code took about an hour (M4.5e3's Commits 5
  and 7, S15's Part M), and 1 h 51 min to 3 h 21 min more to its commit. The longest sessions waited for others: the C++ library
  row's session 1 for 14.3 hours (half B's commits), S15's session 1 for 5.5 hours (the joint check).
- **Usage.** By model: Sonnet 45 %, Opus 36 %, Fable 19 %. By kind: reading the context again 46 %, writing it to the cache
  33 %, output 21 %. Over half of what the agents read again was read by calls with more than 300,000 tokens of context. An
  orchestrator whose context passed 900,000 tokens read 160 to 272 million in its session; the one of M4.5e3's session 5
  (one part) read 88 million.
- **Expired caches.** An agent's cache lives five minutes, the main session's an hour. 302 times a context was written again whole after a
  pause or a resume, 94 of the 191 million tokens written. By the fitted prices, one such write for a Sonnet agent costs
  as much as 25 looks at the same context; so waiting in slices of four minutes is cheaper up to about an hour and a half.
- **By task,** 43 execution sessions since 12-22: the orchestrator 24 %, building the tool 20 %, audits of the tool, pages and
  joins 19 %, the lint (rules, tests, audits) 13 %, tests and pages 9 %, setup, proofs, joins and checks 7 %, advisor and
  counsel 6 %, mutation lanes 2 %. Planning and side sessions came to about an eighth of what the execution sessions cost.
- **Small calls.** Four of five agent calls ran one tool. The orchestrators' turns without any tool (a status line after
  being woken) were 4 to 5 % of the cost; turns begun by another session's message, with what followed, about 4 % in the ten sessions.
- **Context limits, replayed over the recorded calls** with each restart's cost: replacing agents at 300,000 tokens saves about 7 %,
  the same as at 250,000 with 40 % fewer hand-overs; compacting the orchestrator at 500,000 instead of 1,000,000 about 6.5 %.
- **Hours, corrected on 2026-12-29.** The rules of 12-28 held two limits in hours (a session sized to about four, a stop
  after about five) under the owner's name. The figures were the writing session's; the owner had approved "one part per
  session". The owner removed them: sessions are limited by context, as they decided on 2026-12-03, and the full check runs once for a
  batch. Measured on the first session under the rules (M4.5e1f session 2, one part, 6 h 35 min): baseline ready after 21
  minutes, the last code commit after 3 h 8 min, the full check 3 h 21 min (about 6 % of the usage, with the close), about 5
  minutes from its end to the closing commit. The orchestrator's context stood near 700,000 tokens when the part was done. The seven full
  checks of 12-27 to 12-29 showed no wrong result, only time limits and one part spoiled by a full `/tmp`.
- **The lint.** `lint_viper.py` had 12,887 lines on 2026-12-05 and 35,680 on 12-28, its test file 20,932 and 49,437. The last
  six code commits of S15 and M4.5e3 added 5,022 lines to `src/` (without the self-test's cases) and 6,112 to the lint and its tests.

## From handoff §4, rules for every session (superseded by handoff §4 of 2026-12-04) (old lines 965–1024)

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


## From handoff §6, process notes (old lines 1368–1529)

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
  A new `.cpp` under `src/` changes `object_identity.py`'s TU-count constants (`EXPECTED_TU_ENTRIES` 32,
  `EXPECTED_TU_FILES` 31 since M4.5f3 session 6): update them in the same commit, or the tool refuses (M4.5f3's Part G
  added `pp_scan.cpp` without it; `check.sh` runs only the tool's self-test, which does not read them). [S7]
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
- **A message text is not in the rejection corpus** (M4.5f5 session 4). `scripts/rejections.py` records `<test> <mode>
  <tag> <line>` only, so `--base` proves a change of tag or line, never a change of a refusal's text. A session that
  rewords refusals keeps the raw output of every rejection run before and after
  (`internal/pending/m4.5f5/s4/tools/rejtexts.py`, which writes one file per run) and compares them: every changed line an
  `error #cerastes-...` line, the prefix, the counts and the exit status unchanged, each change one of the approved
  substitutions. Map texts are proved by the regeneration's `vprdiff` as before. [M4.5f5 session 4]
- **A backtick beside a double quote at the start of a quoted message** (`("`f` returns ...")`) opens Asciidoctor's
  curved-quote syntax, and `{empty}` before the backtick does not help; name the function outside the quote
  (`` `f` "returns ..." ``), as the Error messages page does. `check_doc_examples.py --html build/doc` catches it.
  [M4.5f5 session 4]
- **From M4.5f3 sessions 1 and 2** (moved from the handoff, session 3): (1) a spike's hand-written Viper can leave out
  rows the encoder writes: run the first real emitted files of a part early; (2) Silicon reports a failed conjunction
  once per failed conjunct: one cause, one row, one text; (3) a lint rule fitted to real files can weaken an older
  refusal: run a differential against the base lint on the base's Viper; (4) prove fork commits under `edgy` itself,
  not a local emulation; (5) drafting the next part's tests beside the current part's close starts the full check
  earlier; (6) a fork fix taken after the last re-read needs its own re-read before a pin moves to it; (7) a header
  macro that names its operand twice makes every specification call in it look like a call in code; (8) re-read every
  fix, the lint's too; (9) `viper_mutate.py` cannot show a part's boundaries: weaken each new row by hand (session 3's
  lane found three survivors that way); (10) agents' contexts fill within one part; (11) a test generator's files are
  edited by hand once in the tree. [M4.5f3 sessions 1, 2]
- **From M4.5f3 session 3:** (1) a rule that approximates a tool by text (the preprocessor scan) is attacked round by
  round, each audit finding one more route: decide early, with the owner, how many rounds before the precise rule
  (the fork) is the answer; (2) each re-read that finds a route invalidates the test run on the build it read: keep
  test runs for the build the re-reads end on, and let the mutation lane run on a build whose Viper the later fixes
  do not touch (it did, on `g5`, with the ghost tests' Viper byte-identical from `g1`); (3) cut snapshots per round
  (`refs/tmp/f3-s3-snap-*`) so each re-read reads exactly one round's diff; (4) a stray generated file (an EDG C
  generator's `.int.c`) can land at the worktree root from a probe run without `--no_code_gen`: check `git status`
  before each commit. [M4.5f3 session 3]
- **From M4.5f3 session 4:** (1) probe before the rule: round 7's first idea (refuse a lone quote) was not enough, and
  a 20-minute probe set (which re-splits need a paste; quote forms; pasted quotes) found the shape rule that was; (2)
  a construct whose prefix the IL does not record (an attribute-declaration's) can only be made safe by making the two
  readings' token streams agree, not by a back-end check: test every annotation macro for the same tokens outside
  `[[...]]` in both readings; (3) a lint rule that enumerates where a construct may appear is attacked line shape by
  line shape (Audits LL and LL2 each found one more): add a residue rule (every occurrence of the name on a line no
  rule accepted is refused); (4) when a later part edits the files of a part not yet committed, set it aside on a ref
  (`git commit-tree` of the working tree) and re-apply it after the commit (`git apply --3way`); (5) a nightly CI
  that fails to build hides every later job behind its fail-fast: read the last nightly run at session start; (6) a
  stray directory named for an option (`./--help/`) can appear from a self-test called with a wrong flag: check `git
  status` before each commit; (7) `scripts/lintcmp.py` judged two lints with one `run_tests` (a module cache), fixed
  in Commit 7: a differential whose two sides print the same count is suspect; (8) a header change that alters a macro's native
  expansion (the lemma anchor) breaks every test that redefines that macro natively (`seq_macro_define_lemma.c`, the
  full check's one failure): run every test that names the changed macro, not only the part's own files. [M4.5f3
  session 4]
- **Lessons of M4.5f3 session 6:** (1) a probe outcome between the rows of a plan's table goes to a follow-up probe
  before any build: P92 found every use of the C++ class identifiable but its copies (an empty class's copies fold into
  constants whose source only a front-end field keeps), and P92b's header variant (declared copy members) made the
  identification literal; (2) "no existing program changes" covers only the corpus: a header change can break programs
  outside it (one-letter macros before `<cerastes.h>` met the new template parameters): probe such names at base and
  after; (3) a must-fail test can kill only the mutants of its first failing row, and the mutation tool keys a group by
  the test's whole guarded row, so a twin cannot close another test's group: judge new groups at the row's consequent
  and write the reasons; (4) an agent resumed past its replacement point for a small task still finished it, but a
  fresh instance per audit round kept every other agent under 350k. [M4.5f3 session 6]
- **From M4.6 session 9:** (1) a rule over contract syntax converges only when it is stated as an invariant on what
  the model can name (here: every designated or tied cell has a fixed address and an owning atom); two audit rounds
  were spent closing spellings one at a time. (2) A scan of the suite's Viper is not a build: the predicted "2 flips"
  were 6 on the first build; pre-register the regeneration, and treat a third flip as a stop. (3) Build an independent
  item in its own worktree (its own build directory) while another item's audit may still send fixes into the shared
  build: it saved about two hours. (4) A cut that must carry only one item's part of a shared file (`selftest.cpp`,
  `memory.adoc`) is made with `cut2.sh`'s `path=file`. (5) After an API-limit stop, resume each agent with a message;
  it continues from its state file.
- **From M4.6 session 10:** (1) a hand-written re-reader of the source meets a new disagreement with the compilers each
  audit round (four rounds, a new shape each): prefer the front end's own tokens. (2) A mechanism written for one rare
  name (the `__COUNTER__` pool) over-approximates harmlessly there and refuses ordinary programs when given common names
  (`unix`, `fadd`): re-measure an inherited mechanism before giving it new targets. (3) A soundness argument the
  orchestrator wrote and the advisor endorsed was refuted by the next audit with two programs: put such an argument
  in front of the auditor before building on it. (4) A differential on a moving tree is a preview only: cut the
  snapshot and hold every agent off `tests/` until it reports. (5) A replaced agent's last edit may change a rule
  on its own (group H taken off a route): read its last report against the record before the fresh instance starts.
  (6) `format.sh --check` sees only tracked files: `git add -N` a new source file at once. (7) Three sessions on
  one workstation and one box: count the limits across sessions and read the others' lanes before starting a check.
- **From M4.6 session 11:** (1) a model of the rule written from the record's text alone, run against a generated comparison before the code
  exists, found four holes in the first draft in twenty minutes: do this for any rule about text. (2) Generators and readers of the lexers' sources
  find different shapes: use both. (3) A list of bad shapes failed its audit; the same rule written as what is accepted closed all of it, and each later round found one
  more dress of a cause until the inputs themselves were cut down (no strings in a condition, ASCII macro names): prefer refusing an ingredient
  to reading it exactly. (4) An
  existing `expect:` line changes on the owner's word only: a question's 15-minute default does not cover it; the test-mutator refused such an edit,
  rightly, and both cases had a design that needed no change. (5) A frozen build is ready when its README is there, not when its
  directory is: the orchestrator ordered a run on an unfinished one. (6) A new must-verify test in `tests/scalar` is read by
  `scripts/mutate.py --validate` (the check's lint stage): run it before the commit; texts it cannot lex (raw strings, names outside ASCII) go to
  `tests/annotations`. (7) During a long local check look at the box again every hour and time the run from its own `.vpr` count against the
  "files expected" line: the box's load fell from 2,200 to 24 while a local run that needed ten hours went on, and the owner noticed first.

## From S11 session 1 (2026-12-21/22)

- `scripts/format.sh --check` reads tracked files only: `git add -N` a new `.inc` BEFORE the format proof, or the proof
  passes without reading it (S11's Part A; found by the next agent).
- A freeze directory is written once: a second freeze into `frozen/a1` overwrote binaries a proof was running (three files
  of the regeneration were lost to it and to a test moved mid-run, and rerun); a fix gets a new directory.
- A classifier over two trees must fail on a file that only one of them has, or the renamed test is never read (Audit A).
- A twin written to detect a defect is run once against the defect: the first twin of the read chain's arms did not detect
  it (the member's block is not known to differ from the structure's, so Silicon also walks the other branch).
- A battery that lints every mutant of a whole regeneration has no useful end: bound it by (class, line kind, text shape)
  first, and print progress.
- **A batch on the box runs in a container with a hard memory limit** (`docker run --init --memory <n>g`): S11's sweep at 48
  jobs without one took 249 of the machine's 251 GB while other people's CI containers ran. The full check's container too.
- **At a box load of 1,450 to 4,300 the slowest VIR cases pass Silicon's 600 s and turn the full check red** (S11: six
  `bit_xor_chain_eight_range_*` and `e1e2e_rrcall_t_distinct`; the seven take six and a half minutes together on this
  workstation, three at a time). `check.sh` stops at the first red stage: compare the files with the base's, run the
  cases alone, then the stages after it (`internal/pending/s11/s1/full-check/`), and say that no single run was green.
- An appended function with several unchecked `malloc`s doubles Silicon's paths at each one: return early after each.

## From M4.7 session 2 (2026-12-22)

- When several agents meet the same missing rule at once, stop and settle the rule first: the encoder's, the VIR's and the lint's owner each
  reported within ten minutes that the trusted method lacked the `static` locals' atoms; the plan had put that rule into the next part.
- Ask an auditor of a new refusal or a weaker assumption for **correct programs too**: Part X's first form was sound and rejected
  `p = get(); put(p);` and `obj_delete(p)` beside any `static` counter; only a round that ran ordinary code showed it.
- A premise like "that needs a cast" is checked with the compilers' **default** flags before it goes into a record.
- Lint every new test's regenerated Viper **before** the commit is cut (`check.sh` lints them all): four tests had a shape the lint refuses.
- `test_run_tests.py` runs `bootstrap.sh`: in a side worktree whose `third_party/*` and `build/tools` are symlinks two of its tests fail, and it
  rebuilds `viper-tokens.jar` in the main worktree through the link. Leave it to the full check, or run it in the main worktree.
- A snapshot per audit round (`tools/snap.sh`, `mkwt.sh`, `proofs.sh`) let the next part's code go on in the tree while the last one was
  audited, tested and proved: a round cost about 45 minutes.
- A job that waits for the box runs **on the box** (`tools/box-wait-on-box.sh`: detached, one instance by `flock`, its pid and log beside
  it), read from the session by an hourly timer. The first waiter ran here and Claude Code stopped it when another session's provers
  used up this machine's memory; no check had started. Remove its files at the close.
- **A red full check under load is not a finding yet.** S11's check ended with seven "Silicon timed out after 600s" while other users'
  jobs held the box's load near 1,900; ours, started four minutes later at the same job count, met a falling load (113 within
  two hours), ran the same seven cases and was green.

## From M4.7 session 3 (2026-12-22)

- **Give each audit the open points that the last session's record left, by name.** Audit F was the fork's, and its fifth point was one sentence of record 0076
  ("not examined yet"): it was a wrong program that verified, on `main` too. The fix then needed two rounds: C's compatibility has more pairs than the first list
  (arrays of different lengths beside a flexible one).
- **The next part can be prepared while the last one is proved**, if nothing of it can enter the commit: its reader in a worktree of its own (`m4.7-edg`), its tests
  in a directory outside `tests/`, its lint in files the commit does not take. Part B's code was finished an hour after Commit 3 landed.
- **A probe that could change a fork series runs before the series is merged** (P94 (d)), and the merge commit is tested detached before the branch moves: a branch
  that the owner's checkout has checked out moves once, by `git merge --ff-only`.
- **The proof of a commit object on the box takes 12 minutes at 24 jobs** (13,376 files regenerated and compared, 4,900 rejection runs with their texts, the new tests, the self-test, two
  lints): `internal/pending/m4.7/s3/box/README.md`. Send the object's hash, never "the tree".
- **Look at `docker ps` before every run on the box, not only at the session's start.** M4.6's full check began while our proofs ran; they overlapped for an hour.
- An agent that rebuilds `build/cerastes` breaks another's running comparison (exit 126 on 15 runs): every comparison runs on a copy of the binary.
- `test_lint_viper.py` takes about an hour in one process under `nice`; three shards of the discovered order (`internal/pending/m4.7/s3/tools/shard.py`) take twenty minutes.

## From M4.7 session 4 (2026-12-22/23)

- **A cap on the number of provers does not bound memory.** Four Silicon runs of one audit took 12 to 14 GB each (a JVM's default heap is 25% of the RAM); the workstation ran out of memory and the session's process died. Every prover run goes through a memory-limited slice (`internal/pending/m4.7/s4/tools/memrun`); a run past its
  limit is killed alone. Resuming with `--resume` kept the transcript; the agents' transcripts too: one message each brought them back.
- **An audit of a change that only accepts more** (5c) found a wrong verification that `main` had carried for six weeks (747): the auditor asked why the refused program could be written at all.
- **Read the record on every form that a "missing contract" fix refuses**: the first fix of 747 refused `owning` functions, which record 0047 calls an `ensures`; the scratch patch had measured 13 tests, two of them wrongly.
- **The next parts can be built beside the one under audit**: side worktrees from a snapshot, a VIR, an encoder and a lint agent in disjoint files, joined at the end by `git merge-file` with the snapshot as base; then the diff that lands is compared with the diff that was audited, line by line (`diff` of the two diffs' `+` and `-` lines). Four commits landed this way in one session.
- **A fence for one commit** (746): a refusal that the next commit lifts still gets its test, else the committed state between the two refuses without a pin.
- **`git diff --name-only --diff-filter=AM` hides moved tests** (rename detection): use `--no-renames` for lists of new files. **A test runner given an empty list runs everything:** guard the script.
- **The owner's 15 minutes run from the question**: read the timer's end before using the default (this session was 40 seconds early once).
- The machine of 2026-12-22: a regeneration of 14,000 programs takes 3 to 4 minutes at 14 jobs, the rejection record 1 to 2, a frozen build 2, the lint's suites 5 to 8 in six shards: the proofs of a commit cost 8 minutes here, not a box run.
- **Any harness run empties `build/vpr`**, which `check.sh`'s Viper lint and token table read. After a red tests stage run the later stages first and the failed test alone last (`tools/box-rest.sh`, corrected): this session did it the other way round, and the lint said "2 files clean" with exit 0. **Read the lint's file count against the check's
  "files expected".** The repair: `regen_vpr.py --out <dir>`, `lint_viper.py <dir>`, the token table with `CERASTES_TOKEN_CORPUS=<dir>:build/vir-selftest` (on the box at 48 jobs: 77 s for the regeneration, about 23 minutes for the lint).
- **A local full check needs more memory than its job count suggests:** the long tier runs first and together: three merge sorts of 7 GB each beside eleven other provers passed 50 GB, the slice killed them, and the check was red for that alone. It was stopped and run on the box (251 GB, 24 jobs). A wrapper must record `check.sh`'s own exit code: ours wrote 0 for
  a run that was stopped.

## From M4.7 session 5 (2026-12-23)

- **A cut that takes the whole working tree takes other agents' half-written files**: twice a commit candidate held drafts of the mutation lane or of the tests, and their failures cost a look each. Name the paths, or let the writer say "final" first.
- **Write the trap into the merge briefing.** Two sides had one flag with two meanings; git merged one of its readers without a conflict, and wrong. The briefing had named both meanings, so the agent looked for it.
- **Run a frozen binary from its own checkout**: `vlibc_source_fixture` tests read no other (19 tests "vanished").
- **A pin move is proved in a tree with its own EDG checkout**: the side worktrees link to this one's `third_party/edg`.
- **Ask the auditor of a part to run the lint in progress over its own probes**: it found three legal shapes the lint refused, and a re-read of the lint alone found a line that made a proof vacuous.
- **Run VeriFast on the original before writing a port's header**: it rejects its own `functions.c`.
- **Spike, then the record, then code**, with the next part's spike running beside the last part's proofs: Parts R, N1, P and N2 landed in one session. Agents were replaced at 300k to 450k tokens.
- **The Fable budget** (the owner, 2026-12-23, at 88%): the auditors are most of it, not the advisor. Short re-reads ran on Opus and found what they should; the auditor's model stays the owner's to choose.

## From M4.7 session 6 (2026-12-24)

- **The planning's flip survey must read the VIR self-test's cases too** (`src/viper/selftest_cases*.inc`): questions 822 and 826 each stopped a commit for the owner's word, because the lists of 804 and 805 came from `tests/` alone.
- **Ask of a soundness fix: under every type or shape that stays accepted, which addresses can come back?** 738's approved rule left two more holes of its own kind (821, 823) and showed a third (824): the advisor found the first before the code, the audit the others.
- **Cut commits in side trees** (`tools/sidecut.sh`: a patch, a tests directory, a hook, on any parent) and sync the worktree afterwards (`postland.sh`, a three-way merge per edited file): four parts were written in one tree at once, and none waited for another's landing.
- **Agents write each part as a patch against a named state**, and tests as drafts outside `tests/`: the snapshots, the proofs and the commits are then the same bytes.
- **A test that runs the real bootstrap** (`BootstrapGitEnvironmentTests`) rebuilds the shared build: run `run_selftests.py` and `test_run_tests.py` whole only under `build.lock`. In a side tree with frozen binaries `test_walker_oracle.py` is red by itself
  (`cerastes.h` is found under two paths).
- **A flag of the front end is evidence for a refusal, not for an acceptance**: table its value for every form first (`address_taken`, question 825).
- **"Share: 3 verifier runs"** was read as three in total by one auditor and three at a time by another: say "at a time".
- **Name the commit of a remote run, never `HEAD`, and look that its container runs**: a documents commit moved the head after the lane was prepared, the start command refused without a word, and 87 minutes went by. Run every static stage of `check.sh` locally before (`tools/static-stages.sh`): the first real run fell on a page's source check
  of which only the HTML half had been run.
- **A page sentence that settles a wrong program by trust is a question for the owner** (828): the re-read called it one, the page got its sentence, and only the close's reader saw that nobody had asked.
- **A commit cut from named directories leaves out a file at the root** (`CLAUDE.md`): list what the plan names, and compare.

## From S13 session 1 (2026-12-24)

- **A backstop that hides behind an error disappears when the error is lifted:** the record of the first node beside its own block site ended in exit 3 before S13, but only with one node open; with two, the `permission` of the second node stood in front. Ask of each lifted error: which older failure did it cover (Audit F, B1; question 1208)?
- **A statement that is inserted needs a list of every place where such a statement is refused** (a loop, a lemma): the planning looked at loops, the lemma came up while the developer notes were written (question 1212).
- **Two readings of a "must-fail that should verify":** the plan's "through a cast" was a limit that did not exist; an auditor's run of the draft pin showed it (question 1211). Run the pins of "Not built" as soon as there is a build.
- **A green test run says nothing about the lint:** the lemma pair passed its 30 runs and would have turned `check.sh`'s Viper lint red (re-read 2, R2-1). Lint the regeneration of the final cut before the commit, with `build/env.sh` sourced and the self-test's files named one by one (`lintf.sh`, `lintst.sh`).
- **Look at the parts of a script's result, not at its last status:** `lintf.sh` ended with 0 while one of its two lints had not.
- **An inverse transform pays off twice** (`tools/unnest.py`): it proves the corpus and it found a missing note on a new row; test it with dropped rows, and close the cases it only notes.

**From M4.7 session 7:**
- **Three branches, one check:** merge them into a new branch and leave the three as they are; then compare every regenerated file with what one side alone gives (`internal/pending/m4.7/s7/tools/joincmp.py`): a file that is neither is where the sides meet, and only that needs a new run before the full check. Of 32,164 files there was one.
- **A question to the owner is the last thing of a turn and stands alone:** one that stood in the middle of a long message was not seen.
- **An auditor's shell can fill the worktree:** `awk '... print ... > $1 ...'` made 289,718 empty files in its root in three minutes. Say in the briefing that nothing is written outside the scratch directory, and look at `ls -A` when a report says so.
- **Ask the advisor "who else can call this, and by which name?"** One such question (a pragma that names a private function) found a hole older than the row; the agent that closed it, three audits and the read of the close found ten more in a day. Give such a thread an end: after the third commit of a family, one last commit and a note on the lasting answer.
- **A rule about what is NOT dangerous needs a closed list of consumers and a survey with the final code.** The prototype's survey said one test; the final rule touched a second, whose refusal was false: the rule was wrong, not the test.
- **Do not edit a test to get around a new refusal.** A hand-made self-test case was first to be marked as a library function, then to get a body it never had; giving the function under test the marks that the encoder sets kept the case and its meaning.
- **`git commit -a` in a worktree that agents share takes their half-finished files.** Name the paths. (It happened: a documents commit held an unfinished lint; redone within minutes.)
- **`git apply` inside a subdirectory of a checkout applies nothing and says nothing:** use `patch -p1`, or `git -C <root> apply`.
- **An auditor's report is lost with its scratch directory:** save the report text from the transcript (`tools/savereport.py`) and copy the probes the moment it arrives.
- **A comparison of refusal texts made in two side trees differs in every path:** normalize every tree's name (`-wt` and `-dev`) before counting.
- **Look at the test server's HEAD before the start, not at the script's words:** the lane's fetch of a restacked commit was refused as non-fast-forward without a word, and the check would have run on the older commit; the refspec has a `+` now.
- **An advisor's read and two re-reads each found one more spelling of a hole** (834: constants, then a library template's member; 836: a typedef): each time the rule listed what is dangerous. Write it as what is accepted the first time.
- **Give the closing advisor the auditors' "no counterexample found" notes:** one of them (a program's own `memmove`) was a wrong program that nobody had finished writing; the probe took ten minutes and cost a second full check.

**From M4.7 session 8:**
- **Look where a new conversion is read against the point that closes the set.** A predicate's body was read after the dispatchers were written: found by reading the run loop before the record was filed, and closed by a seal that makes a late conversion an error. A backstop (`check.cpp`) would have caught it too: say which, before calling an order unsound.
- **Try the way out before you recommend it.** The question to the owner, the page and the refusal's message all said "declare it `extern`": cerastes refuses that. The pages' audit ran it; the orchestrator had not.
- **A rule about where a thing is declared** needs every declaration of it, and for each name both positions of a macro's token (`seq`, `orig_seq`): the first wording of 841 had three ways past it, and building it showed three more. Ask of the shared text "what can each file put in front of it?".
- **An auditor's should-fix can be the tip of the thing:** one for a function's name (`r == inc`) was a hole for every `static` in a header; four small programs showed it in ten minutes.
- **A helper that hides a crash looks green:** `lintsuites.sh` called its shards with the wrong arguments; each died at import, and the last `grep` passed over the traceback. Print the number of tests that ran.
- **`[[maybe_unused]]` in AsciiDoc is an anchor:** the words vanish from the page without a warning (a second one in the paragraph gives one). Write `pass:[+[[...]]+]`.
- **Drafts of tests before the code** (100 files from the record's text) made the runs an hour's work, and what they predicted wrongly was the list of the record's unclear points.
- **A high job count on clang4 costs a test to Silicon's 300 s limit:** 48 jobs lost one (session 8, load about 180), 64 jobs one and three (S12, and an earlier check); 24 jobs were green in session 6 (2 h 17 min) and session 7 (2 h 37 min), and lost one in a check beside 29 of others' containers. Then the later stages and the lone run come from a script. Take 24 jobs when a clean "all green" matters more than an hour.
- **Audit the user pages against runs:** 26 findings in 45 minutes, one of them a known gap that the handoff said was on the pages and that was on none.

## From S14 session 2 (2026-12-25)

- **"No class is left" is a claim to attack with random programs, not with the author's probes.** The same agent reported a class of internal errors closed twice; 60 random clauses showed the next one each time, in a minute.
- **Try the way out before a page names it** (again): the one I wrote for a walk inside a walk was a form that the record refuses.
- **A worktree that holds a session's uncommitted work can be stashed from outside** (VS Code's "stash and checkout"): look at `git stash list` when `git status` is suddenly clean, pause every agent, compare the stash's tree with the last snapshot ref, `git stash apply <sha>`, never `pop`; and cut a snapshot ref after each report, so that little is at stake.
- **Put the verdict of a frozen snapshot, not of the live tree, into a commit message:** a commit's source was cut from the proved snapshot (`cut3.sh`) while the next commit's source already stood in the live tree. No hour was lost to waiting.
- **Two sessions that talk early lose nothing:** the clash of two self-test file numbers, one edit in the other's function and the joint check were settled in five messages.

## From S15 session 1 (2026-12-25)

- **Ask of a rule that rests on "X is refused already": refused in which spelling?** The plan leaned on the `switch` reader refusing a jump past a declaration; it refused initialized ones only, and the hole would have verified a wrong program two commits later.
- **An amount that a row states as a lower bound hides a skipped step;** where the step matters, state it exactly beside the bound.
- **Time a new row shape on a quiet machine, with two and three objects in one function, before its audit:** the first shape of the array freeze was right and three to six times too slow, and only a test with three arrays showed it.
- **A Viper method that Silicon proves (with a body, even an empty one) replaces a costly quantified statement without trusting anything;** the printer's default for a new method is a bodiless, trusted one: set the body, and let the lint demand it.
- **A lint finding "closed" by its own author is a claim:** the re-read found two texts of the same kind and showed that the guard I had named could not see them.
- **Measure the flips of a part in a worktree of its own while the part before it is being audited:** the owner's one question then waited for nothing.

## From the CI side session (2026-12-25)

- **With the long tier, a full check on clang4 runs at 24 jobs in a 160 GB container, not at 48.** The harness starts all of `tests/long` at once, so the job count is the number of long programs in Silicon together. At 48 jobs, 47 JVMs held 139 GiB and their z3 23 GiB three minutes into the tests stage (2026-12-26 00:02Z, `internal/pending/ci/s1/boxcheck-run2.md`): 120 GB and then 160 GB were both killed. The last 48-job check (`e7c38b43`, 160 GB) was before S14's long tests. At 24 jobs the largest use was 86.9 GiB (22 JVMs, 341 z3), with no kill. A JVM may take 30 GiB (the driver passes no `-Xmx`). Two more things that would have saved a start: read the cgroup's `memory.current` during the first minutes of `tests/long`, and raise a running container's limit before a kill (`docker update --memory <n>g --memory-swap <n>g <name>`), instead of stopping after one.
- **A memory kill is not a time limit for the keep-going mode:** `CERASTES_CHECK_KEEP_GOING=1` goes on only when every failure is Silicon's time limit. "Silicon was killed by a signal" stops at the tests stage, as it should: it says the run was spoiled, not that a test is slow.
- **Agents write scratch only under their own directory** (`build/<session>/<role>/`), never in the session's shared scratch directory, and delete nothing outside it: an auditor's `rm -rf` of its own files by pattern there destroyed a running agent's test tree. The briefing's common part says so now; give an auditor its write directory by name.
- **A claim about CI's history is read from every job's annotation, not from the run's conclusion:** "cancelled" covered both jobs that no runner took (44 of them, all macOS) and one job that ran into the six hours; the plan said none of the second kind existed.
- **When an audit of a rule finds an older hole beside the change, ask the owner at once and size the session again:** Part F grew from one accepted form to a rule over system headers through four answers (1707, 1708, 1714, 1716), `counsel`'s read and four audit rounds (F, F2, F3 and its re-read); each round's fix was broken by the next reader until the rule was stated as one sentence ("a condition reaches a paste only as a checked `n ## S`") instead of a list of forms.
- **A long test's limit is measured on the machine the full check runs on, before the check.** S14's seven long walk tests had limits from this workstation (112 to 474 s); clang4 needed 343 to 1,828 s for them at four at a time, and its times moved by a third between two runs an hour apart. The combined check lost 12 runs to those limits, which cost a second measuring run, two commits of limits and a check that ends not green. A session that adds a test to `tests/long` runs it on clang4 first (`CERASTES_TIME_SCALE=4 python3 scripts/run_tests.py --long -j 4 <files>` prints the ten slowest runs' seconds, and its results are compared with the `expect:` lines), then sets the limit by record 0057 item 5.

## From S15 session 2 (2026-12-26)

- **Look at a running suite's output before a decision that rests on it.** The orchestrator had decided to commit "with the lint as it is" while two `F` stood among the dots of the suite that was running on it; counsel read the log.
- **A rule for one kind of file is tried on the other kind too:** a lint rule for files with a read-only tag also read `program_start` in files without one, and refused a real fixture. No corpus of regenerated tests had such a file; run every test class that lints a real fixture before a whole suite.
- **The next commit in a worktree of its own** (a detached worktree of the first commit's snapshot with a live build) while the first is audited saved about two hours, and nothing of it leaked into the first commit; synchronize tests, documents and scripts once, with `rsync`, when the first lands.
- **Counsel before each commit reads the pages and the message against the code,** not the reports: both times it found false sentences that the author could not see.
- **Two rows that meet at a merge:** each lists the readers (or writers) of what the other guards, before the merge. The pin move's check of front-end-computed constants had to stand in front of S15's new readers; eleven probe programs verified wrongly on S15's branch alone. The text merge had no conflict there and would not have said so.
- **Compare against a finished state:** 240 differing Viper files turned out to be a comparison with another agent's half-written file; name the binary and its time in every comparison.
- **Shard the lint suites** (12 shards: 5 minutes instead of 35), but look at the sum of the tests.
- **A holiday box:** 40 jobs with the long tier in 210 GB peaked at 172 GiB in the tests stage's first minutes (measured 2026-12-27, 01:4xZ; the JVM's starting heap grows with the container's limit, so a higher limit makes every process bigger); by the same arithmetic 48 would have had almost no margin (about 197 to 205 GB; not measured). The pin move's session gave the warning: ask a neighbour to read the start command.

## From S15 session 3 (2026-12-27)

- **When a declaration becomes legal, list the helpers that only its refusal kept narrow.** `bound_constexpr_array` (C++ bounds) and `array_of_integers` (question 841) both accepted more kinds than anybody had decided; nobody saw it while the declarations were refused.
- **A soundness finding that another session sends is tried on the working tree at once.** Question 2018 (a null pointer the front end computed) had six new places in this session's tree and none in `main`; it was closed before the audit and never committed.
- **Try a proposed net against the fault it is for, before the rule is written:** a freeze one element, one column, one leaf or a middle element short verified with the exit rows as first proposed; the row over every cell costs nothing and sees all four.
- **Read an agent's "exact text" off the build** before a second agent builds on it: a state file held two unrelated lines as the text of a new row.
- **A comparison that finds nothing to compare must fail:** one printed "0 differ" over 0 files. And a frozen build is compared with the headers of its OWN checkout: 230 differences were a wrong include path.
- **Predict an outcome only after running the file:** 7 of the 21 outcomes put to the owner in question 1532 were wrong, and he had to be asked twice.
- **Rehearse the merge with a live row while your audit runs** (`git merge-tree`, a build, the programs that use both rows): an hour that nobody waits for.

## From M4.5e1f session 1 (2026-12-26 and 27)

- **Compare a green log's START with the time of the file's last edit.** A whole lint run of 33 minutes was green and had loaded the lint five minutes before its last change; counsel found it. A script that takes checksums before and after the run settles it (`tools/lintfinal2.sh`).
- **A time rule is measured with wrong programs and a hard false check.** Right programs and easy twins (`d->n == 0`) were fast in every spike; four audits each found a wrong program that answers late or never. Two atoms of one field are the first thing to try.
- **Say in a question which program a number belongs to.** 1919 gave the owner a slow time for `*d = *s` that came from a program with a third structure; the plain form was fast, and the default built on it was too strict.
- **An agent at work cannot send a message, and one that waits on its own background run is sent back:** read its state file; watch a long run from the main session and resume the agent when it has ended.
- **A check that prints "same" because a directory is missing is no check:** `diff -rq A B || echo same` succeeds on an error too. Compare against a git ref with `git diff --quiet`.
- **Parts can be built ahead in side worktrees from a named snapshot** (`tools/mkdev.sh`: a worktree with its own build): Parts D and C were written while the part before was audited, and each commit was cut from W after a comparison with its proved snapshot.
- **An inverse tool per rule makes the merge cheap:** `unleast` and `unorderd`, composed, prove the merged tree against `main`'s own regeneration.
- **Ask the auditor for the time as well as for soundness** when a session adds a quantified fact.

## From M4.5e3 session 1 (2026-12-27)

- **A list of limits is a claim, and it is wrong until someone plants each fault.** The record's list of what the lint cannot see was completed five times (the advisor, the battery, counsel, the audit, its re-read). What helped: the rule "a limit without a test that turns red blocks the commit", and running each plant: a test that counsel named for a dropped `old` by reading does not see it.
- **"Sound because `P` is asserted" needs "in which state".** A rule that lets one line stand because another line covers it asks what may stand between the two (an assignment, a jump).
- **Ask the auditor about the point you doubt, by name.** The orchestrator's own reading of the diff gave the audit its first blocking finding.
- **A baseline whose text-only stage is slow runs detached and is waited for by its READY file;** the surveys, the record and the drafts went on beside it.
- **One full regeneration at a time (18 minutes at 4 jobs), and only on a snapshot:** the implementers prove each step by the self-test's files (30 seconds); the snapshot's proof covers all of them at once.
- **Build the join with the other branch in a scratch tree while the last audit runs:** the real merge was then the proved tree plus one test, and the joint check started about a minute after it.
- **`git diff <snapshot>` shows an untracked file as deleted, and `format.sh --check` does not see one:** `git add -N` for every new file as soon as it exists.
- **Two sessions, one check:** the second one runs it, in the container that the first one has bootstrapped; a deadline in the agreement keeps the first one's fallback alive until the check has started.
- **"Lost to load" is a guess until the lost test has run alone on a quiet server,** several times, the number fixed before the first run and every result reported. The check's own rerun is not quiet (others' jobs: load 107 when it began). Here the third of three runs reached the limit with the server at a load of 17 on 172 cores: the test is unstable, and accepting "load" twice had hidden it.

## From S18 session 1 (2026-12-27)

- **A rule that starts from an annotation misses the contracts that show none:** a `_Noreturn` (`ensures false`) and a plain function type (the empty contract) each let a wrong program through, one audit round each. Ask of a rule about contracts: "what gives a declaration a meaning for the other file although nothing is written?" The third round closed it by going over every kind of declaration, with an internal error for an unknown one: do that in the first.
- **A point that an implementer calls "not a hole today" goes to the next re-read as a question of its own.** It was one (Re-read H2-R2); the reason given ("M8 refuses it") held for one of three forms.
- **When two findings have one cause, close the cause with independent nets, and ask counsel for a table of every use** ("if this entry is wrong, is the program refused?"). Two holes came from trusting one of several readings of an odd literal; the third audit, with a fuzzer that finds the old bug by itself, found none.
- **What exempts takes the narrowest reading, what refuses the widest.** One range used for both was the first hole.
- **A plan written on an older base meets tests that came after it:** T-H1's survey found two tests of the pin move that pinned the very form the plan refuses, before any code: one question to the owner, answered in a minute, instead of a red run at the end.
- **Try the way out that a question names before the question is asked:** `-D_GNU_SOURCE`, offered with 1721, is refused by an older rule.
- **The harness's own header check, not a private one, before the drafts are called done:** 34 tests lacked a `twin:` line.
- **Audit on a frozen snapshot while the next part is built in a tree of its own** (as S15 did): Part H2 was built during Audit H and lost no time.
- **A script that checks and then lands stops at the first failed check** (`set -e`, or `&&`): the first landing of Commit 1 went ahead over a red docs check.
- **A run whose output nobody kept is a run to repeat:** counsel asked for one log that the state log only named.

## From M4.5e3 session 2 (2026-12-27)

- **A script that times runs records the exit status and the answer.** A watchdog killed z3 replays of another agent; the script wrote them as finished, and "1 of 448" stood in a commit message that had reached `main` before it was seen. The watchdog's rule was "z3 whose parent is not Silicon"; it kills only processes orphaned to the init system now (`internal/pending/m4.5e3/s2/tools/watchdog.sh`). Tell the agents that a watchdog runs and what it takes for an orphan.
- **Recount a number from the raw files before it goes into a commit message;** the second series was, and stood.
- **Run every new test again after the last change of the lowering,** also one that "only reorders": counsel found that ten files and 19 self-test cases had last run before it.
- **Cut the source's snapshot as soon as the source is final,** though the lint still changes: the byte-identity proof (about 35 minutes beside three other sessions) and the re-read then run beside the lint's fixes.
- **The lint's writer attacks what the lowering writes; the auditor attacked the rule's own choice** (which trigger set it looks at). Try each rule on rows of two members, in both orders, and with a row that has nothing before its quantifier.
- **Every limit of the lint gets the search for a test that turns red on the fault:** each search of this session ended in an existing test, a new one, or the finding that the lint refuses the text anyway. Read the emitted text of a must-fail before you believe its header: two pins failed for another reason than the header's (`keep_head`, the 9-sets row).
- **An environment made for an auditor is tried before the auditor gets it** (one file with annotations through the frozen binary): its `env.sh` named another include path.
- **A figure in a message to another session is checked like one to the owner:** one was made up in passing and had to be taken back.

## From M4.5e3 session 3 (2026-12-27)

- **Try the sentence that explains an example by taking away the thing it explains.** The tutorial's text said why the second invariant is needed; without it the program verified (a `bool` and an `int`): the example was wrong for its text. The page's own spelling of a guarded fact had given a false alarm that no test had met.
- **An audit of a rule that compares rows with one another asks which row serves which read.** Three rounds on the lint found the same root: presence was asked for a member, then for each clause, and never against the clause itself. Where a comparison stops, the rest is a limit with a test, not a silence.
- **Give a long suite its shards before it is started,** and look at how many run: one of ours ran with one for ten minutes.
- **A checkpoint by counsel before each commit read the texts against the logs four times and found something each time:** a number doubled (files and maps counted together), a limit without a test, a refusal ascribed to a stage that does not make it, a mutation lane that nobody had started. Tell whoever was told the wrong number.
- **Another session's final sources can be built on before its merge commit exists,** if it names them by hash: `git checkout <hash> -- src`, and `git reset --mixed <merge>` when it lands, then every path but `src` checked out. It saved about an hour.
- **When a long check is shared, say what is in it by hash,** also after the last commit: Commit 4 missed it by an hour, and only the hashes say so.

## From S18 session 2 (2026-12-27/28)

- **Ask the audit what a repair costs, not only whether it is sound.** Part U had no soundness content, so a lazy audit would have passed it. Audit U ran correct programs on both builds and found that ordinary functions stopped verifying; the cure (only where a hand-written step stands) was one sentence that the question to the owner already held: "Without a hand-written step nothing is reported."
- **Try the repair with its condition set to `false` before the tests are written.** All three programs that the plan named passed with a condition that never holds; the test-mutator's extra line in a table showed it, and most new tests were written for the shape where the step must fire.
- **A checker rule that asks for a place ("a direct statement of a block") needs a search for every walk of a statement list.** The `switch` arm has its own; two audits found it independently.
- **Read the way out against the code, sentence by sentence.** "Write no `fold`" was wrong for a function that keeps an `unfold`, and "copy the flag into a local" for a flag that is a local already: counsel found both before the commit.
- **Three branches, one check: prove each join by ownership.** Every file of the joined output must be the file of the one side that changed it (`internal/pending/s18/s2/tools/cmpjoin.py`): two joins of 37,000 Viper files and 7,000 refusals took an hour, and a conflict of rules cannot hide in it. Say "copied" only after the last comparison that needs a side: the first join, once proved, stood in for the two sides it was made of.
- **An agent's tool can undo another's limit:** `memrun` set the slice's memory at every call; the check needed a larger one in the same slice. One slice a purpose.
- **Take the time from the clock,** not from the head: the first entries of the state log were ten minutes in the future.

## The handoff's short notes, as they stood until 2026-12-28 (word for word)

From S18 session 2 (its block there): [ask the audit what a repair costs, not only whether it is sound]; [try a repair with its condition set to `false` before the tests are written]; [prove a join by ownership: every joined file is the file of the one side that changed it]; [one memory slice a purpose: an agent's tool reset another's limit]. From M4.5e3 session 2 (its block there): [a script that times runs records the exit status and the answer: killed runs had been counted as finished, and the numbers stood in a commit message that was already in `main`]; [run every new test again after the last change of the lowering, even one that only reorders]; [a rule of the lint is tried on rows of two members in both orders]; [counsel before each commit reads the texts against the logs: it found a wrong number, a wrong count and a missing run]. From M4.5e1f session 1 (its block there): [compare a green log's start with the time of the file's last edit]; [measure a time rule with wrong programs and a hard false check]; [say in a question which program a number belongs to]; [an agent at work cannot send a message: read its state file]; [a check that prints "same" on a missing directory is no check]. From S15 session 2 (its block there): [look at a running suite's dots before you decide on its result: an `F` stood there for twenty minutes]; [a rule for tagged files must be tried on untagged ones]; [prepare the next commit in a worktree of its own while the first is audited: it saved about two hours]; [counsel before each commit reads the pages against the code: both times it found a false sentence]; [two rows that meet at a merge: list the readers of what the other row guards]. From the pin move (its passages): [when the third variant of a hole appears, look for the cause and name the session that removes it]; [a rule about what is accepted identifies it positively]; [a sweep over the corpus shows only forms that a test has]; [three sessions on one day: one full check, one writer of the handoff, one mover of `main`]. From the CI side session (its block there): [with the long tier a full check on clang4 runs at 24 jobs in 160 GB, never 48]; [measure a long test's limit on the machine the check runs on, before the check]; [read CI's history from each job's annotation, not from the run's conclusion]; [agents write scratch only under their own directory]; [when an audit finds an older hole beside the change, ask the owner at once and size the session again]. From M4.7 session 8 (its block there): [look where a new conversion is read against the point that closes the set]; [try the way out that a message or a question recommends before you write it]; [a rule about "where a thing is declared" needs every declaration and the name's own two positions]; [a helper that hides a crash looks green: print the count it ran]. From M4.7 session 7 (its block there): [ask "who else can call this, and by which name?"]; [write a closing rule as what is accepted: three that listed what is dangerous each missed one spelling]; [a second flip in a survey can mean that the rule is wrong, not the test]; [never `git commit -a` in a shared worktree]; [look at the test server's HEAD before the start]. From M4.7 session 6: [a flip survey reads the VIR self-test too]; [ask of a soundness fix which addresses can still come back under what stays accepted]; [cut commits in side trees, tests as drafts, each part a patch against a named state]; [a front-end flag is evidence for a refusal, not for an acceptance]; [name the commit of a remote run, never `HEAD`, and look that its container runs]. From M4.7 session 5: [a cut of the whole tree takes other agents' half-written files]; [name in a merge's briefing the flag that has two meanings: git merges its readers without a conflict]; [prove a pin move in a tree with its own EDG checkout]; [let the auditor run the lint in progress over its probes]; [run VeriFast on an original before writing what it does]. From M4.6 session 11: test a rule about text against a generated comparison before its code exists, and write it as
what is accepted. From S16: [a rule that drops something on the caller's side needs one question before code: who holds it where the drop's reason
is TRUE? It found the plan's rule unsound]; [an audit of a changed rule must also attack the older readers the rule now leans on: that found a
six-week-old unsound form]; [a new category rule needs the correct program whose callee is right to keep, and the one whose path does not return];
[never export `GIT_INDEX_FILE` around a `git diff` of another tree: new files vanish from it; compare the result with the proved tree]; [a must-fail
test whose error also stands on another path does not pin the row it was written for: after the row is dropped, weaken it too];
[`main`'s handoff can list questions an unmerged branch has settled: read `internal/questions.md` of every live branch first]; [a `cd` into another
worktree in one Bash call moves the whole session there: `git -C` and absolute paths only]; [`main` can move during a session: look at it again before the
close]. From M5b's planning: [a table row added beside a row that a live branch edits makes that branch's merge conflict: write away from its lines]; [ask of each
interface "can its reader decide what the rule needs from what it is given?"]; [cite a line number only after reading it].
From M5b session 2: [before a rule that lists bad forms is built, try whether the two things can simply be compared: 1020]; [`format.sh --check` does not see a file git does not track: `git add -N` first]; [never move a tree under a running self-test]; [a macro that an interface shows to a header is one the program can test]. From M5b session 3: [before a rule is left out because "such a program does not compile", have someone write one that does: the orchestrator's ruling was wrong, the audit showed it]; [compare programs with and without their ghosts at random: it found a real function selected wrongly, which no refusal can see]; [a list of refused forms that grows in every audit round is the sign that two results should be compared instead]; [compare a test's whole output before and after, a pass/fail runner does not see a lost warning]. From S12: [an inverse transform proves that rows only moved, not that the cut is right: the tool must also say which rows may stand in the moved part]; [a rule about scope read from the order of a text is wrong behind a label: attack it with several rows dropped together]; [ask of each row a proof rests on "which test fails if the lowering drops it?"];
[run what a page or a plan says a program reports before writing it]; [rerunning one test empties `build/vpr`: regenerate before the lint stage]; [branches that will each owe a full check after merging one another: join them first and check once].

## From S15 session 4 and the C++ library row's session 1 (2026-12-28)

From S15 session 4: [a read-only object is no wall for a rule about what another file can reach: ask of every new carrier of an address who else can start there]; [measure a pin's new outcome before you ask the owner about it]; [a shard runner that returns 0 on a failed test hides it: read the summary lines, and fix the exit status]; [two parts in one tree: each agent keeps one patch per part, and the first part lands while the second is repaired]; [never write that the owner has answered before he has: the draft of a passage says OPEN].

From the C++ library row's session 1: [probe with the driver up to the encoder, the front end alone passes what a rule for verified files refuses]; [`#undef` before an include matters as much as `#define`, and pairs of them more]; [a list of dangerous shapes that grows in every audit: compare two results instead, and compare with what the compiler sees, not with a third reading of ours]; [ask of a fix that names an entity what happens where it is not declared]; [an agent's probes write where they are started: look for stray files before every cut]; [run every lint over a page before the check, not the docs build alone].

## From M4.5e3 session 4 (2026-12-28)

- **A repair that works on the program of the finding can miss its most ordinary form.** The line that ended an internal error did nothing where the function held nothing at all; the auditor of the re-read tried exactly that, and had the better line ready.
- **A mutation run over a commit's tests found a hole that two reads of the lint had not:** a row whose loss made a wrong program verify, seen by no test and no rule. Start the lane as soon as the tests are landed, on the frozen snapshot, and let it name gaps at once.
- **An audit of the lint in two halves,** the committed part first, while the second is written: its first blocking point was shared by both, so the second part was built with it.
- **Read an agent's state file for lines meant for you** each time you wait: one held a question for the owner for 40 minutes. An agent at work cannot send a message.
- **A figure copied from a report that is still being written is wrong an hour later.** Wait for the hand-back.
- **`/tmp` is memory and has a limit** (24 GB for our user): `TMPDIR` on the disk for every run; two empty files compare as "same".
- **Write the next part in a worktree of its own from the snapshot under audit** (`snapx.sh`): Part F2's sources stood when Part F3's commit was cut.
- **Counsel before each commit** found 14 and 17 points, five of them blocking each time (a false sentence, a missing pin, evidence cited but not in the tree, a run without a log), and 15 before the close; the texts were written by the one who knew the session best.

## From M4.5e1f session 2 (2026-12-29)

- **Decide a time rule by the hardest wrong program of several hands.** The session's own programs beside one read cell took 16 s, the auditor's 105 s; the rule changed three times in an hour, each time after another hand had written a program. Ask the auditor for slow wrong programs as an item of its own.
- **Ask first whether a form has a correct program at all.** Two plans carried "read-only blocks after a kept share"; one read of the function's `ensures` showed that such a function cannot return, but for `main`. The survey of a part begins with that question.
- **A prototype of the lowering, frozen as a binary, is the measuring tool:** 100 programs in 40 minutes, where edited Viper took a session.
- **Put the correct program without the cause beside each slow one** (here: without the keeping call): the base ends early in a false error and is no measure.
- **An inverse tool also proves the position maps,** or the proof says so: counsel found that the first one read `.vpr` files only.
- **A checkout made for a test suite needs `build/tools`, `build/edg` and the tools' environment** (`. build/env.sh`): two reruns went into finding that out; the first explanation named only half of it.
- **An agent that has not handed back may have finished its work:** the code was read from disk, frozen and proved while it still ran a test set nobody had asked for. Say in a briefing which runs are not wanted.
- **The full check's lanes are prepared while the audit runs:** they start within a minute of the last commit. A checkout of our own needs vlibc's remote `local` while the pin is not on GitHub (`git -C <checkout>/third_party/vlibc remote add local <clone> && git -C ... fetch local`): the local lane's first start ended in one second for it.

## From S21 session 1 (2026-12-30)

- **For a change that repairs a false alarm, the audit's first question is: which right programs does the base verify and the build refuse?** Regeneration of the whole corpus and the self-test were green each time, the refusal texts and the new tests wherever they ran, and six audits in a row then found such programs (four of F3, two of F4): the corpus holds few right programs of the shape that is being repaired. Compare the `.vpr` of the two builds first; only the programs whose Viper differs need Silicon.
- **A choice that the lowering makes from the loop's text** (does it use the member? does it give the block a value?) loses some right program whichever way it goes. Say at the planning which loss is allowed, or take a design that carries the fact in a ghost.
- **A limit that is put to the owner is a sentence that the next audit is told to refute.** Question 2308's first class was too narrow, and an audit that was asked for anything else would not have shown it.
- **Give each item a commit of its own from the start.** F4 waited behind F3 for four rounds, and what was finished waited with it.
- **List every expectation that a change touches by running the whole suites once on a scratch copy before the owner is asked:** 2304's list was read from the code and missed one fixture (2309).
## From the C++ library row, session 3 (2026-12-30)

- **An allow-list has two sides:** what it lets through and where it looks at all. The rule for template arguments was right after its third draft, and three re-reads more found lists that it never looked at. Write the second side the other way round: everything is judged unless a reason not to is shown.
- **A fix that a later part leans on lands before that part.** A hole that `main` has too does not block a commit; a program around it that `main` refuses and the later part accepts does. Ask an auditor for both.
- **A comparison that finds nothing is worth its distinct texts:** two runs of the front-end comparison read one usage message 296 times. The tools print the number of distinct texts now.
- **When the code changes, stop the proof that runs on the old one** and tell the agents that test it: the run on the final build is the only one that counts.
- **Static stages, proofs and test lists run side by side** (`internal/pending/cxx-library/s3/tools/static.sh`: 15 stages); only builds and the stages that rebuild `build/` stand alone.
- **Stop only through a guarded tool** (`stopours.sh` beside it; the accident of 2026-12-29: `internal/status.md`).

## From the C++ library row, session 4 (2026-12-30)

- **A check that stands in the user's program is attacked from the build's side too:** the first audit asked what the exemption lets a program read; the two that found something asked in which build the line passes although it should not.
- **A measurement sees the branches of its own machine only.** 1,794 names tried on Linux missed the one switch that works on macOS alone; a list of every name that the headers' `#if` lines test, read by hand against the result, took a minute and showed it.
- **A name that the library defines itself on another platform** refuses every ordinary build there: look for the `#define` of each name before it goes on a list.
- **An orchestrator's sentence in a briefing is no rule text:** "one line for each library under `#ifdef __linux__` stays accepted" contradicted the record; the agent that wrote the test asked, which was right.
