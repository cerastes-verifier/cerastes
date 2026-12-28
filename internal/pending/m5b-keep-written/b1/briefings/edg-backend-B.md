# edg-backend-B, briefing 1: Step 0 of half B (M5b "keep what was written"), session b1

**Goal.** cerastes will move its EDG pin from `9a224d16f2` to the fork's branch `cerastes-keep-written` (tip `27b2162025`).
Before any code changes we must know everything that cerastes, its sources unchanged, does otherwise on that tip. You make
that comparison. No file of the repository changes in this step (tools and results live under `S`).

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written (branch m5b-keep-written, HEAD d7d68a6f27;
its code equals `main` = 1d95a36f9e exactly). S = W/build/m5b-keep-written/b1. P = W/internal/pending.
F = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork (the fork's worktree at 27b2162025: read only for you).

**Read:** the plan `.claude/plans/m5b-keep-written.md` §0, §4 "Step 0", §6; record `internal/decisions/0084-*.md` ("Decision", "As built");
`P/m5b-keep-written/a1/il-analyst-5-report-1.md` (what half A already saw move) and `a1/tables/ti.md`; `P/m5b/p1/edg-backend-e-report-1.md`
and `-2.md` (the same comparison at the last pin move: do it that way); `P/m5b/p1/tools/README`, `P/s15/s2/tools/README`.

**1. Set up W.** It has no submodules and no build.
- `git -C W submodule update --init --reference /home/matt/Documents/cerastes/cerastes/.git/modules/third_party/<name> third_party/<name>`
  for edg, silicon, vlibc; then `scripts/bootstrap.sh`. Check `python3 scripts/edg_tree.py check` and the pins.
- Tools: copy `P/s15/s2/tools/` to `S/tools/`, add from `P/m5b/p1/tools/` what is missing (`unit.sh`, `step0-lane.diff`, `proof-c1.sh`, `proof_c1.py`)
  and from `P/s14/s1/tools/` (`cmpvpr.py`, `sidecut.sh`, `land.sh`). **Re-point every path** (W, S), the refs to `refs/tmp/kwb1-*`, the slice to
  `cerastes-kwb.slice` (24 GB for the session, 10 GB a run, no swap). `grep -rn 's15\|m5b/p1\|s14' S/tools` must be empty at the end.
- Start the watchdog (`S/tools/watchdog.sh 50400`, as a systemd --user unit named `cerastes-kwb-watchdog`), re-pointed to this worktree only.

**2. The base** (pin 9a224d16f2, W's HEAD): a frozen worktree and build, the VIR self-test files, every `.vpr` and map, the rejection list, the raw
rejection texts. *A shortcut you may take:* S15's live session is making exactly this base from the same revision now
(`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3/base`, its `steps.txt` ends with `ALL` when it is complete).
Read it only; if you use it, copy it to `S/base` when it is complete, check that it was built from 1d95a36f9e with the pins above, and say so in your
report. Make your own if anything in it is not what you need or if it is not complete by the time you need it.
**3. The tip:** a second frozen worktree of the same HEAD, built with `CERASTES_EDG_SRC=F` (`scripts/bootstrap.sh --build-only` builds into
`build/override/`; record 0005). Never edit or build inside F or third_party/edg.
**4. Compare,** base against tip, each list complete and kept on disk under `S/step0/`:
  a. every `.vpr` and map; the rejection list; the raw rejection texts;
  b. exit status and standard error of every verified and `error` test (the audit of the last pin move had to add this: do it from the start);
  c. the walker listing and oracle; the two readings (the driver's annotated reading), for every test in every mode; the `golden` and `frontend-*` files;
  d. the probes: `P/m5b/p1/probes/`, `P/m5b-keep-written/a1/probes-audit-*`, `a1/tables/{f3,m3,to}`, `P/m5b-keep-written/planning/wrong/`;
  e. **the 62 wrong programs** of `P/m5b-keep-written/wrong-programs.md` through both binaries with the no-prover hook
     (`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py`): exit status, each diagnostic with category and line, per row.
  Silicon runs only for a test whose `.vpr` differs, and only after you have told me which.
**5. For every difference** one row in `S/step0/differences.md`: the file, the mode, what base and tip say (exit status, category, line), and the fork
commit you think makes it (0035 fe443d74f1, the field a8fafbf1ee, the event 8f77e97627, 0036 9e8bb66e3a, 0037 c16e22601a, 0038 dcbb4a95ba,
0039 7f1982a3cb, 0044 d864b360cc, 0045 5cc08e6f5c). il-analyst checks the causes after you. Keep apart: (i) a harness-visible change of an existing
test (its `expect:` lines would fail), (ii) a change of message text only, (iii) anything else. Known from half A for (i): its table "FLIPS" and "Driver flips".

**Stop and tell me at once:** a must-fail test or one of the 62 programs that VERIFIES at the tip; a rejection that vanishes; a verified or `error` test
whose outcome or `.vpr` changes; a build of W's sources against F that fails.

**Rules for every agent.** Two other sessions (s15, m4.5e3) work on this machine now: look at `uptime`, `free -g`, `pgrep -c java` before a run and again a
minute into it. You have at most 4 verifier runs at a time (every one through `S/tools/memrun`), at most 12 jobs for front-end-only work, fewer when the
load is above 24. One `run_tests.py` runner in the session. Batches only through `xargs -P` or a tool's `-j`. After any stopped run look for its z3/java and
kill its process group; stop only what you started. No `cd` into another worktree; absolute paths and `git -C`. Never edit an `expect:` line. Never touch
another session's files. No commit, no push. Counsel: three calls for the whole part (`subagent_type: counsel`). Keep `S/edg-backend-B-state.md`
current; report to `S/edg-backend-B-report-1.md` and hand back at most 40 lines: the outcome first, then counts, the stop-list items, what was not run.
Hand back once after 1 to 3 are ready only if something is wrong; otherwise go on to the end.
