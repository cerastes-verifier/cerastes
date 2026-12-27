# harness-a report 1: Part A, CERASTES_TIME_SCALE

[R] = read or run in this session, [I] = inferred. Counsel calls: none. Nothing committed.
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ci

## Behaviour as built (for records 0016, 0057 and testing.adoc) [R]

- `scripts/run_tests.py` `main()` reads `CERASTES_TIME_SCALE` once, from the process environment (never build/env.sh).
- Allowed: exactly one digit 1 to 8. Anything else (empty, 0, 9, 10, 04, +4, 4.0, ` 4`, `4 `, `4\n`, x, a non-ASCII digit) is refused
  in every mode (also `--check-headers`, `--count-error-twins`), before anything runs: stdout empty, stderr one line
  `run_tests.py: CERASTES_TIME_SCALE='9' is not an integer from 1 to 8 (unset it, or use a value like 4)`, exit 2.
  `check_parts.py run-tests` / `vir` return that status through `rt.main`.
- Unset: no `--timeout` on an ordinary command, all limits as before, output unchanged.
- Set, value k:
  - first output line `time scale k (CERASTES_TIME_SCALE): every time limit of this run is multiplied by k`
    (not printed by `--check-headers` or `--count-error-twins`, which run no tool; their output is unchanged);
  - ordinary `cerastes verify`: `--timeout=<300k>` when k > 1, none when k = 1. This includes `rejected` tests;
  - long test: `--timeout=<s*k>` (k = 1: `--timeout=<s>`, as unset);
  - harness limits times k: verify run 600 (long: `(s + 120) * k`, slack included), Silicon `.vpr` 1800, front end
    600 (`cpfe`, golden, frontend-error/-warning, refused), native compile and canary 300, compiler `--version` 60,
    `xcrun --show-sdk-path` 60;
  - the messages `Silicon timed out after Ns`, `cpfe timed out after Ns`, `timed out after Ns` print the scaled N;
  - before the final summary line (which stays last), if at least one verify run was made:
    a blank line, `slowest cerastes verify runs (wall seconds, at most 10):`, then up to ten lines
    `      <seconds, one decimal>  <test> [<mode>]`, slowest first (ties by test, mode); then the usual blank line and summary.
- Constant `DRIVER_TIMEOUT_S = 300`; a self-test holds it equal to `int timeout {300};` of src/driver/verify_main.cpp and
  checks 3600*8 against the driver's maximum 86400.
- Not scaled: `PS_TIMEOUT_S` (5) and the kill waits (process cleanup, not a test's limit); `pr_tier`'s git has no limit;
  `regen_vpr.py` (no Silicon; calls `verify_command` with scale 1), `mutate.py`, `rejections.py`, `run_contracts.py`,
  `viper_mutate.py`, `walker_oracle.py` (their own limits; not my files). `check_parts.py` carries no limit of its own and
  gets the scale through `rt.main`; `lint_viper.py` sets none.
- `scripts/ci_profile.py`: `time_scale` (int, 1 to 8, `MAX_TIME_SCALE`) required on macOS and Linux, "unknown field" on
  Windows; `matrix` puts `"time_scale":4` after `jobs` in each macOS/Linux entry (each part entry too), none in Windows.
- `scripts/ci_toolchains.toml`: `time_scale = 4` on all 8 macOS/Linux profiles; comment block updated.
- `.github/workflows/ci.yml`: `CERASTES_TIME_SCALE: ${{ matrix.time_scale }}` in `env` of `check` and `check-linux`, with a
  comment, and three header lines. An entry without the key would give an empty value, which run_tests.py refuses (red).

## Files changed
- W/scripts/run_tests.py: docstring; constants; `time_scale` (new), `verify_command` (+scale), `verify_run_limit`
  (+scale), `NativeSetup.time_scale`, `sdk_root` (+timeout), `native_env`, `native_canary`, `prepare_native`, `run_native`,
  `RunOptions` (+time_scale, verify_times), `run_silicon`, `run_frontend` (+scale), `run_diags`, `run_refused`,
  `run_golden`, `run_verify`, `run_one`, `print_slowest_runs` (new), `main`.
- W/scripts/ci_profile.py, W/scripts/ci_toolchains.toml, W/.github/workflows/ci.yml (above).
- W/scripts/test_run_tests.py: scrub now removes `CERASTES_TIME_SCALE` (needed: the CI job's env has it while
  run_selftests runs) and its test; ci.yml pattern tree; `CI_REFERENCE_PROFILES`; workflow mutations (removed, commented
  out, other values, twice, in the Windows job); the read-fields pin; schema mutations; `SYNTHETIC`, matrix and JSON pins;
  README needles; new `TimeScaleLimitTests`, `TimeScaleRunTests`, `TimeScaleNativeTests`; new tests in CiProfileTests
  and CiSelectionTests.
- W/tests/README.md: a paragraph in "Time limits". The header grammar lines name no 300 s, so I left them.
- check_parts.py, test_check_parts.py, check.sh: unchanged.

## Commands [R]
- `python3 scripts/test_run_tests.py TimeScale* CiGuardTests CiProfileTests CiSelectionTests ProfileExclusionTests
  HermeticEnvironmentTests RealDocTreeTests DocumentationTests LongTierUnitTests LongTierRunTests LongTimeoutHeaderTests
  LongTierPlacementTests LongTierWiringTests DefaultJobsTests`: Ran 177, OK.
  (`test_ci_workflow_and_script_pass_their_guards` is in RealDocTreeTests.)
- EvaluateVerify, VerifyPaths, VerifyRun, VerifyOptionsHeader, VerifyOptionsRun, VerifyNative, VprDirectory, VprLock,
  Native{Run,Canary,Environment,EnvironmentAuthority,Policy,Command}, RefusedRun, DiagRun,
  FakeGolden*, OrphanGolden, SkipMarker, UnrecognizedSuffix, HiddenTest, SkipAllowlist, Default{Discovery,Paths},
  Silicon{ProverCap,ExhaleMode}, NothingLeftBehind, TreeGate, PrTier, EnvironmentAuthority, WiringCheck (memrun): Ran 406, OK.
- `CERASTES_REQUIRE_E2E=1` EndToEnd, RealNative, RealRefused, RealFrontEndGolden, RealDiagnostic, RealTree (memrun): Ran 37, OK.
- With `CERASTES_TIME_SCALE=4` in the shell: TimeScale*, VerifyRun, LongTierRun, HermeticEnvironment, CiSelection: Ran 108, OK.
- `CERASTES_TIME_SCALE=4 python3 scripts/test_check_parts.py`: Ran 51, OK, 154 s.
- 26 weakened copies (scratch tree) of run_tests.py, ci_profile.py and the scrub against the TimeScale, CiProfile,
  CiSelection and Hermetic classes: all 26 killed.
- `py_compile` OK; `run_tests.py --check-headers`: 14060 of 14060 headers ok, exit 0; with `=9` exit 2;
  `check_parts.py verify`: partition for N in 1..9, exit 0; `ci_profile.py check` exit 0.
- Real runs through memrun, `-j 2`, tests/scalar/abs_value.c and tests/scalar/negative/assert_fails.c, printing each command
  with a scratch wrapper (run_tests has no option that prints it; the wrapper also moved VPR_DIR so build/vpr, which
  another agent may use, was not cleared):
  - unset: `.../build/cerastes verify tests/scalar/abs_value.c --std=c23 --keep-vpr=...` (no --timeout), harness 600 s,
    12 passed, exit 0;
  - `=4`: first line `time scale 4 ...`, same command ending `--timeout=1200`, harness 2400 s, then
    `slowest cerastes verify runs (wall seconds, at most 10):` / `4.5  tests/scalar/negative/assert_fails.c [c++20]` /
    4.1, 2.7, 2.5, blank, `12 passed, 0 failed, 0 skipped, native-ok runs: clang 2, GCC 2`, exit 0.
  - `=2`, tests/long/memory/own_deep_rotate_left_right.c (timeout 360), `-j 1`: `--timeout=720`, harness 960 s,
    61.3 s (c23) and 43.7 s (c++20), 10 passed, exit 0.
- `ci_profile.py matrix --event schedule --select ""` (macos 9, linux 45, windows 1 entries):
  `{"profile":"macos-27","runner":"xcode-27","jobs":3,"time_scale":4,"label":"macos-27-static","part":"static"}`
  `{"profile":"ubuntu-26.04","runner":"ubuntu-26.04","jobs":4,"time_scale":4,"label":"ubuntu-26.04-static","part":"static"}`
  `--event push` (macos 5, linux 5): the same two first entries. Windows: `{"profile":"windows-wsl2","runner":"windows-2025","jobs":4}`.

## Not run
The whole test_run_tests.py, run_selftests.py, check.sh, the real-driver classes (my change does not touch them), the seven
slow tests with scale 4 (the plan's verification item: orchestrator's), anything on macOS or GitHub.

## Unsure / to note
- The CI self-tests run without the scale (scrubbed), so a real verifier run inside a self-test keeps the 300 s default
  on the hosted runners [I: none has failed there so far per the plan's cause list].
- `time scale` line and list are tied to the variable being set, not to the value: `=1` prints both.
- A test that reaches its scaled limit costs 20 min (k = 4) per mode; a part has 6 h.

## Outside my files
- W/tests/README.md, the CI section (about line 1310): "with `CERASTES_CI_PROFILE` and `CERASTES_JOBS` from the matrix"
  now also `CERASTES_TIME_SCALE` (macOS and Linux). I was limited to "Time limits"; the other README agent or the
  orchestrator can add it.
- Records 0016, 0057, 0053 and doc/ testing page: from the section above.
