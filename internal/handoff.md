# Handoff after M4.5f3 session 2 (2026-12-11) — Parts B and P committed; the fork series audited, fixed and merged; the next session is M4.5f3, session 3, from Part E

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f3 (Lemmas and ghost sequences), session 2 of six (likely seven), is done:** Commit 2 (Part B: sequences over
predicates, record 0074 items 3, 8 to 10, with F3's flips) and Commit 3 (Part P: VeriFast's `reverse.c` and `sum_full.c`
ported whole, both verify) are cut, each audited (B, B2, B3; P), no wrong verification found. The fork lane finished the
EDG series for ghost code and merged it into the fork's `cerastes`; Audit F then found six ways ghost code could still
change what real code means (none reachable through `cerastes verify` today); all are fixed in the series and re-read
clean (Audits F2, F3, F4); the series' tip `f6ef17b29e` is merged into the fork's `cerastes` (`f60b5cabed`), the suites
clean at both. **The full check: GREEN** on the box (`1ee65a52`, long tier, 24 jobs, 2 h 10 min: 24,126 tests passed, 0
failed) at its second run; the first stopped at the harness self-test on your Dependabot bump of `actions/setup-node`
(fixed in `1ee65a52`).
The plan: `.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`; the rule text: `internal/decisions/0074-ghost-sequences-
and-ghost-code.md` (it wins over the plan; items 3, 8, 10, 14 to 16, 18, 19 were amended this session).

## 1. State

- **Git.** Branch `m4.5f3` (worktree `.claude/worktrees/m4.5f3`) = `main` (`7deedf9e`) + `96c7c94d` (Commit 2),
  `b57c25e8` (Commit 3), `bd95d058` (the fork series' documentation), `1ee65a52` (the harness's CI guard follows your
  Dependabot bump of `actions/setup-node`, PR #44: until this branch is merged, `main`'s `check.sh` and CI are red at
  the harness self-test) and the close-out commit(s). **Not on `main`, not pushed** (§2).
- **No wrong program that verifies is known.** Open and NOT fail closed, older than this row, about the Viper lint and
  not a C program: the plain-contract permission hole (home S9, the owner's; `internal/notes/s9.md`).
- **EDG** pins `f0ed5525af`, unchanged (Part E moves it). **The fork** (local, unpushed): the branch `cerastes-ghost`
  in the worktree `.claude/worktrees/m4.5f3-fork`, tip `f6ef17b29e` (33 commits on the pin: S1 to S6 of session 1,
  record 0074 item 14 (vii) and (viii), Audit F's and F2's fixes, recordings, each re-read (Audits F2, F3, F4: the tip is clean); documented in
  `internal/upstream/attribute-registration.md` §5.15, rows S1 to S31); the fork's `cerastes` = `f60b5cabed`
  (the first merge `53fc340af0` of session 2, then the second merge `f60b5cabed` of the fixed series (its suites: the known 9 and 6)); `cerastes-ghost-fp` (session 1's prototype) kept
  for reference; the clone's own checkout is the owner's branch `219`, untouched. **The pin guard holds:**
  `cerastes-ghost`'s tip is an ancestor of the fork's `cerastes`. **Part E pins `cerastes-ghost`'s tip, not the
  merge** (the merge carries the box session's upstream merge, M5b's; question 579).
- **Worktrees kept for session 3:** `m4.5f3-fork` (the series) and `m4.5f3-edg` (detached at `7deedf9e`, clean; its
  `build/override/cerastes-fe` is built against the series WITH the probe registration row, never committed; the
  patch is `internal/pending/m4.5f3/s2/tools/fork/probe-edits.patch`). **vlibc** `1636715`, **vlibm** `1e6982e`.
- **Machines.** The box's lane `~/cerastes-e1e2/base` is left at `1ee65a52` with its build (kept for the next full check;
  a bundle from a commit it holds, e.g. `1ee65a52..m4.5f3`); the fork lane's `~/cerastes-edg-suites/` (recreated by
  this session) is removed; its scripts (`run.sh`, `cmp_run.py`, `shim/`) are in `internal/pending/m4.5f3/s2/tools/fork/box/`; no container of ours on either
  machine. Under `build/m4.5f3/` only the session directories' small files remain (the records are in
  `internal/pending/m4.5f3/s2/`). The older rows' `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze` are kept, as before.
- **What session 2 left in the repository:** Commits 2 and 3; record 0074's amendments; `internal/notes/m8.md` and
  `s9.md` entries; `internal/questions.md` ("M4.5f3 session 2"); the session's reports, briefings, audits, state log
  and tools under `internal/pending/m4.5f3/s2/`.

## 2. Owner steps

1. **Merge session 2:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f3` on `main` (`main`
   has not moved: a fast-forward), then push `main` when you want it on GitHub. It also turns `main`'s `check.sh` and
   CI green again: since your Dependabot merge (PR #44) the harness self-test pinned the old `setup-node` SHA (`1ee65a52`).
2. **Push the fork before session 3 moves the pin:** `git -C ~/Documents/compiler push cerastes-verifier cerastes`
   (it holds the series, both merges and the box session's upstream merge; `cerastes-ghost` too if you want the
   branch on GitHub: `git -C ~/Documents/compiler push cerastes-verifier cerastes-ghost`). Until then the new pin is
   fetched from `fork-local`, and the box lane needs a bundle of the fork.
3. **Start M4.5f3, session 3:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3 && claude
   --agent orchestrator --model opus --effort xhigh`, first message `M4.5f3, session 3, from Part E`.
4. **Review** the eight questions settled without you (`internal/questions.md`, "M4.5f3 session 2"), and **answer §8**
   (both fail closed; each has a default).

## 3. The next session's first steps

- **M4.5f3, session 3, from Part E** (the plan's §5; Audit F is clean, so the plan's fallback "Part M, then Part D" is
  not needed): read the plan, this file, record 0074 all of it (items 13 to 18 now carry Audit F's rules: (vii) to
  (xii), the B1/B2/B3/B5 paragraphs, item 18 (i) restated with the sweep in both directions, what Parts G and L owe),
  `internal/pending/m4.5f3/s2/state/orchestrator-state.md` only for the agents' report paths.
- **Part E (Commit 4):** `third_party/edg` to `cerastes-ghost`'s tip `f6ef17b29e` (fetched from `fork-local` until the
  owner pushes; the box lane needs a bundle of the fork); register `ghost` as `{"ghost", "(D)", "r|v|s", RAF_NO_FLAGS}`
  (the patch above has the row); every spec-only entity and statement refused (`ghost`, naming Parts G and L) with a
  pin; record 0001's pin row and history, record 0007's amendment, `internal/il-inventory.md`. Proof F4: byte-identical
  regeneration, walker goldens unchanged, `rejections.py --base` with `rejtexts.py`, the VIR self-test (the fork lane
  measured F4 at each tip: 7,130 cerastes test files, walker and diagnostics, 0 differences; repeat it on the real
  build). Session 3's handoff names the three CI profiles to watch after the owner pushes the new pin.
- **Part G (Commit 5)** then as planned, with what record 0074 items 15 and 18 now say it owes (each with a must-fail
  test): the sweep both ways (an unmarked statement's reference to a spec-only entity refused; ghost code in a
  `constexpr`/`consteval` function or a lambda refused), no attribute inside a ghost declaration, a jump past a ghost
  local's initializer, `throw` in ghost code. Part L's list is in item 16 (a lemma at file scope in no namespace with
  a unique name; the forms EDG accepts in spec-only code that cerastes refuses; a `_Noreturn` call).
- **Later rows:** M4.6 (its planning reads `internal/notes/m4.6.md` and §8 below); S13 and S14, any time after M4.5f3
  and before M4.8.

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **The owner's 15-minute rule (2026-12-09):** "In the future if it's more than 15 minutes waiting on me for an answer
  just proceed with the recommended one and log it": a question that waits on the owner more than 15 minutes gets its
  recommended (fail-closed) answer, built and logged in `internal/questions.md` and the status entry for review; a stop
  with no fail-closed option still waits.
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed):** at most **12 concurrent verifier
  runs across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker
  each count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; the orchestrator
  gives each agent its share in every briefing and watches `pgrep -c java`. **One `run_tests.py` runner at a time.** A
  mutation lane keeps its Viper in a private `--vpr-dir`. `scripts/lint_viper.py` starts ONE JVM (its token check):
  it may run beside a few verifier runs. **No-Silicon probes go through the regeneration hook**
  (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`): `CERASTES_JAVA=/bin/false` is ignored by
  the driver. If the desktop dies, resume with `--resume`.
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line. A new test's `expect:` line may be
  corrected after its first run, each listed in the status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build, `internal/encoding.md`,
  `internal/il-inventory.md`; il-analyst: `src/vir`, `src/viper`, one holder of `lower.cpp` at a time; test-mutator:
  `tests/`, the doc examples, the harness, `scripts/viper_mutate.py`; the lint-owner, a test-mutator instance: the
  lint). M4.5f3 adds an edg-fork agent (an edg-backend instance) for the EDG fork. Only the orchestrator calls the
  advisor. Agents write reports to `build/<session>/<role>-report-<n>.md` too. Replace an agent at about 350k tokens
  of context, from its state file.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (a push notification, then the dialog); the 15-minute rule above; the rest at the close, each in full: whether it
  is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change; the box has no job cap from 21:00 to 05:00 UTC (24 jobs outside it); the recipe:
  `internal/pending/m4.5f3/s2/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
  --init`, `scripts/bootstrap.sh --build-only`, then `CERASTES_LONG=1 scripts/check.sh`); remove the lane's old
  `build/s<n>-check.log` first or judge by the exit file and the log's time; before it, the session's new VIR
  self-test `lc` cases through `run_tests.py --expect-passed <n>`; clean up wherever it ran. **After M4.5f3's pin move
  the box lane needs the fork's commits too** (a bundle as its `fork-local`) until the owner has pushed the fork.
- **The EDG fork** (M4.5f3): edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the
  owner's); a build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own (it rewrites
  `build/env.sh`); the EDG suites on the box by `internal/notes/side-sessions.md` lines 59 to 125, never beside a box
  full check; never rebase or force-push; no upstream merge in M4.5f3 (question 579); the owner pushes.
- **Agents' context:** in M4.5f3 sessions 1 and 2 most agents passed 300k tokens within one part (session 2: 20 agent
  instances; the lint-owner 573k, the fork lane 559k): brief a fresh instance from the state file for each new part
  or each audit round's fixes rather than resuming.
- **Audits and commits by snapshot** (`internal/notes/process.md`): each item's snapshot cut through a temporary index,
  its audit on an audit worktree (`git worktree add --detach`, `third_party/*` and `build/edg`, `build/tools` symlinked
  to the main worktree's, the frozen binaries and a `build/env.sh` pointing at them). A lint audit's oracle is the base
  lint. Audits first, the mutation lane after.
- **Proofs of a reworded refusal:** `rejections.py --base` sees tag and line only; compare the raw outputs of every
  rejection run (`internal/pending/m4.5f5/s4/tools/rejtexts.py`; `internal/notes/process.md`).
- **Worktrees and builds:** each execution session works in its row's worktree, serializes builds with `flock
  build/<row>/build.lock cmake --build build/cmake`, and freezes binaries per proof.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes;
  a retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature; a
  new `.inc` under `src/` keeps its `git add -N`.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` (the forms M4.5f3 sends there: a predicate's value parameter, the three termination limits
and D5, array values, ghost and sequence forms with no consumer; **new:** a sequence getter that ends in exit status 3,
record 0074 item 8's listed limit, and two null instances at a call or in a contract or three in an invariant),
`internal/notes/s14.md` (a walk that keeps its list or tree; `push_all.c`), `internal/notes/m4.6.md` (strings),
`internal/notes/m4.8.md`, `internal/notes/s12.md`, `internal/notes/s13.md`, `internal/notes/s9.md` (the lint's open
admissions; **new from session 2:** the framing-row exception refuses a `pure` function of two sequence arguments (fail
closed); a constants-only condition admitted in a getter's value), `internal/notes/m5.md` (M5b: the fork's upstream
merge; **new:** the fork's general rule against hiding by a mixed overload set, record 0074 item 14's B5 option Q).
From session 2's audits (in `internal/pending/m4.5f3/s2/audits/`): two second nets of the fork that no test reaches
now (the position comparison of B1, B3's net for a spec-only `operator new`); a debug-only checking pragma makes the
fork's `cpfe-cp` abort on a statement expression in a registered attribute's argument outside `edgy`'s faster mode,
older than the series and not cerastes's path (the test `GH-spec-only-stmtexpr-ok` says so); a ghost attribute that
comes from a macro is a syntax error in C before C23 (cerastes refuses C before C23 anyway). From session 1 (unchanged):
a call of `cerastes_forall` or `cerastes_old_value_` inside a type in code is not reported (unevaluated only); the
length row's text names `unsigned long` where the record says `size_t` (cosmetic); `&cerastes_seq_at(…)` is refused
with different tags in C and C++ (both fail closed).

## 6. Process notes

`internal/notes/process.md`. From M4.5f3 session 2: (1) a spike's hand-written Viper can leave out rows the encoder
writes (S60 (c) had no back-edge leak rows): run the first real emitted files of a part early, as this session's first
run did with the three whole functions. (2) Silicon reports a failed conjunction once per failed conjunct; one cause,
one C error needs one row with one text (the driver removes a repeated rendered error). (3) A lint rule fitted to real
files can weaken an older refusal: run a differential against the base lint on the base's Viper (Audits B2 and B3 did,
5,329 and 11,032 mutants). (4) A local emulation of `edgy` misses the harness's flags and the generated-code compile:
prove fork commits under `edgy` itself. (5) Drafting the next part's tests beside the current part's close (Part P)
let the full check start about an hour earlier. (6) A fork agent's fix taken after the last re-read needs its own
re-read before a pin moves to it (Audit F4). From session 1: (1) a header macro that names its operand twice makes
every specification call in it look like a call in code; (2) re-read every fix, the lint's too; (3) `viper_mutate.py`
cannot show a part's boundaries: weaken each new row by hand; (4) agents' contexts fill within one part; (5) a test
generator's files are edited by hand once in the tree.

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`.

## 8. Questions for the owner

1. **How is a zero-terminated string of unknown length encoded (for M4.6's planning)?** **Fail closed either way:**
   strings are not built; every option only decides what M4.6 builds and whether S14 runs before it. **Facts**
   (run on the pinned Silicon in cerastes's emitted style, with no `inhale` and no new axiom:
   `internal/pending/m4.5f3/planning/spike-str.md`): your direction was wands first, and the other front ends'
   way if wands do not work or offer no benefit. **Wands work:** a recursive predicate over the characters with a
   length getter and the wand loop verifies `strlen` in both loop forms, an in-place writer with no user
   invariant, and callers that hold a literal, a range, a substring or a string passed on (two lemma methods,
   written once, convert a range to the predicate and back); it needs the whole wand machinery of S14, a ghost
   cursor for index loops and a conversion before any `s[i]`. **A range with a ghost length works too,** and when
   the encoder supplies the length from a first-zero function over the range the caller holds, it needs no
   annotation at a call, no wand and no lemma, reads `s[i]` directly, and its bodies are today's range-loop rows;
   an in-place writer needs two more invariants from the user. Both cost about the same in time (10.8 s against
   12.3 s for a 32-character literal). What separates them: **a string inside an owned structure** (your own
   example, `CERASTES_OWNING char *name` in a node) nests naturally as the predicate, while the range form needs
   the length stored beside the pointer: a ghost field, which has no place another compiler ignores
   (`syntax.md` §1) and is not built. *Options:* (a) the range with the encoder-supplied length for parameters and
   locals; a string inside a structure stays refused in M4.6 (M8, or a later row): M4.6 needs no wand, S14 stays
   after it (recommended: it is what M4.6's consumers, `strlen`, `memcpy`, `memcmp` and vlibc's `<string.h>`,
   need, with the least new machinery); (b) the predicate with wands for every string: S14 runs before M4.6, and
   M4.6 is larger (the conversion lemmas at every call that holds a range, the ghost cursor); (c) both: the range
   form for parameters and locals and the predicate for a string a structure owns, bridged by the two lemmas: the
   string payload is built in M4.6, at the cost of S14 first and about one more session. *Default if unanswered:*
   (a), decided again at M4.6's planning against its consumers.

2. **Q-s1-1: does the `decreases` line of a LOOP with an instance measure also get the second map row of record 0074
   item 20?** **Fail closed either way:** an unmapped Silicon error ends a run with exit status 3, never a
   verification. **Facts** (probe P91 (c), `internal/pending/m4.5f3/s1/`): at a method, Silicon's error
   `predicateinstance.no.access` ("Accessing predicate instance might fail") stands at the method's `decreases` line
   beside the mapped `termination` at the call, and item 20 maps it (your answer 570); at a loop, four loops made to
   fail the same way each gave one mapped error and no unmapped one: Silicon reads a loop's measure at the loop's head
   with the invariant held, not at a call with the node open. **Options:** (a) the row on a method's line only, a
   loop's as today (recommended: it is the only form with a failing program to test it, invariant 2); (b) a row on a
   loop's line too, with no must-fail test (a `.vpr` pin made by hand). *Default if unanswered:* (a), built in Part M
   (session 4).
