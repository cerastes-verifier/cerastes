# M5b's pin move, session 1: rules for every agent (read with your role's briefing)

Project: cerastes, a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). It pins the organization's EDG fork at
`c8a18a5c47`; this session moves the pin to the fork's tip `9a224d16f2` with cerastes's side of the fork's rules. **A wrong
program reported as "verified" is the worst outcome of this project:** in doubt the answer is a refusal, and a soundness
question is never settled by convenience.

**Paths** (absolute).
- `W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b` (branch `m5b`, HEAD `6be6ba957d` at the start). `S=$W/build/m5b/p1`.
- The fork's tip as a tree: `F=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork` (`9a224d16f2`; **read only**). The old pin's: `$W/third_party/edg`
  until Commit 1. **No fork commit, no EDG edit in this session: a need for one is a stop, reported to me.**
- The plan: `$W/.claude/plans/m5b-pin-move.md` (your briefing names your sections). Facts: `$W/internal/notes/m5b.md`; the fork's
  rules as built: `$W/internal/pending/m5b/record-drafts.md`, `$W/internal/pending/m5b/upstream-sections.md`.

**Rules.**
1. **Never `cd`** in the Bash tool (one `cd` into a worktree re-homes the session): `git -C <dir>`, `env -C <dir>`, absolute paths. Edit only the files your briefing gives you.
   Never touch another worktree (`s15`, `s18`, `ci`, `vlibc-more`, ...) or the main checkout.
2. **Questions** come to me in your report, or by handing back early when one blocks you: facts, options with consequences, what you would do; go on
   with what it does not block. Where your briefing gives you `counsel` calls (Opus; the Agent tool, `subagent_type: counsel`), use them for *how* to build what the plan and the
   record say; never for rule text, scope, an `expect:` line or a soundness question: those are mine. Never call the `advisor`. Start no other agent.
3. **Never edit an `expect:` line** of an existing test (invariant 1) except the flips your briefing lists.
4. **No commit, no push, no `git stash`** (the stash is shared between worktrees), no `git add` except `git add -N` of a new file. I cut every commit. No attribution trailer anywhere.
5. **No file under `src/vir`, `src/viper`, nor the lint (`scripts/lint*`) changes; no `inhale`.** A need for one is a stop.
6. **Machine** (shared: 32 threads, 58 GB): every verifier run and every batch goes through `$S/tools/memrun` (the slice `cerastes-m5b.slice`), batches through `-j`/`xargs -P`, never a bare `&` loop.
   Your share of concurrent Silicon runs stands in your briefing (none if it does not). One `run_tests.py` runner at a time over the whole session: `flock $S/tools/runner.lock`.
   Builds in `W` under `flock $W/build/m5b/build.lock`. `uptime; free -g; pgrep -c java` before a batch.
   Never `pkill`/`killall` by name: stop only what you started, by pid; after a stopped run look for its java/z3 children.
7. **Reports.** Each to `$S/<role>-report-<k>.md` (k = 1, 2, ...), and handed back in at most 40 lines: the outcome first, then the decisions you need, then the path. Mark a claim [R] (run or read
   in this session: command or file:line) or [I] (inferred). A check that did not run is "not run". A failure is never rounded up.
8. **State file** `$S/<role>-state.md`: done, in progress, the exact next step, files changed, processes started. Keep it current: a fresh agent replaces you from it. Say so when you pass about 300k tokens.
9. No background waiters left behind: wait in the foreground with bounded calls (under 10 minutes each), repeated, or run the batch as a `systemd-run --user` unit and read its log. Stop everything you started before you hand back.
10. A denied permission: stop that action and report it; do not work around it.
11. Scratch only under `$S/<role>/`. Never `rm -rf` anything outside it. Times from `date -u`.
12. A new test's own `expect:` line is what the plan or record says it must be, written before the first run; a correction after that run is reported (question 160).

**Added at 15:20Z: two implementers build in `W` at the same time** (edg-backend-G and edg-backend-V; disjoint files). Until the pin is committed both build with `CERASTES_EDG_SRC=$F`: first use `flock $W/build/m5b/build.lock env CERASTES_EDG_SRC=$F scripts/bootstrap.sh --build-only` (from `$W` with `env -C`), afterwards incremental builds of `build/override` under the same lock.
Keep your files compiling: write a change through to a compiling state before you leave the editor for a run. A compile error in the *other's* file: wait two minutes and try again, three times, then tell me; never touch it. `W`'s HEAD is `ec9d6b4a2c` (the records) since 15:17Z; its sources are those of `6be6ba957d`.
