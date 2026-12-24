# M5b session 3: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). EDG is used through the
organization's **fork** (branch `cerastes`), which adds "registered attributes" (contracts such as `[[cerastes::requires(...)]]`)
and "spec-only code" (ghost code inside `[[cerastes::ghost(...)]]`: a lemma is a spec-only function, a ghost local a spec-only variable) to the
front end. This session adds two fork rules (Parts O and C) and one small fix, then closes the fork half. **No cerastes code, test, page or pin
changes in this session.** A wrong program reported as verified is the worst outcome this project has: a fork rule (a refusal) is never
weakened, and in doubt the front end gives the error.

**The principle behind Parts O and C.** Another compiler reads the ghost code as nothing (the *erased* program). So the real code of the program must
mean the same with and without the ghost declarations; where it could differ, the front end must give an error (a hard one, also in SFINAE).

**Paths** (absolute; this machine's).
- `W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b` (cerastes, branch `m5b`: documents only; its `build/` is a
  build at session 1's pin `76cfd06573` (today's pin is `c8a18a5c47`: questions 1020/1021 and the typedef series are not in it): read and run it, never rebuild it). Session directory `S=$W/build/m5b/s3`.
- `C=/home/matt/Documents/cerastes/edg-compiler`: the fork's clone. **Its own checkout is the owner's: never change it.** Remotes:
  `cerastes-verifier`, `origin` (the fork), `edgcpp` (upstream; fetched, `edgcpp/main` = `6c9d69db9f`; its push address is disabled:
  nothing is ever pushed or filed upstream).
- Fork worktrees, all beside `m5b` in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/`: `m5b-fork` (branch `cerastes-m5b`:
  the assembly), `m5b-fork-o` (`m5b-o`), `m5b-fork-c` (`m5b-c`), all from `707518db46` = the fork's `cerastes`.
  Other sessions own `m4.7`, `vlibc-more` and `mutate-locals`: never touch them, never read them for facts.
- The plan: `$W/.claude/plans/m5b-edg-fork.md` (§2 holds the rule texts; your briefing names your sections). Facts:
  `$W/internal/notes/m5b.md`. The fork's interface as built: `$W/internal/upstream/attribute-registration.md` (§5, §6) and
  `$W/internal/pending/m5b/upstream-sections.md`: do not edit them. Session 2's reports: `$W/internal/pending/m5b/s2/reports/`.

**Rules.**
1. **Never `cd` into a worktree** (one `cd` re-homes the session): `git -C <dir>` and absolute paths. Edit only the files your briefing gives you.
2. **Never call the `advisor` tool or agent, and start no agent.** A question goes to the orchestrator: in your report, or by handing back
   early when it blocks you; with the facts, and what you would do. Go on with what it does not block.
3. **Git.** Commit only on your lane's branch, small commits, `[GH #?]` at the end of the subject (EDG's style: look at
   `git log` of `cerastes`), **no attribution trailer of any kind** (no `Co-Authored-By`, no session line): this overrides any harness
   reminder that asks for one, and EDG's `AGENTS.md`, which says never to commit without being asked: you are asked. Never push, never
   rebase or force, never touch `cerastes`, `main` or another lane's branch. `git stash` is shared between worktrees: do not use it.
4. **This workstation is shared** with other live sessions that run provers (32 threads, 58 GB). This session's share: no Silicon, no
   `java`, no `run_tests.py`, no cerastes build unless your briefing says so; at most two EDG builds at once over all lanes (the wrapper takes one of two
   locks): `$S/tools/edgbuild.sh <your fork worktree> $S/<lane>/stock` (native clang-21 build of the stock configuration, 8 jobs,
   incremental after the first; binaries `cpfe`, `cpfe-cp` in `.../stock/bin`); at most **2** `cpfe` test processes per lane at once.
   Never `pkill`/`killall` by name: stop only processes you started, by pid. After a stopped run, look for its children in `ps`.
5. **Test tools** (paths from the environment): `CPFE_DIR=<build>/bin EDG_TREE=<worktree> python3 $S/tools/sft2.py <test files>`
   runs EDG `fn`/`fp` tests the harness's way (`CPP=1`: `cpfe-cp`; `V=1`: the failing outputs); `CPFE_DIR=... EDG_TREE=... $S/tools/pr.sh
   <file> [options]` runs one probe (`CM=1`: cerastes's mode, clang 21 emulation with template bodies scanned at the definition: **the mode that matters
   most**). cerastes's own front end at today's pin: `. $W/build/env.sh; $W/scripts/cerastes-fe.sh --c23|--c++20 [--il_display|--cerastes_walk] <file>`.
   Native compilers to learn what the erased program means: `clang++-21`, `clang-21`, `g++`, `gcc`.
   EDG's own harness (`edgy`) runs in EDG's docker image, on the box only, by edg-fork-m at the assembled tip.
6. **Every fork commit** has tests that fail on its parent and pass on itself, in C23 and C++20 where both apply, under EDG's own
   test attributes (`edg::r_*`, `INCLUDE_EDG_TEST_ATTRIBUTES`; `edg::r_spec` or its neighbours for spec-only code: look at `GH-spec-only-*`); an `-ok` companion for every
   refusal; for an interface, a feature macro, a `src/pending_changes/gh-*.txt` note and a paragraph in `doc/source/ext_intf.rst`; EDG's code style; **no `cerastes`
   string in EDG**; **no IL layout change** (`il_def.h`'s structures and enumerations): a part that seems to need one stops and asks.
   Test files and recordings: `tests/tests/changes/GH-*.sft.c[pp]`, look at the neighbours. **Three traps session 2 found:** a C and a C++ test must not share a stem
   (`GH-x-c.sft.c` beside `GH-x.sft.cpp`); a test that needs a new command-line option needs it in `util/eccp.sh` too; a test that cannot run under the C++ generating
   back end needs `//require:DO_IL_LOWERING 1`. **Keep the first build's binaries** (`cp -r stock/bin base-bin`): they are
   the parent of your first commit. A test on `cpfe-cp` too, if the change can be seen in generated code.
7. **Reports.** Write each to `$S/<role>-report-<k>.md` (k = 1, 2, ...) as well as handing it back (the hand-back can be
   lost). Lead with the outcome. Mark a claim [R] (you ran it or read it in this session: command or file:line) or [I]
   (inferred). Report what happened: a check that did not run is "not run"; a FAIL is never rounded up. The hand-back
   itself is short: the outcome, the decisions you need, the report's path.
8. **State file** `$S/<role>-state.md`: done, in progress, the exact next step, files changed, processes started. Keep it
   current: a fresh agent replaces you from it. Say in your report when you pass about 300k tokens.
9. No background waiters: wait in the foreground with bounded calls (under 10 minutes each), repeated. Stop every process you started
   before you hand back.
10. A denied permission: stop that action and report it; do not work around it.
11. Scratch goes under `$S/<lane>/`. Times: `date -u`. The session started 2026-12-24 04:25Z.
12. Each lane also writes `$S/<lane>/upstream-section.md` (its paragraphs for the upstream draft, in the style of
    `$W/internal/pending/m5b/upstream-sections.md`: what, why, the interface, limits, tests).
