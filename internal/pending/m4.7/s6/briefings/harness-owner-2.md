# harness-owner-b, briefing: K1's last proof, K3, the case-count patches (role name `harness-owner-b`)

Read `$S/briefings/common.md`, `$S/briefings/harness-owner-1.md`, record 0016 item 16, and your predecessor's `$S/harness-owner-report-0.md`, `-1.md` and `$S/harness-owner-state.md`. K1 is finished and stands uncommitted in W; change it only where something below or Audit K asks.
**Your files:** as in briefing 1.

1. **K1's serial reference.** The serial run of `test_run_tests.py` was red (12 failures, 33 errors) because `build/cerastes` was relinked under it. Under `flock $W/build/m4.7/build.lock`, run serially (`python3 scripts/test_run_tests.py <Class> ...`) exactly the classes that had a failure or an error there (from `$S/harness-owner/serial/test_run_tests.log`), at the files as they stand. Expected: green, the same number of tests as the parallel runs gave those classes. Two agents need the lock for builds: hold it for this run only, and do it now, while the machine is quiet.
2. **K3:** `scripts/walker_oracle.py` reads `CERASTES_JOBS` (its 8 stays when unset; an invalid value is a usage error, as `run_tests.py`'s `default_jobs()` has it), with tests in `test_walker_oracle.py`. Nothing else: K0 found no loop of 60 s.
3. **`VIR_CASES_MIN` patches**, each a one-line `git apply`-able file against `scripts/check.sh` as it is at HEAD (d3909407c1; not K1's version): `$S/vmin-1.patch` 5182 -> 5173 (Commit 11), `$S/vmin-2.patch` 5173 -> 5174 (Commit 11b), `$S/vmin-3.patch` 5174 -> 5176 (Part T; provisional). Check that each applies on K1's version too.
4. Is there a test that would catch a `VIR_CASES_MIN` lower than the count the self-test really states? If the floor in `test_run_tests.py:4311` (2448) is all, say so in the report, change nothing.
Report `$S/harness-owner-b-report-1.md`.
