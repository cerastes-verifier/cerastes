# edg-backend-E, part 1: Step 0, the comparison of the old pin with the tip

Read first `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/briefings/common.md` (`W`, `S`, `F`). Role `edg-backend-e`; scratch `$S/edg-backend-e/`; **no repository file is yours in this part.**
**Read:** the plan's §0, §1 (the flips' table) and §3 "Step 0"; the last rehearsal's report `$W/internal/pending/m5b/s3/reports/edg-box-report-2.md` (what you repeat) and its briefing `$W/internal/pending/m5b/s3/briefings/edg-box.md`; its scripts
`$W/internal/pending/m5b/s3/part-e/` (`step.sh`, `row.sh`, `lists-final.tar.xz`: `scripts/` with `apply-switches.py` and `probe-rows.diff`, and the lists of that run).

**Why.** The pin moves only after we know every difference between cerastes at the old pin `c8a18a5c47` and cerastes built on the tip `9a224d16f2`, on today's tree (`6be6ba957d`: 874 more test files than the rehearsal's, S14 and S15 in it).
The owner approved the flips of §1's table only; whatever else changes an `expect:` line is a question to him, so the list must be complete and exact.

**The lane.** The scripts need inert switches in the driver and later a probe patch in the back end, so the comparison runs in a detached worktree of its own, `L=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-lane` (`git -C $W worktree add --detach $L 6be6ba957d`; submodules
`git -C $L submodule update --init --reference <the main checkout's .git/modules/third_party/...>`; Silicon and the tools from `$W/build/tools` as `$W/internal/pending/s15/s1/tools/mkwt.sh` does it). `W` stays clean. In `L`: `build/` at the old pin, `build/override/` with `CERASTES_EDG_SRC=$F scripts/bootstrap.sh --build-only`
(`edg-tree.stamp` names `9a224d16f2`, clean). `F` is only read.

**First, for everybody (15 minutes; before the comparison):** `$S/tools/`: `memrun` (slice `cerastes-m5b.slice`, 34 GB for the session, 10 GB a run, no swap), `watchdog.sh` re-pointed at the worktrees `m5b` and `m5b-lane`, started for 50,400 s; `runner.lock`; the copies of `baseline.sh`, `sidecut.sh`, `land.sh`,
`rejtexts.py`, `static-stages.sh`, `snap.sh`, `cmp*.py` from `$W/internal/pending/s15/s1/tools/` (else `s14/s1/tools/`), re-pointed; a `README` of one line each. Then the two builds. **When both builds are there, write `$S/edg-backend-e/BUILDS-READY`** (the paths of both `cerastes`, `cerastes-fe` wrappers and `cpfe`, how to call each): the il-analyst waits for that file.

**The comparison** (old pin against tip, both from `L`; the rehearsal's steps with this session's paths): Viper and maps (`regen_vpr.py`, `vprdiff.py --strict-new`), the rejection corpus and its raw texts, the other rejected and front-end runs, the probes (`$W/internal/pending/m5b/{s1,s1b,s2,s3}/probes`), the walker
listing of every test and example, the walker oracle, the two readings, and once at the tip `run_tests.py` over the files that say `golden` or `frontend-*`. No Silicon verdict, except: a test whose `.vpr` differs is run with both binaries (share: 4 Silicon runs). The long tier's tests (`tests/long`) are in the regeneration too.
Machine: nothing else runs now; up to 16 jobs for the no-Silicon batches, as units with a memory limit; look at the load a minute in. Back off to 8 if another session starts provers.

**Then the probe rows at the tip** (`probe-rows.diff` brought to this tree): Pc and A as in the rehearsal, with the event log (`CERASTES_EVLOG`) kept for every run of a verified, `error` and rejected test (the il-analyst's tables T-E and T-A read it: write its format into your report); and two rows of their own for the flags the pin move will set:
`RAF_FIRST_DECLARATION` on `predicate` and `pure`, `RAF_INCOMPLETE_PLACE_OPERANDS` on `requires`, `ensures`, `decreases` (what each changes over the corpus).

**Reports.** 1: the builds and tools. 2: the pin against the tip: totals per comparison, then **every** difference (file, mode, old outcome, new outcome, line; whether an `expect:` line changes), grouped as in the old table, the ones not in §1's table first; the raw lists under `$S/edg-backend-e/lists/`. 3: the probe rows.
**A must-fail test that would verify, a verified or `error` test that is refused (but the `fnptr_typedef_repeated*`), or a rejection that vanishes: hand back at once, before anything else.** Causes are the il-analyst's work; name one only if you know it. Keep the lane and its two frozen builds: Commit 1's proof is made against the tip's lists.
Hand back after report 1 only if something blocks you; else go on and hand back with report 2, then I resume you for report 3 (start its patch while the comparison runs).
