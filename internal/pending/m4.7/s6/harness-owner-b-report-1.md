# harness-owner-b report 1 (Step K1's last proof, K3, the case-count patches), 2026-12-24 about 02:22Z

**Outcome.** All four items done, nothing open. K1 needed no change and is ready to commit; K3 is built; the three patches apply.

## 1. K1's serial reference [R]
`harness-owner-b/serial3.sh`: one serial `python3 scripts/test_run_tests.py -v NothingLeftBehindTests SystemHeaderMacroTests
LibraryFixtureTests` under `flock build/m4.7/build.lock`, `CERASTES_REQUIRE_E2E=1`, through `memrun`; log `serial3.log`.
**Ran 93 tests in 274 s: OK** (no skip). The parallel run 3 has 52 + 11 + 30 (8+8+7+7) = 93 for those classes.
These are all the classes that had a failure or an error in `harness-owner/serial/test_run_tests.log`.
`test_run_tests.py`, `run_tests.py`, `check.sh`, `build/cerastes` and `-fe` had the same hashes/mtimes before and after;
`test_run_tests.py` is the file the parallel runs ran. (I edited the K3 files while `LibraryFixtureTests` ran; the one
test of the three classes that reads other scripts, the stop-handler scan, had passed before, and passed again after.)

## 2. K3 [R]
- `scripts/walker_oracle.py`: without `-j`, `CERASTES_JOBS` through `rt.default_jobs()`; unset, `min(8, cpus)` as before;
  a bad value is `walker_oracle: CERASTES_JOBS=... is not a positive integer`, exit 2, before any golden is read.
  An explicit `-j` wins and does not read the variable. It now imports `run_tests`, as `mutate.py` does.
- `scripts/test_walker_oracle.py`: `JobsTests`, 5 tests. The suite: **84 tests** (was 79), OK, 1 expected failure.
  Seven weakenings of the code each make `JobsTests` red (variable ignored, half the CPUs when unset, capped at 8, no
  CPU cap when unset, `-j` not winning, bad value falling back, bad value exit 1).
- `tests/README.md`: the sentence that said the oracle does not read the variable.
- Also green: the stop-handler scan, `check_paths.py`, `run_tests.py --check-headers` 12915 of 12915.
- Consequence [I]: under the runner a pooled unit has `CERASTES_JOBS=1`, so `test_the_real_tree_passes` runs the oracle
  on one core (32 s in K0) as the record's rule for a unit says; the walker oracle stage on CI takes 3 or 4 jobs.

## 3. `VIR_CASES_MIN` patches [R]
`build/m4.7/s6/vmin-1.patch` (5182 -> 5173), `vmin-2.patch` (5173 -> 5174), `vmin-3.patch` (5174 -> 5176, provisional).
Applied in that order in throwaway copies, both on HEAD's `check.sh` and on K1's (there at an offset of 9 lines, clean);
`git -C W apply --check vmin-1.patch` passes on the worktree as it is. 2 and 3 apply only after their predecessor.

## 4. A test for a floor below the stated count [R]
**There is none.** `test_run_tests.py:4509` asks only floor >= `VIR_CASES_FLOOR` (2448, line 4311);
`test_check_parts.py:319` reads the floor from `check.sh` and its stub states floor + 3; `check.sh:161` itself accepts
any count >= the floor (`--expect-passed` pins the stated count, not the floor). So a floor left too low lets that many
cases vanish unseen. Nothing changed. If you want it closed, the small form is `!=` instead of `<` on that line (every
added case then has to move the floor, which the plans already do); not built, your call.
