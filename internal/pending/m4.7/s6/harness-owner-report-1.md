# harness-owner report 1 (Step K1), 2026-12-24 02:20Z

**Outcome.** K1 stands, ready to commit. `check.sh` runs one line, `python3 scripts/run_selftests.py`, for the twelve.
Three runs of it at 16 jobs are green with the same counts (13 suites, 5446 tests, 559 units), and every suite's
tests, skips and expected failures equal the serial run's. K3 (`walker_oracle.py`) is not started.

**Files** (mine; `VIR_CASES_MIN` stays 5182):
- new: `scripts/run_selftests.py`, `scripts/test_run_selftests.py` (40 tests);
- changed: `scripts/check.sh`, `scripts/test_check_parts.py`, `scripts/test_run_tests.py`,
  `scripts/test_viper_tokens.py` (one test, as you told me), `tests/README.md`.

## Proof [R]

Parallel: `harness-owner/parallel.sh`, each under `build.lock`, `run{1,2,3}.log`. The `scripts/*.py` and `check.sh`
hashes were the same before and after all three.

| run | wall | load (1-minute, start to end) | result |
|---|---|---|---|
| 1 | 1598 s | 69 to 88 (100 to 125 in between) | OK |
| 2 | 778 s | 88 to 31 | OK |
| 3 | 506 s | 31 to 17 | OK |

Serial: `python3 scripts/<suite>.py`, one per suite (`harness-owner/serial.sh`, `serial/<suite>.log`). The suites ran
side by side to save hours; each is still one serial process. `--serial` itself was not run whole.

| suite | tests / skipped / expected failures, serial = each parallel run |
|---|---|
| test_run_tests | 1487 / 1 / 0 |
| test_walker_oracle | 79 / 0 / 1 |
| test_lint_viper | 2881 / 0 / 0 |
| test_viper_tokens | 121 / 1 / 0 |
| test_lint_mutate | 132 / 0 / 0 |
| lintcmp, viper_mutate, mutate, vlibc_contracts | 13, 76, 299, 190 / 0 / 0 |
| object_identity, check_paths, check_parts, run_selftests | 45, 33, 50, 40 / 0 / 0 |

- The serial `test_run_tests` was **not green** (12 failures, 33 errors): 53 lines of `Permission denied` on
  `build/cerastes` and `build/cerastes-fe` (LibraryFixtureTests, SystemHeaderMacroTests: relinked under it by a build,
  another agent's or my own runs' bootstrap class), and the stop-handler test below, which it reached before the fix. All pass in the three parallel runs.
- It ran older copies of `lint_viper.py`, `run_selftests.py`, `test_run_selftests.py`, `test_viper_tokens.py`; the
  other suites ran the same files as the parallel runs. The lint suites' counts hold for the lint files as of
  01:00Z to 02:10Z: after further K2 edits they need no new proof of the runner, only green.
- Mutation pass on the runner (`harness-owner/mutrunner.py`): 39 weakenings, each makes the self-test red.
- `run_tests.py --check-headers` 12915 of 12915 ok; `check_paths.py`, shellcheck, py_compile clean.
- After run 3 one line of `test_run_selftests.py` changed (its stop test leaked a `/tmp/cerastes-selftests-*`
  directory per run); the suite was rerun alone: 40 OK. My 45 leftover directories are removed.

## The pins: old mutation -> new mutation

`test_run_tests.py`, `check_sh_problems`: the five per-suite patterns are one (the runner's line), plus a positive pin
of the whole stage (export, runner, then `fi` if guarded, then `step "tests"`) and "one active line names the runner".

| old | new |
|---|---|
| each of the oracle, harness, lint and mutate self-test lines: commented out, removed, `\|\| true`, `; true`, `&` | the same five on the runner's line |
| oracle self-test with a filter | runner with `-k`, `--serial`, `--jobs 1`, `CERASTES_JOBS=1`, one suite's line in its place, twice, a second `--serial` line, under `if false`, under another stage's `runs`, behind `&&`, after `exit 0`, the export set to 0 after it |
| oracle, lint, mutate, vlibc self-test after the tests | runner after the tests |
| oracle, lint self-test before the E2E requirement | runner before it |
| validation after the self-tests; no E2E requirement; it commented out | unchanged |
| vlibc script self-test removed, commented, `\|\| true`, `&` | the runner's line, the same |
| a suite's line dropped | `test_the_self_tests_runner_holds_every_suite`: each of the 13 dropped from the table is reported; the runner refuses at run time |

- `test_check_parts.py`: the exact command list has the one line for twelve. "The twelve are contiguous" is now:
  exactly one command names a suite or the runner, with no argument, the table is the files on disk, and a slice
  runs neither.
- `test_viper_tokens.py`: `assertIn` of its own line is now the runner's line (anchored) and the suite in the table,
  with three mutations (line removed, commented out, suite dropped). The old form did not catch "commented out".

## What the runner does beyond record 0016 item 16, and what it found

- **ALONE (8 classes):** NothingLeftBehindTests, VprLockTests, FormTests, mutate's RunTests and ProgressTests (time);
  BootstrapGitEnvironmentTests, **HermeticEnvironmentTests** (it runs the former again) and TreeScriptTwinTests
  (writes `build/toolchain.env`), found by a traced run of the units (`traced/writes.json`). No unit writes
  `build/vpr`. The trace attributes creations and writes; a bare deletion by a relative path would be missed [I].
- **SPLIT:** 16 classes. A split class's tests must not depend on each other (the README says so).
- A pooled unit gets `CERASTES_JOBS=1`; an ALONE one the caller's value. A stopped run kills its units (the suite's
  own `NothingLeftBehindTests` caught that my first version did not).
- Output order: the pool's units in table order, then the ALONE ones; the per-suite lines at the end in table order.
- A class fixture that raises `SkipTest` is red (its tests are listed and never start). No suite does so today.
- Longest units at the lowest load: single tests near 300 s (RealDriverTests' share 317, PartCStructAmountTests 299,
  CellClassTests 271). They bound the stage's time whatever the job count. The box was not timed.

## For you

1. **In `$W`, run these only under `flock build/m4.7/build.lock`:** `run_selftests.py`, and `test_run_tests.py`
   whole (or with those classes): they run the real `bootstrap.sh --build-only`, which builds whatever is in `src/`
   and relinks `build/cerastes`. And a build beside a self-test run makes it red (seen twice tonight).
2. [I] On a small CI runner the stage can now hold up to `CERASTES_JOBS` Silicon JVMs at once (before: one). That
   is what the tests stage does there already. Not measured. Here: at most 7 at once at 12 jobs.
3. **No test pins 5182**: `test_run_tests.py:4311` has the floor `VIR_CASES_FLOOR = 2448`, `test_check_parts.py`
   reads the number from `check.sh`. Send me each value and I hand you the one-line patch.
4. **Text for `CLAUDE.md`** (Commands), replacing the "Harness self-test" line:
   `- Script self-tests: python3 scripts/run_selftests.py   (every scripts/test_*.py suite in a pool, --jobs N or CERASTES_JOBS; --serial; it rebuilds build/; one suite or class: python3 scripts/test_run_tests.py [Class])`
5. **Text for `doc/.../dev/testing.adoc`:** in the command block (line 102), beside `test_run_tests.py`, add
   `python3 scripts/run_selftests.py                 # every script's self-test, in parallel`; in "The full check",
   the self-test bullet: "runs the self-tests of the scripts, every `scripts/test_*.py` suite, cut into units that
   run at once (`scripts/run_selftests.py`)".
6. `.github/workflows` and `scripts/ci*.sh` name none of the twelve [R: grep]: nothing to change there.
