# Handoff after M4.5f2 session 2 (2026-12-07) — the next session is the planning of M4.5f4 (Recursive owning fields)

**Who reads this:** every session, all of it, after `CLAUDE.md`. It is kept short on purpose (owner, 2026-12-04: at
most 250 lines; it holds the state, the next session's first steps, the owner's steps and the open owner questions).
Everything else is in `internal/notes/` (`internal/notes/README.md` lists the files), `internal/questions.md` (every
settled question) and in git. A session adds nothing here but its own state, steps and open questions.

**M4.5f2 (Recursive predicates) is done** in two sessions of the planned four (record 0070 accepted). The next row of
`plan.md`'s "The order of what is left" is **M4.5f4 Recursive owning fields** (row 2: `struct node { CERASTES_OWNING
struct node *next; ... }`, a list whose ownership is stated on the field), which needs **a planning session first**
(`plan.md`, "Session protocol": a plan in `.claude/plans/m4-5f4-<topic>.md`, approved by the owner); its inputs are
`internal/notes/m4.5f.md` (sections M4.5f2 and M4.5f4: the predicate code as built, the four facts of question 554)
and record 0070.

## 1. State

- **Git.** Branch `m4.5f2` (worktree `.claude/worktrees/m4.5f2`) on `main`'s `31b0c0b4` (`main` = `origin/main`; the
  owner fast-forwarded it to session 1's close and merged three side sessions): the vlibc pin back to 1636715
  (`690e0012`, the owner's answer), Commit 4, predicates in loops and measures (`74a9e56b`), its self-test file in the
  pinned format (`2176084e`), Commit 5, the ports of `sum.c` and `popn.c` (`267f2bd5`), the lint's follow-up after audit DL (`6471ecd7`), Commit 6, M4's acceptance test, the tutorial chapter and the pages (`435061e5`), and the close (after `6471ecd7`). **Not
  merged, not pushed.**
- **Built** (record 0070 and its three "As built" sections, the last for Part D): everything of the row — recursive
  predicate bodies, nullable instances, value clauses and the category `fold`, recursive getters, `fold`/`unfold`,
  instances, getter applications and `cerastes_old_value` in loops, getter measures, the ports `stack.c`, `sum.c` and
  `popn.c`, M4's acceptance test `tests/memory/list_push_pop_length.c`, the tutorial chapter "Predicates and a linked
  list" and the reference pages. **The row is done**; record 0070 is accepted.
- **The full check** **is green** (the box, long tier, 24 jobs, 2026-12-07 04:48Z to 06:38Z) on the finished tree
  without the lint's follow-up (snapshot `09b20ff6` = Commit 5 + Part F's tests and pages): tests 21,106 passed, 0
  failed, 12 skipped; `lint_viper` 8,852 files clean; the VIR self-test 4,242 + 912 cases, 0 problems; the harness
  self-test 1,306 OK (the vlibc case included). The lint's follow-up got its targeted runs (a regeneration of the whole
  tree, 8,854 files, linted clean with it; its three test scripts pass), and audit F's page edits a docs rerun..
- **No wrong program that verifies is known.** Audit D found none (90 feasibility runs, every leak path it probed
  reported); its two re-reads, audit E and audit F found no blocking issue. The Viper lint (a guard against encoder
  bugs, not part of `cerastes verify`) gained Part D's rules, the leak-row presence rule at a method's end (the owner's
  answer) and at every loop that calls an allocating method (audit DL's first finding, closed and re-read). **Two lint
  admissions stay open**, "blocking" by audit DL's criterion (hand-edited Viper that lints clean and then verifies a
  must-fail test) and fail closed for cerastes's own output: (B) an owner-site loop that calls no allocating method
  need not hold its back-edge rows (the unfinished part of the presence rule you approved), (A) the token row's
  exemption may name any pointer (code from before this row): §8, Q-S2-2; `internal/notes/s9.md`.
- **EDG** pins `f0ed5525af`, unchanged. **vlibc** `1636715` (on cerastes-verifier/vlibc's `main`), **vlibm** `1e6982e`.
- **Machines.** The box `matt@clang4.cpp.al`: the lane `~/cerastes-e1e2/base` detached at `09b20ff6` (its parent `267f2bd5`
  is on the branch: the next bundle is `267f2bd5..<branch>`), vlibc 1636715 there; no container or process of ours
  (the containers `cerastes-vlibc-shim*`, `fedora` and `vigilant_brahmagupta` are not ours). This workstation: the
  worktree `.claude/worktrees/m4.5f2` (built; `build/m4.5f2/s1/` and `s2/` hold the sessions' reports, audit reports and
  state files, git-ignored); no container or process of ours; the refs `refs/tmp/e2-s4-frz4` and `refs/tmp/f1-s1-freeze`
  kept (the parked freeze, **never to be deleted**).

## 2. Owner steps

1. **Review and push.** `main` (= `origin/main`, `31b0c0b4`) is an ancestor of the branch `m4.5f2` (session 2's
   commits, the last its close; checked at the close), so `main` fast-forwards to `m4.5f2` if you agree: `git -C
   /home/mborland/Documents/cerastes/cerastes merge --ff-only m4.5f2` on `main`, then `git -C
   /home/mborland/Documents/cerastes/cerastes push origin main`. Nothing new in the EDG fork; vlibc 1636715 is pushed.
2. **Answer the two questions in §8** (neither is a soundness matter for `cerastes verify`; they decide where two fixes live).
3. **Start the planning of M4.5f4** (a planning session, `plan.md`'s "Session protocol"), from `main` after step 1.
   **Keep the worktree `.claude/worktrees/m4.5f2`** until the lint's freeze (S9) or Q-S2-2's session: its
   `build/m4.5f2/s2/` (git-ignored) holds the audit reports record 0070 cites, the lint's mutant corpora
   (`lint-corpus/{PD,PE,PO,DL1,DL2}`) and their generators (`lint-draft/`); the four mutants that verify are committed
   under `internal/pending/m4.5f2/s2/dl-mutants/`. The branch `m4.5f2` can go after the merge.
4. **Review the points settled in session 2** without you: the block "M4.5f2 session 2" of `internal/questions.md`
   (a `do ... while (cond)` predicate loop refused; `cerastes_old_value`'s arguments as formals; a predicate loop
   refused beside any `requires` atom, owner, address-taken, structure or array local, or, in `main`, a global; the
   lint's literal `label l_end` rule; the two-chunk limit listed; the question-160 corrections; `stack.c`'s corrected
   header).

## 3. The next session's first steps

- A planning session: `plan.md` (all of it), this file, `internal/notes/m4.5f.md` (M4.5f2's closing notes and the
  M4.5f4 section), record 0070 (items 1 to 3 and its four "As built" sections) and record 0055 item 2; the rules of
  `plan.md`'s "Session protocol" (the consumer rule; a plan of about 40 KB at most; the cleanup at its end).
- **What session 2 learned that the next sessions should use:** (a) Fable's weekly limit can stop audits mid-session
  (2026-12-07 04:46Z, reset 08:00Z): plan the audits early, and keep a full check on a snapshot of the finished tree as
  the use of such a wait; (b) `format.sh --check` reads tracked files only: run it on a new `src/` file before the
  commit that adds it; (c) agents spend most of their context in two or three tasks: give fixes to a fresh agent
  started from the state file; (d) never run a tool with `--help` that takes its first argument as an output
  directory (`cerastes-vir-selftest --help` writes `./--help/`); (e) a pin whose shape a later rule refuses (an
  unused cell) shows the rule's breadth; pin the reason a settle step exists (a declaration after the loop).

## 4. Rules for every session

- **The rules live in three places:** `CLAUDE.md` (invariants, commands, conventions), `plan.md`'s "Session protocol"
  (planning, running and cleanup rules; the consumer rule in M4), `.claude/agents/orchestrator.md` (the execution
  session's standing rules: reading, questions, audits, commits, stopping, cleanup, document budgets).
- **Machine limits (owner, 2026-12-06, after the workstation was OOM-killed: an audit's ~50 parallel `cerastes verify`
  runs beside `viper_mutate.py --jobs 12` started 47 JVMs and 784 z3 on 29 GiB):** at most **12 concurrent verifier
  runs across all agents together** (a `cerastes verify`, a Silicon JVM, a `run_tests.py` or `viper_mutate.py` worker
  each count); batches only through `xargs -P <n>` or a tool's `--jobs`/`-j`, never a bare `&` loop; no audit probe
  batch beside a `run_tests.py` or `viper_mutate.py` run; the orchestrator gives each agent its share in every briefing
  and watches `pgrep -c java` and free memory. If the desktop dies, resume the orchestrator with `--resume` from its
  worktree (the memory note `workstation-oom-verifier-concurrency`).
- **Pre-approved** (owner): a session may retire or re-expect exactly the rejection pins its plan lists (its "Flips"),
  and no others; a pin whose construct stays rejected keeps its `expect:` line, and only its message and `Pins:`
  comment name the new session. A new test's `expect:` line may be corrected after its first run, each listed in the
  status entry (question 160).
- **The ensemble:** the orchestrator (Opus at `xhigh`), the soundness-auditor (Fable at `xhigh`, a fresh instance per
  round), Sonnet agents with disjoint files (edg-backend: `src/backend`, `src/driver`, build; il-analyst: `src/vir`,
  `src/viper`, probes, spikes, one holder of `lower.cpp` at a time; test-mutator: `tests/`, the doc examples, the
  harness and the lint). Only the orchestrator calls the advisor. Every agent writes its reports to
  `build/<session>/<role>-report-<n>.md` too.
- **Questions:** the advisor first; a question that blocks a commit or a part goes to the owner the moment it blocks
  (the question dialog, a push notification first when the owner may be away); the rest at the close, each in full:
  whether it is fail closed or unsound first, the facts, every option with its consequence, a recommended default.
  Settled questions are appended to `internal/questions.md`.
- **Tests:** on this workstation or the box, whichever is faster; the plan lists every run; `check.sh` once, after the
  last code change, with the default `TMPDIR`; if its only failures are new timeouts and the fix only adjusts those
  tests' limits, run just those tests and be done, never a second full check (owner, 2026-12-04); before it, choose
  the fastest way to run the whole suite (the box at 48 jobs took 1.5 hours with the long tier at a load of about 55 on
  2026-12-06; at a load above about 250 this workstation is as fast; its default 8 jobs take about 5 hours) and clean
  up wherever it ran (the recipe: the memory note `fastest-full-check`; the box's lane `~/cerastes-e1e2/base` holds
  `267f2bd5`, so the next bundle is `git bundle create <b> 267f2bd5..<branch>`; set its `third_party/vlibc` to the pin
  explicitly, a bundle carries only the gitlink).
- **Worktrees and builds:** each execution session works in its own worktree (`.claude/worktrees/<session>`,
  submodules cloned with `--reference` to the main checkout's stores, then `silver` inside Silicon, then
  `scripts/bootstrap.sh`), never builds in the main checkout, and serializes builds with `flock
  build/<session>/build.lock cmake --build build/cmake`. An audit worktree nested in it (`.claude/worktrees/<session>/
  .claude/worktrees/<session>-a1`, hidden by `.git/info/exclude`) bootstraps in about 2.5 minutes and rebuilds a
  snapshot in under a minute. Operational know-how: `internal/notes/process.md`.
- **Containers** are started with `docker run --init`, named for what they are, and removed at the close unless this
  file names them for the next session.
- **Commits:** local, without asking; no Claude attribution trailer or session line (`CLAUDE.md`); the owner pushes;
  a retired test is deleted in the working tree and its deletion staged only in the commit that lands its feature;
  other sessions may commit to `main`: stage by path after a fresh `git status`.
- **The close:** the cleanup on every machine and the document budgets (`.claude/agents/orchestrator.md`, "Closing the
  session"); this file rewritten within 250 lines.

## 5. Known gaps carried

Moved to `internal/notes/m8.md`; the lint's open list is `internal/notes/s9.md`; M4.5f4's and M4.5f3's notes are
`internal/notes/m4.5f.md`; session 1's details are `internal/pending/m4.5f2/s1/README.md`, session 2's
`internal/pending/m4.5f2/s2/README.md`.

## 6. Process notes

Moved to `internal/notes/process.md`; the rules every session needs are in §4.

## 7. Acceptance

Each session's acceptance commands are in its plan; the results of finished sessions are in `internal/status.md` (the
latest entry) and the commits it names.

## 8. Questions for the owner

**Q-S2-1. The two-chunk limit: where should its fix live?** Not a soundness matter: fail closed, never a wrong
"verified". *Facts:* when a function holds two or more instances of one predicate (say `nodes(a)` and `nodes(b)`)
and a held row fails because of a user error (a loop invariant names `nodes(c)` for a `c` the function does not
hold; or the same at a call or a `fold`, session 1's rows), Silicon goes on under the failed row's assumption, "the
function holds `nodes(c)`", which with two candidates is a disjunction it cannot use; the run then reports the user's
`permission` error and also an `internal` error, and exits 3 instead of 1. An ending assert (`if (!row) { assert false
}`) does not help (tried in session 2 and reverted: the surviving path assumes the same). A correct program with that
aliasing (`n = c ? a : b` before a loop over `nodes(n)`) may exit 3 too (not probed). A fix needs case splits over
which held instance a pointer names, at loop entries, back edges, calls and folds, and it changes the Viper of the
row's committed tests. *Options:* (a) keep it a listed limit with home M8 (`internal/notes/m8.md`); (b) give it to
M4.5f4, which reworks the same rows for its synthesized predicate; (c) a row of its own now. **Recommended: (b)**,
since M4.5f4's planning sizes the predicate rows anyway and its lists hold many instances of one predicate; (a) if
its planning finds the cost out of proportion.

**Q-S2-2. The lint's two remaining admissions (audit DL's re-read): build them now or with the lint's freeze?** Not
a soundness matter for `cerastes verify`: the lint guards against encoder bugs, and cerastes's own output never has
either form. *Facts:* (B) a loop whose invariant carries a written block site's token (`owns_block` in an invariant,
`owning` fields in loops) and that calls no allocating method is not required to hold its back-edge leak rows: of 40
existing must-fail tests whose `leak` sits on such a row, deleting the rows lints clean for 14 and 11 then verify, and
a hand-written inner owner loop launders `pred_loop_dispose_drop_node.c`'s token; this is the part of the presence rule
you approved ("Build it in Part D") that session 2 could not finish (its text cannot tell such a loop from 267 corpus
loops that need no rows without the auditor's recipe: the loop body assigns the token's pointer). (A) the token row's
exemption may name any pointer at a method's end and at a back edge (`heap_leak_main.c`, `heap_consume_leak.c`,
`heap_loop_alloc_leak.c` verify after the edit); its code predates M4.5f2. Each round of the lint's audits has found
one more spelling (session 1, three rounds; session 2, two). *Options:* (a) build both in the lint's freeze row S9,
with the record 0067 work there; (b) a short lint session before M4.5f4's planning (about half a session with its
re-read); (c) list them as accepted admissions. **Recommended: (a)**, since S9 is where the lint's admissions are
closed as a set, with the four mutants committed under `internal/pending/m4.5f2/s2/dl-mutants/`.
