# Handoff after M4.6 session 10 (2026-12-21/22): question 667 committed (no configuration macro read in a verified file); the full check red on one Silicon timeout (the test passes alone; the owner stopped its rerun); next: M4.6 session 11, the final one (question 679)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**Three sessions ran at once on 2026-12-21** (the owner's choice): this one (M4.6 session 10, worktree
`.claude/worktrees/m4.6`, branch `m4.6`), **M4.7 sessions 1 and 2** (worktree `.claude/worktrees/m4.7`, branch `m4.7`,
questions from 700) and **S11** (worktree `.claude/worktrees/s11`, branch `s11`, questions 750 to 757, planned on
`main` in `ae534ff6`). Each rewrites this file at its close: **the owner merges the three** (§2 step 1).

**M4.6 session 10** built the owner's answer to question 672 (= 667) and closed M4.6's ten accepted sessions:
`0d353fb0` refuses a verified file's own read of a **configuration macro** (`config_macro_read`; decision 0011 item 4,
new sub-item; 213 exact names in six groups; five routes; reported last, one error per line) and, for question 676,
closes an older hole of the source scan (decision 0074 item 18); five reader shapes stay open and unsound (question
677, §5). Four audit rounds, seven builds; the owner answered 671 to 677 in the session.

## 1. State

- **Git.** Branch `m4.6` (this worktree) = `6e27aaf7` (= `origin/main` before S11's planning) + `0d353fb0` (question
  667) + the close. **Not pushed.** `main` (`ae534ff6`, S11's planning) is not in `m4.6`: the two touch no common
  file. The main checkout still holds the owner's answers to session 9's questions as an uncommitted edit of
  `internal/handoff.md` (recorded in `internal/questions.md`; the diff saved in
  `internal/pending/m4.6/s10/main-checkout-handoff-answers.diff`).
- **The full check** (`CERASTES_LONG=1 scripts/check.sh`, on the box, 24 jobs, `0d353fb0`): the tests 31,137 passed,
  **1 failed** (a Silicon timeout at 300 s under a shared box's load: `heldgroup_lend_strcpy_into_range_param_wrong.c`
  [c++20], a session 9 test; alone it passed both modes in 35 s here, and its rerun in the box's container passed), 12
  skipped; `check.sh` stopped there, and its later stages then ran on their own (its tail, verbatim): the VIR
  self-test (4,802 lowering and 1,418 rejection cases, 0 problems; its run 4,802 passed; its lint clean), the token
  table, the walker oracle and the docs green; the corpus lint read only the rerun's two files (the rerun had replaced
  `build/vpr`), so it rests on the differential (every existing `.vpr` byte-identical to the base's 12,696 clean
  files, the 17 new clean); the token table, run again here over c7's full regeneration (12,709 files) and its VIR
  cases, passed. Not "all green": a second full run (the plan's one more run), started at 03:42Z, was stopped by the
  owner at 03:47Z to move to the next session; the timed-out test moves to `tests/long` in session 11 (question 681
  (a)). Logs: `internal/pending/m4.6/s10/box-full-check.log.gz`, `box-remainder.log.gz`.
- **CI.** Run 50879192364 (the owner's push of `6e27aaf7`) **not read**: it stayed queued from 19:20Z to the close;
  the push's Docs run passed. **macOS is not run** for this session's
  changes: the paste gate and the reached names depend on each platform's headers, so every existing must-verify test
  meets them on macOS first in CI after the push.
- **Pins:** EDG `f6ef17b29e`, Silicon `6b540aa45e`, vlibc `3e4d20f`: unchanged.
- **Machines.** Cleaned on both (the status entry's "Cleanup"): no container, process or ref of this session left;
  the box's lane `~/cerastes-e1e2/base` at `0d353fb0`.
- **What session 10 left:** decision 0011 item 4's sub-item "No configuration macro read in a verified file" (the
  rule, its routes, the list's groups, the paste gate, the residuals), decision 0074 item 18's amendment (the reader;
  the open shapes), record 0075 item 14's S2; `internal/questions.md` "M4.6 session 10" (671 to 677 and the settled
  items); `internal/notes/m4.6.md` "Session 10", `m8.md` "From M4.6 session 10"; `internal/pending/m4.6/s10/`
  (`status-details.md`, the audit reports and probes, the list's evidence `667/`, the briefings, `tools/`, the parked
  macOS pins `parked/`, the state log).

## 2. Owner steps

1. **Merge.** In the main checkout, drop your answers' edit (they are recorded): `git -C
   /home/mborland/Documents/cerastes/cerastes checkout -- internal/handoff.md`; then merge `m4.6` into `main` (`git
   merge m4.6`: `main` has `ae534ff6` beside it, no common file, so not a fast-forward). M4.7's and S11's branches
   rewrite this file, `internal/status.md`, `internal/questions.md` and `plan.md` too: their close documents conflict
   with these by design; keep each session's own section. Then push. **This rule meets the other branches' tests only
   after the merge:** at this close, `m4.7` (`fa759b07`) added or changed 16 test files and `s11` (`cd75cad7`) none,
   and none of them names a listed or reached macro, holds `##` or names a pasting macro (a read-only scan); both
   sessions were still running, so the next session regenerates the merged tree first (§3).
2. **§8:** none open (678 to 681 answered at the close).
3. **Review** `internal/questions.md` "M4.6 session 10" (settled without you: with the advisor, route (a) (reached
   names), the 20 names the evidence added, the paste gate and its split from the pieces, Audit A2's B1 and B3
   remainder; by the orchestrator alone, Audit A4's N1 as the stated residual).
4. **CI after the push** is the first macOS run of this rule (§1).
5. **Start M4.6 session 11** (the final): `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6 &&
   claude --agent orchestrator --model opus --effort xhigh`, first message `M4.6, session 11, question 679
   (internal/handoff.md §3)`. It works on the branch `m4.6`; merging first (step 1) is fine, as is merging after.

## 3. The next session's first steps

- **M4.6 session 11, the final session** (the owner, 2026-12-22: "lets just do one more session ... which will be
  the final"; M4.6's eleventh). Its work is question 679 (a), the source scan's refusals, from this list; nothing else
  is owed but the carried should-fix items below, which it takes only if time allows:
  1. **CI first:** the push's run, macOS included (the paste gate and the reached names meet macOS's headers there
     first); a macOS-only refusal of an existing must-verify test is the owner's (fail closed).
  2. **The baseline** at the tip into `build/m4.6/s11/base` (`internal/pending/m4.6/s10/briefings/edg-backend-base.md`,
     with `s11` and the tip's hash), then the watchdog (`internal/pending/m4.6/s3/watchdog.sh`).
  3. **Record first** (invariant 6): decision 0074 item 18's amendment of session 10 lists the open shapes; the session
     turns them into refusals, each positive identification, each with a must-fail pin and a must-verify neighbour,
     in the shared reader `src/backend/pp_scan.cpp` (both channels: `__COUNTER__`/`_Pragma` and `config_macro_read`):
     (a) a lone carriage return in a verified file (X2; gcc and clang end a line there, EDG does not); (b) a comment
     opener after a header name on an `#include`/`#include_next`/`#embed` line, in a live or a skipped group, and a
     backslash inside a quoted header name (B3); (c) a comment opener on a `#warning` or `#error` line (B4: clang alone
     opens none); (d) a digit separator (`'` inside a pp-number) in a skipped group (X1: EDG reads a character
     literal); (e) if cheap, a byte from 0x80 glued to identifier characters outside comments and literals (B2), else
     it stays stated. Probes: Audit A3's in `internal/pending/m4.6/s10/audits/probes-a3.tar.gz` (`p/q07v_value.c`,
     `p/cr2_nomacro.c`, `p/q02_skipped_include.c`, `w/w2_qheader.c`, `w/w1b_warning.c`, `inc/i1_times_direct.c`, the
     `__COUNTER__` twins `k1_hdr.c`, `k2_digsep.c`, `k4_qheader.c`, `i2_times_counter.c`); `readergen.py`
     (`internal/pending/m4.6/s10/tests-tools/`) extended to these shapes, run against gcc-16 and clang-21.
  4. **Question 681 (a):** move `tests/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c` to
     `tests/long/memory/negative/` with `// timeout: 900`, as question 665 moved
     `heap_loop_param_atoms_write_under_reads.c` (`8099ef4c`; its expect line kept valid, a header sentence), run once
     with `--long`.
  5. **The upstream EDG check** of X1 and X2: build unmodified upstream main (a worktree of `~/Documents/compiler`,
     never its checkout) and run `q07v_value.c` and `cr2s_assert.c` without `<cerastes.h>`; if upstream shares X1, an
     `internal/edg_bugs/NNNN-*.md` in edgcpp/compiler#252's format (the owner files it; no EDG edit in this session).
  6. **Proofs:** the differential against the base pre-registered (every existing `.vpr` identical; rejections change
     only for tests the scan list names, each a flip for the owner), the audit (one full round, a fresh auditor; a
     re-read scoped to fixes), the pages (`verifying.adoc`'s "Preprocessor operations that change its state" and the
     limits sentence), then **the full check once, green** (it also settles session 10's red run).
- **Sessions running beside it:** M4.7 and S11 may still be live: count the machine limits across sessions, use your
  own box lane (`~/cerastes-e1e2/base`) and container, never another's; S11 and M4.7 do not touch `pp_scan.cpp` as far
  as their plans show (check before starting).
- **After the merge, regenerate first** (`scripts/regen_vpr.py` and `scripts/rejections.py` against each branch's
  tip): a test of M4.7 or S11 refused by `config_macro_read` (group H's ordinary names such as `fadd`, `exp10`,
  `pown`; a paste beside one-letter names) is a finding for the owner, fail closed.
- **CI first** (whichever session runs next): the push's run, macOS included; a macOS-only failure of an existing
  must-verify test through `config_macro_read` (a header that reaches a listed name, or a paste) is a finding for the
  owner (fail closed: a refusal, never a wrong proof).
- **The reader's open shapes, longer term** (§5): a later session (or M8's preprocessor work) replaces the
  scan's re-reading by the front end's own token stream and adds refusals for the shapes no token scan sees.
- **Carried should-fix items:** the parked macOS pins of Audit A1's S4 (`internal/pending/m4.6/s10/parked/`: their
  verdict on macOS is a guess; run them in CI once and pin what it gives); a false code comment
  (`annotation_checks.cpp`, `scan_config_macro_text`'s "nothing is reported here", Audit A4's S3); a check that the
  page's list of the 213 names equals `config_macros.cpp`'s table; `cerastes verify --help` lists `-U` (refused; Audit
  A's S4); a header's unreadable macro gives two errors for one cause (A4's N3); session 9's carried items (Audit B's
  guard test, the pages' finer limits, `object_identity.py`'s constants, Audit QL2's D1, D2, N1, the parked
  `ni_guard` tests, a read of 663's page text); the parallel lint side session (your request of 2026-12-19; its
  text: `git show 6e27aaf7:internal/handoff.md`, §3's last item).
- **An upstream EDG check** (X1, X2 of §5): build unmodified upstream main and run Audit A3's `q07v_value.c` and
  `cr2s_assert.c` without `<cerastes.h>`; if upstream shares them, each gets `internal/edg_bugs/NNNN-*.md` (the X1
  digit separator in a skipped group is the likelier bug; X2's lone carriage return is implementation-defined).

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
  many jobs as memory allows, not just 24; 2026-12-19: more than 24 at the weekend if the load is low; session 6 ran 80 of 172 cores (251 GB) and three `strcmp`
  long-tier runs passed 900 s, though they finish within 459 s on a quiet machine and session 5's check at 48 jobs was
  green: the cause is not confirmed; their limit is now 1800 s); the recipe:
  `internal/pending/m4.6/s10/briefings/full-check.md` (a bundle into the lane `~/cerastes-e1e2/base`, `docker run -d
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
- **Differentials** (session 10): run from a tree nobody edits (cut the snapshot first, hold every agent off `tests/`
  until it reports); a check over another session's lane or container never touches it (three sessions shared this
  workstation and the box on 2026-12-21: count the machine limits across sessions). A replaced agent's last report is
  read against the record before its successor starts (session 10's first edg-backend changed a rule as it went).
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes; a
  retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature; a new
  `.inc` under `src/` keeps its `git add -N`, and so does any new source file (`format.sh --check` reads `git ls-files`).
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

`internal/notes/m8.md` ("From M4.6 session 10" the newest), `internal/notes/s14.md`, `s15.md`, `m4.8.md`, `s12.md`,
`s13.md`, `s9.md`, `m5.md`, `m4.5f3.md`. M4.6's "Not built" list with its homes is record 0075's. Open after session 10:
- **The source scan's reader** (decision 0074 item 18, amended; question 677; **unsound**): a header name followed by
  a comment opener in two spellings, a non-identifier UTF-8 character glued to a name or a piece of one inside a
  computed `#include`, `#warning ... /*` (clang alone differs): there a hidden `__COUNTER__` or configuration macro
  reaches Viper; and two shapes the front end itself reads otherwise than gcc and clang, through which a wrong program
  verifies with no macro at all: a digit separator in a skipped group (X1), a lone carriage return (X2). Question
  679 (a): a short side session (§3).
- **Configuration macros off the list** (decision 0011 item 4; unsound in principle, stated): the feature-test and
  instruction-set macros (the owner's answer 672 (ii), M8); indirect macros a language-changing flag redefines through
  a system header (`CHAR_MIN`, `CHAR_MAX`, `math_errhandling`: question 678 (a)); the C++ library's own configuration
  macros (`_LIBCPP_STD_VER` ...); a system macro's paste fed by a program macro in a system `#if` (none found).
- **A byte from 0x80 in a `-D` body** is read by the front end otherwise than by the compilers (Audit A4's N4, warning
  #870): not followed; an unfollowed lead for the reader's work.
- **The paste limit** (fail closed): a program that reaches a paste and whose identifiers spell a listed name when
  joined is refused (`u`, `n`, `i`, `x` and a `CAT` macro: `unix`); accepted (question 680 (a)).
- **Rule P's homes**, **question 668's listed limits**, **the lint's open items**, **Part M's `argv[i]`**, **the
  checker's crash on deep `ensures`**: as session 9 left them (`internal/notes/m8.md`, `m4.8.md`).

## 6. Process notes

`internal/notes/process.md`, "From M4.6 session 10": a hand-written source reader meets a new disagreement each audit
round (prefer the front end's tokens); re-measure an inherited mechanism before giving it new targets; put a soundness
argument in front of the auditor before building on it; a differential on a moving tree is a preview only.

## 7. Acceptance

M4.6 session 11 (the final): question 679 (a)'s refusals with their record amendment (decision 0074 item 18), pins,
audit and commit; question 681 (a)'s move of one test to `tests/long`; the upstream check of X1 and X2; CI read; the
full check once after the last code change, green; the cleanup on every machine; the status entry (60 lines at most)
and this file (250 lines at most); `plan.md`'s M4.6 row closed (eleven sessions).

## 8. Questions for the owner

None open. Questions 678 to 681 were answered with their recommendations at the close (the owner, 2026-12-22:
"Follow recommendation for all 4"; `internal/questions.md`, "M4.6 session 10's close").
