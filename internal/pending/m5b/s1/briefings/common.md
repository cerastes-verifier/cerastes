# M5b session 1: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). EDG is used through the
organization's **fork** (https://github.com/cerastes-verifier/edg-compiler, branch `cerastes`), which adds "registered
attributes" (contracts such as `[[cerastes::requires(...)]]`) and "spec-only code" (ghost code) to the front end. This
session (M5b, session 1) merges upstream EDG's `main` into the fork, settles three test mismatches, and adds two fork
commits (R and Q). **No cerastes code, test, page or pin changes in this session.** A wrong program reported as
verified is the worst outcome this project has: a fork rule (a refusal) is never weakened, and in doubt the front end
gives the error.

**Paths.**
- `W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b` (cerastes, branch `m5b`, documents only; nothing is
  built in it; its submodules are not checked out). Session directory `S=$W/build/m5b/s1`.
- `C=/home/matt/Documents/cerastes/edg-compiler`: the fork's clone. **Its own checkout is the owner's: never change it**,
  never `git checkout`/`reset`/`stash` in it. Remotes: `cerastes-verifier`, `origin` (the fork), `edgcpp` (upstream; fetched,
  `edgcpp/main` = `5f9fcbce53`; its push address is disabled: nothing is ever pushed or filed upstream).
- Fork worktrees: `F=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork` (branch `cerastes-m5b`: the merge
  lane), `.../m5b-fork-r` (`m5b-r`), `.../m5b-fork-q` (`m5b-q`), all cut at `c7c4769bca` = the fork's `cerastes`. Another session owns
  `.../m4.7-fork` and `.../m4.7`, `.../s16`: never read them for facts, never touch them.
- The plan: `$W/.claude/plans/m5b-edg-fork.md` (§2 holds the rule texts; your briefing names your sections). Facts with
  line numbers: `$W/internal/notes/m5b.md` (F1 to F4). The fork's interface as built: `$W/internal/upstream/attribute-registration.md`
  (§5; do not edit it).

**Rules.**
1. **Never `cd` into another worktree**: `git -C <dir>` and absolute paths. Edit only the files your briefing gives you.
2. **Never call the `advisor` tool or agent.** A question goes to the orchestrator: in your report, or by handing back
   early when it blocks you; with the facts, and what you would do. Go on with what it does not block.
3. **Git.** Commit only on your lane's branch, small commits, `[GH #?]` at the end of the subject (EDG's style: look at
   `git log` of `cerastes`), no attribution trailer of any kind (no `Co-Authored-By`, no session line). This overrides EDG's
   `AGENTS.md`, which says never to commit without being asked: you are asked. Never push, never rebase or force, never
   touch `cerastes`, `main` or another lane's branch. `git stash` is shared between worktrees: do not use it.
4. **This workstation is shared** with two other live sessions (32 threads, 58 GB). This session's share: no Silicon, no
   `java`, no `run_tests.py`, no cerastes build; at most two EDG builds at once over all lanes (use the wrapper, which
   takes one of two locks): `$S/tools/edgbuild.sh <your fork worktree> $S/<lane>/stock` (native clang-21 build of the stock
   configuration, 8 jobs, incremental after the first; the binaries `cpfe`, `cpfe-cp` in `.../stock/bin`); at most **3** `cpfe`
   test processes per lane at once. Never `pkill`/`killall` by name: stop only processes you started, by pid. After a
   stopped run, look for its children in `ps`.
5. **Test tools** (paths from the environment): `CPFE_DIR=<build>/bin EDG_TREE=<worktree> python3 $S/tools/sft2.py <test files>`
   runs EDG `fn`/`fp` tests the harness's way (`CPP=1`: `cpfe-cp`; `V=1`: the failing outputs); `CPFE_DIR=... EDG_TREE=... $S/tools/pr.sh
   <file> [options]` runs one probe. EDG's own harness (`edg-docker-test`, `edgy`) needs EDG's docker image, which is on the box
   only (not here).
6. **Every fork commit** has tests that fail on its parent and pass on itself, in C23 and C++20 where both apply, under EDG's own
   test attributes (`edg::r_*`, `INCLUDE_EDG_TEST_ATTRIBUTES`); an `-ok` companion for every refusal; for an interface, a
   `src/pending_changes/gh-*.txt` note and a paragraph in `doc/source/ext_intf.rst`; EDG's code style; **no `cerastes`
   string in EDG**; **no IL layout change** (`il_def.h`'s structures and enumerations): a part that seems to need one stops and asks.
   Test files and recordings: `tests/tests/changes/GH-*.sft.c[pp]`, look at the neighbours.
7. **Reports.** Write each to `$S/<role>-report-<k>.md` (k = 1, 2, ...) as well as handing it back (the hand-back can be
   lost). Lead with the outcome. Mark a claim [R] (you ran it or read it in this session: command or file:line) or [I]
   (inferred). Report what happened: a check that did not run is "not run"; a FAIL is never rounded up. The hand-back
   itself is short: the outcome, the decisions you need, the report's path.
8. **State file** `$S/<role>-state.md`: done, in progress, the exact next step, files changed, processes started. Keep it
   current: a fresh agent replaces you from it. Say in your report when you pass about 300k tokens.
9. No background waiters: wait in the foreground with bounded calls (under 10 minutes each), repeated. Stop every process you started
   before you hand back.
10. A denied permission: stop that action and report it; do not work around it.
11. Scratch goes under `$S/<lane>/`. Times: `date -u`. The session started 2026-12-23 03:20Z.
