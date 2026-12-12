# Handoff after M4.5f3 session 3 (2026-12-11) — Parts E and G committed; the preprocessor channel of every annotation macro found and closed; the next session is M4.5f3, session 4, from Part L

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f3 (Lemmas and ghost sequences), session 3 of six (likely seven), is done:** Commit 4 (Part E: EDG pinned at the
ghost series' tip `f6ef17b29e`, `cerastes::ghost` registered, all ghost code refused) and Commit 5 (Part G: ghost locals
and ghost assignments, a getter call in a `check` and in ghost code, record 0074 items 13, 15, 17 and 18's sweep both
ways) are cut and audited (on Opus, by the owner's choice; the last fix round and the lint's last fix re-read after
Commit 5, Audit G7). **Audit G found that every annotation macro,
`CERASTES_CHECK` included since M2, let `__COUNTER__` or `_Pragma("push_macro")` in an annotation change the program
cerastes reads and not the one gcc and clang build (a wrong program verified).** With the owner's answers (Q-s3-4,
Q-s3-8) Commit 5 refuses both in the program's own files; five re-reads (G2 to G6) each found one more route, each
closed by a fail-closed change (the class is not provably closed: record 0074 item 18, "Open"); the precise rule is
the fork's (M5b). **The full check: GREEN** on the box (`c861c6dd`, long tier, 48 jobs, 1 h 45 min: 24,783 tests passed, 0 failed) at its
second run; the first (`4813b112`) failed on one new test that named a header path only this workstation has (fixed). The plan:
`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`; the rule text: `internal/decisions/0074-ghost-sequences-and-
ghost-code.md` (it wins over the plan; items 15, 18 and 20 were amended this session).

## 1. State

- **Git.** Branch `m4.5f3` (worktree `.claude/worktrees/m4.5f3`) = `main` (`99aa3ed7`) + `6cbd327f` (Commit 4),
  `4813b112` (Commit 5), `c861c6dd` (the full check's one test fix) and the close-out commits. **Not on `main`, not pushed** (§2).
- **EDG** pins `f6ef17b29e`, the tip of the fork branch `cerastes-ghost` (an ancestor of the fork's `cerastes`
  `f60b5cabed`, which the owner pushed; record 0001's pin history). The fork's upstream merge stays M5b's (question 579).
- **Known open and UNSOUND: a wrong C++20 program verifies through the preprocessor channel** (Audit G7, after
  Commit 5; recorded open by the owner's rule Q-s3-8; record 0074 item 18, "Open"): a lone `'` as the left operand of an
  unchecked paste (a three-operand paste macro whose middle operand is empty) re-splits an ordinary string literal into
  live tokens (`internal/pending/m4.5f3/s3/probes.tar.gz`, `audit-g7/y03_lone_quote_verify.cpp`). The same hole, in
  every form, is on `main` since M2 for every annotation macro; question 1 of §8 asks when to close it. Also open: the
  rest of item 18's "Open" list, and the older lint hole (home S9, the owner's; `internal/notes/s9.md`).
- **Worktrees kept for the row:** `m4.5f3-fork` (the series) and `m4.5f3-edg` (removed at the row's close).
- **Machines.** The box's lane `~/cerastes-e1e2/base` is left at `c861c6dd` with its build (kept for the next full check;
  a bundle from a commit it holds, e.g. `c861c6dd..m4.5f3`; its EDG submodule fetches the pin from `origin`); no container
  of ours on either machine. Under `build/m4.5f3/` only small files remain (the records are in
  `internal/pending/m4.5f3/s3/`). The older rows' `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze` are kept, as before.
- **What session 3 left in the repository:** Commits 4 and 5; records 0074 (items 15, 18, 20 amended), 0001, 0007,
  0008 amended; `internal/il-inventory.md` (spec-only code in the IL); `internal/questions.md` ("M4.5f3 session 3");
  `internal/notes/` (`m4.5f3.md` for Parts D and L, `m5.md`, `s9.md`, `process.md`); the session's reports, briefings,
  audits, state log, probes and tools under `internal/pending/m4.5f3/s3/` (its README lists them).

## 2. Owner steps

1. **Merge session 3:** `git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f3` on `main` (a
   fast-forward), then push `main` when you want it on GitHub. **Watch the three `every` CI profiles** (`macos-27`,
   `ubuntu-26.04`, `windows-wsl2`): their first run against the new EDG pin `f6ef17b29e`, and the first of Commit 5's
   preprocessor rule on Apple's headers: the rule reads each platform's system macros, and its proof that it refuses no
   existing program covers glibc and libc++ 21 only (a macOS over-refusal would fail closed, as a red test).
2. **Start M4.5f3, session 4:** `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3 && claude
   --agent orchestrator --model opus --effort xhigh`, first message `M4.5f3, session 4, from Part L`.
3. **Review** the questions settled without you (`internal/questions.md`, "M4.5f3 session 3", Q-s3-5 to Q-s3-7) and the
   end-of-session advisor review in the status entry.
4. **Fable:** Part L is the row's most soundness-critical part (lemmas: item 18's conditions); its audit was planned on
   Fable. If your weekly budget has reset, say so in the first message; else say which model the audits use.

The weekly budget for all models has been reset

## 3. The next session's first steps

- **First, the owner's answer to §8 question 1** (default: a short round on the preprocessor channel's lone-quote route
  before Part L, with an Opus or Fable re-read). **Then M4.5f3, session 4, Part L** (the plan's §5: Part L, lemmas, record 0074 items 16 to 18; then Part M, item 20):
  read the plan, this file, record 0074 all of it (item 18's "The preprocessor channel" is new and long),
  `internal/notes/m4.5f3.md` "From session 3". Part L owes what record 0074 item 16 lists (a lemma at file scope in no
  namespace with a unique name; the forms EDG accepts in spec-only code that cerastes refuses; a `_Noreturn` call), and
  the notes' Part L items (placement's single net, the reverse sweep's reach, a lemma's locals). Part G's sweep
  (`annotation_checks.cpp`) refuses a lemma and a lemma call today with a message naming Part L.
- **Part M** with the owner's answer to Q-s1-1: the second row on a method's AND a loop's `decreases` line with an
  instance measure (a hand-made `.vpr` pin for the loop form); its briefing is drafted:
  `internal/pending/m4.5f3/s3/briefings/part-m.md`.
- **Later rows:** M4.6 (its planning reads `internal/notes/m4.6.md` and §8 below); S13 and S14, any time after M4.5f3
  and before M4.8; M5b's fork work now includes the precise preprocessor rule.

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
  self-test `lc` cases through `run_tests.py --expect-passed <n>`; clean up wherever it ran. The box lane fetches the pinned fork commit from `origin` (pushed).
- **The EDG fork** (M4.5f3): edited only in a worktree of `~/Documents/compiler` (the clone's own checkout is the
  owner's); a build against it with `CERASTES_EDG_SRC` only in a cerastes worktree of its own (it rewrites
  `build/env.sh`); the EDG suites on the box by `internal/notes/side-sessions.md` lines 59 to 125, never beside a box
  full check; never rebase or force-push; no upstream merge in M4.5f3 (question 579); the owner pushes.
- **Agents' context:** in M4.5f3 sessions 1 to 3 most agents passed 300k tokens within one part (session 3: 20 agent
  instances, 9 of them auditors): brief a fresh instance from the state file for each new part or each
  audit round's fixes rather than resuming.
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

`internal/notes/m8.md` (the forms M4.5f3 sends there; **new from session 3:** a ghost local of `bool` or enumeration
type, `decreases` naming a ghost local, a ghost local inside `cerastes_forall`, ghost code in the selected branch of `if
constexpr`), `internal/notes/s14.md`, `internal/notes/m4.6.md`, `internal/notes/m4.8.md`, `internal/notes/s12.md`,
`internal/notes/s13.md`, `internal/notes/s9.md` (the lint's open admissions; **new:** a `pf_` callee row in a ghost value
compared without grouping, fail closed), `internal/notes/m5.md` (M5b: the fork's upstream merge, the B5 option Q, **new:**
the precise preprocessor rule; a paste onto `__VA_OPT__` or after an empty operand raises no #1665, an `edg_bugs`
candidate). From session 3's audits (`internal/pending/m4.5f3/s3/audits/`): the reverse sweep is reached by no program
EDG accepts (tested with a private build); the walk mode (`cerastes-fe.sh`) refuses every placed ghost statement;
`#ifdef __CERASTES__` is a channel by design (record 0074 item 18, "By design"); the driver's `is_cerastes_name` lacks
`ghost` (as it lacks `decreases`, `owning`: fail closed, the back end refuses). Older gaps: session 2's (two second nets
of the fork; the fork's `cpfe-cp` debug abort on a statement expression; a ghost attribute from a macro in C before
C23) and session 1's (a `cerastes_forall` in a type in code; the length row's text; `&cerastes_seq_at` tags).

## 6. Process notes

`internal/notes/process.md` (M4.5f3's sessions 1 to 3 moved there). The one that matters most for session 4: an
approximating rule attacked round by round keeps yielding routes; agree early with the owner how many rounds before the
precise rule.

## 7. Acceptance

Each session's acceptance is in its plan; the results of finished sessions are in `internal/status.md`.

## 8. Questions for the owner

1. **When is the lone-quote route of the preprocessor channel closed?** **UNSOUND:** a wrong C++20 program verifies
   (Audit G7: `CAT3('` with an empty middle operand pastes a lone quote onto a string, which EDG re-splits without a
   diagnostic; the scan reads it as one string). It needs a contrived macro and is older than this row in kind (every
   annotation macro since M2). **Facts:** the audits' recommended fix is small and fail closed: refuse an empty-middle
   paste chain `## p ##` in own files and reachable macros (its cost on the pinned headers is not measured) and a lone
   `'` or `"` token; the precise rule is the fork's (EDG reporting `__COUNTER__` expansion and `_Pragma` execution, M5b).
   *Options:* (a) a short round at the start of session 4, before Part L (about 1.5 hours with its re-read;
   recommended: a known wrong verification should not wait for M5b); (b) leave it to M5b's fork rule, as your answer
   Q-s3-8 said for routes found after the last round; (c) close it in its own small row before M4.6. *Default if
   unanswered:* (a).

Option a.

2. **How is a zero-terminated string of unknown length encoded (for M4.6's planning)?** **Fail closed either way:**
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

Option a.
