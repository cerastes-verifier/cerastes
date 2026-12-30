# edg-backend report 1, M4.8 session 2: lane F stage 2 is prepared, NOT run

**Verdict.** Ready to start in the night window: `W/build/m4.8/s2/lane-f/night.sh start` (W = the m4.8 worktree). Estimate 180 to 220 slot-hours, **5 to 6 hours** at
48 jobs (long part 24), inside 21:00 to 04:50 UTC. Trial on 18 tests: the only differences are the two expected ones (`heap_loop_replace_false_alarm.c`,
`heap_loop_swap_false_alarm.c`: one more `invalid-free` row in both modes); time 436 s today, 436 s with the flag. No source line, test or script of W changed.

## The lane (S/lane.md, written anew)
`~/cerastes-lanes/m4.8` at detached ae00c4b00f (code a0ec37e7af), pins unchanged; `tools/lane-f-measure.patch` applied to the lane checkout only
(src/driver/silicon.cpp). New `frozen/head/` (unpatched) and `frozen/head-measure/` (measuring); session 1's `frozen/{base,measure}` untouched.
Flag checked: `CERASTES_MEASURE_SILICON=--noSuchOption` makes the measuring binary's Silicon give no verdict. Note for test-mutator-M:
`tools/lane_run.sh` defaults to frozen/base, so pass `/work/cerastes/frozen/head/cerastes` as the sixth argument.

## Where the harness starts Silicon
- Verify tests: through the driver (`silicon_arguments`, src/driver/silicon.cpp; `--exhaleMode=2` today only with a predicate). The env variable reaches it.
- `.vpr` tests (1,321 of the main part) do NOT go through the driver: `run_tests.py` `silicon_command` adds the option by `silicon_exhale_args`
  (predicate only). The flag setting of the runner adds it to every `.vpr` too, so "for every unit" is answered for the whole stage.
- If adopted, these must change together: silicon.cpp; the argument pins in src/driver/selftest.cpp (about line 404 to 430); `silicon_exhale_args`
  in scripts/run_tests.py with its pins in test_run_tests.py; scripts/viper_mutate.py (uses the same helper, line 1048; not the tests stage);
  record 0071 item 13 (rule text: yours and the owner's).
- Front-end, golden, diagnostic, refusal and native runs never start Silicon: the flag cannot change them, so the runner does not run them.

## The runner (S/lane-f/, copies in the lane's tools/)
- `stage2.py`: imports run_tests.py (not edited): its discovery, headers, limits, profile exclusions, judgement. Every test that reaches Silicon runs
  **twice, back to back in one worker**: today (frozen/head) and flag (frozen/head-measure), order alternating by path.
- **Today's times come from this pairing** (same box, same load). The last full check has no per-test times, and HEAD's full check is owed, so the pairing
  also gives today's outcomes at this code. A test that fails under `today` is news about HEAD, not the flag.
- The suite run is ae00c4b00f's: tests added or changed since (the worktree holds uncommitted ones of others) are not in it.
- Parts: main 11,915 tests (about 21,490 runs per setting), long 48 (94 runs), libcxx 83 (the second pass; small extra). A `vir` part exists (12,460
  self-test files) and is NOT in the queue: a separate stage, and the adopted driver change does not need it.
- `queue.sh`: main, long, libcxx; then a second round of every difference, time-out, memory kill (both settings again); then `report.txt` by `compare.py`
  (differences with their lines, not-ok-in-both, same verdict with other text, time sums by size class, the 50 largest slower and faster).

## Running it
- Before: the mutation run must be stopped (test-mutator-M). `night.sh start` refuses while `cerastes-m4.8-mut` has `/lane/run.py`, Silicon or
  viper_mutate processes, or with under 120 GB available. It makes `cerastes-m4.8-f2` (--init, min(180 GB, available - 30)).
- Start: `W/build/m4.8/s2/lane-f/night.sh start` (optional: `start <jobs up to 64> <long jobs up to 24>`).
- Progress: `night.sh status` (the `--` lines every 200 tests give minutes left; records; DIFFERS lines; memory events).
- Stop: `night.sh stop` (no new test; running ones end) or `night.sh kill` (our container only; running tests are not recorded).
- It stops itself: no new test after 04:50 UTC (long: after 04:20). Resume: the same `start`; recorded tests are skipped.
- After: `night.sh fetch` (to S/lane-f/night/), then `night.sh clean` (removes cerastes-m4.8-f2 only).

## Estimate (from the trial, 2 jobs, box load 25 to 80)
11 s a run on average; main about 43,000 runs = 140 to 180 slot-h (3 to 3.8 h at 48); long about 38 slot-h (1.5 to 2 h at 24, from the full check's long
part, not measured here); libcxx and the second round: minutes. The 48-job load was not measured: the first `--` line of status tells.

## What ran
Lane move by bundle; two ninja builds (4 jobs); smoke of the flag; trial `main` 18 tests, `libcxx` 2, `vir` 4 at 2 jobs; queue.sh end to end with a past
deadline (no test started); night.sh start once (refused: mutation running, as intended), status, stop; shellcheck on night.sh and queue.sh (clean).
Not run: night.sh's container start, the long part, a graceful stop mid-run, any full part. No counsel call. No process of mine is left;
`cerastes-m4.8` (the lane's container) is up and idle as before.

## For the join: scripts in internal/pending/m4.5e1f/s2/check/ to re-point for M4.8's full check (not done)
- box.sh: `W` (m4.5e1f worktree), `D`, `REF` refs/heads/m4.5e1f, the fetch ref `e1f-check`, lane `~/cerastes-e1f`, container `e1f-check`, the
  `e1f-boot*`/`e1f-parts`/`e1f.bundle` names; `IMAGE` cerastes-e1d:26.04 still exists on the box.
- local.sh: `W`, the slice `cerastes-e1fcheck.slice` and `e1fcheck-*` units, the `m4.5e1f` paths, its default parts and jobs.
- wait.sh: `D`, container and `e1f-parts` names, the part list. README: all of the above; its part counts are of 0f18625216.
- runner.sh, report.sh, stamp.py, table.py: no session path of their own seen in a grep (report.sh takes the directory).
- vlibc's pin 8034236ed6 is on origin/main now: no vlibc bundle should be needed.
