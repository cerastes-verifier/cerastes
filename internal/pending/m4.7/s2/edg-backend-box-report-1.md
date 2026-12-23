# edg-backend-box report 1 (M4.7 s2): the lane is built, the full check is NOT started

**Outcome: not started.** `s11-check` is still running its own full check and will not finish inside the 60 minutes my
briefing allows (they end 09:36Z). I hand back early (09:16Z) so that you can decide. No check, test or verifier run of
ours was made. [R]

## Done [R]
- Lane `~/cerastes-m4.7/base` on clang4 detached at c17d04a66384aaadd748b5390d2c22aae186f1de, `git status` clean; submodules
  EDG f6ef17b29e, Silicon 6b540aa45e (silver f02e701), vlibc 3e4d20f. Bundle `$S/edg-backend-box/m4.7-s2.bundle`.
- Removed the lane's `build/cmake`, `build/cerastes`, `-fe`, `-vir-selftest` and `build/doc` (the box rule: a clean build
  every run; they were 60c53de0's). Effect on the check: `test_the_real_site_has_no_chrome_pre_or_backticks` should skip
  (2 skipped in the self-test, as in session 1) [I].
- Container `m4.7-s2-check` (`--init`, `--memory 170g`, CERASTES_JOBS=24, user uid 1009); left running, only `sleep`.
- `scripts/bootstrap.sh --build-only` exit 0 (`build/m47s2-boot.log`); its build log has no warning in `src/` or
  `include/`; one known warning: node v22.22.1 where `doc/.node-version` asks for 26.

## S11 [R]
- Its `check.sh` (pid 1537168) is in "vir self-test": `run_tests.py` on 4838 cases, 24 at a time, since about 08:22Z.
- At 09:15Z it was at case 1586 of 4838 (position in byte order of file names), about 30 cases/min since its start.
  After that stage: the lint of the cases, token table, walker oracle, docs, check_parts.
- Its end [I]: not before 09:36Z; at its average rate about 11:00Z or later; earlier if the remaining cases are lighter.

## Box at 09:15Z [R]
load 3223/2584/2339 (08:33Z before start: 2297/3173/2928); 194 GB available of 251; disk 483G avail (42%). Zombies at
08:33Z: one java (ppid 3752508); at 09:15Z: one java, child of S11's run_tests (ppid 2729755). Neither is ours.

## Processes [R]
Only our idle container. I moved past the harness's 180 s limit once: I stopped the local task, then killed my own
orphaned remote wait loop (pgid 1680792, confirmed by its command line). No waiter left, locally or on the box. A local
3.6-hour-old shell that talks to clang4 (pid 411634) is not mine; untouched.

## Decision needed
- **(a) recommended:** start after S11, as the briefing says. Send me (or a fresh agent) a message at about 10:30Z to look
  and, once S11 is over, to start:
  `docker exec -d m4.7-s2-check bash -c "cd /work/cerastes && CERASTES_LONG=1 scripts/check.sh > build/m47s2-check.log 2>&1; echo \$? > build/m47s2-check.exit"`
- **(a2)** the same, but with your say-so I leave a detached starter script on the box that runs that command when S11's
  `build/s11/full.exit` exists and its check.sh is gone. It loses no time between the two checks; it is a waiter left
  behind, which the briefing forbids, so I did not do it.
- **(b)** start now beside S11 (24 + 24 jobs). Against the briefing; a memory or load squeeze could harm S11's run (I did
  not check whether its container has a memory limit). I do not recommend it.

Cleanup: not done (only when told).
