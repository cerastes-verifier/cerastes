# Audit K: the check made parallel (record 0016 item 16)

Snapshot `cf5811eace` against `d3909407c1`, in `$S/k3-wt`. 2026-12-24, 02:22Z to 02:47Z. [R] = seen in code or output of this session, [I] = inferred.

## Verdict

**Accept: nothing blocking.** I found no way in which a test of today's suites does not run, or a file is not linted, and the check says green.
Six should-fix items. Four are missing tests: the code is right today, and nothing would notice if it stopped being right. S1 is the one to do before the merge.

## Blocking

None.

## Should fix

**S1. Nothing tests that a red run exits non-zero** (`scripts/run_selftests.py:509`, `:497`, `:517`, `:442`). [R]
`check.sh` now trusts one exit status for all 13 suites. It is right today: the real script over two small suites exits 1 for a red pooled unit, a red ALONE unit and a red `--serial` suite, and `set -e` stops
(`logs/endtoend.log`). But these weakenings pass all 40 tests of `test_run_selftests.py` (`logs/mutrunner.log`):
  - `main` drops `run`'s status (`run(table, jobs); return 0`), and the same for `run_serial`;
  - `sys.exit(main(...))` becomes `main(...)`;
  - the problems of ALONE units are dropped after they are reported (no test has a red ALONE unit).
  Fix: one test that runs the script as a process with a red pooled unit, a red ALONE unit and a red `--serial` suite, and asserts exit 1 each time; one `red(...)` case with `alone=`.

**S2. The E2E requirement is not pinned for the classes that run alone** (`run_selftests.py:378`). [R]
The old pin in `test_check_parts.py` showed `[E2E=1]` on each of the twelve lines. Now it is on the runner's line, and `GreenTests` checks only that a pooled unit gets the variable.
A runner that removes it for ALONE units survives. The code is right (`env=None` inherits). Fix: let the `Alone` class of `test_a_pooled_unit_gets_one_job_...` record the variable too.

**S3. "Compared as sets and by count" is only half tested** (`run_selftests.py:351`, `:453`, `:332`). [R]
Comparing by count alone survives, at the unit and at the suite. So does accepting a split or ALONE name that matches two classes (`!= 1` made `< 1`).
Fix: a `TallyTests` case with the same number of ids and one exchanged; the same at suite level; a case with two classes of one name.

**S4. A package beside a suite file is run in its place** (`run_selftests.py:169`). [R]
With `test_a.py` (one failing test) and `test_a/__init__.py` (one passing test) the run is green: `importlib` prefers the package, while `python3 scripts/test_a.py` ran the file.
No such directory exists in `scripts/` today. Fix: after the import, refuse unless `Path(module.__file__).resolve()` is `<directory>/<suite>.py`, with a test.

**S5. The one line that makes the VIR cases' lint red when the token tool cannot run is untested** (`scripts/lint_viper.py:26460`). [R]
With file arguments (`build/vir-selftest/*.vpr`) `lint_file` is told to keep quiet about the tool's error, so only this line reports it. It works (exit 1 at 1 and 4 jobs, `probes/more.py`).
Replaced by `pass`, it survives `PoolTests`, `CommandLineTests` and all of `test_viper_tokens.py`; the rest of `test_lint_viper.py` was not run against it. The line is older than Part K.
Fix: a `PoolTests` case where `token_check_files` returns an error, for a directory and for files, at 1 and 4 jobs.

**S6. Record and code disagree where `fork` is missing** (record 0016 item 16; `lint_viper.py:26375`). [R]
The record says the lint then runs in one process. The code raises `ValueError` (a red run, so it fails closed). No platform of the CI lacks `fork` [I]. Fix: correct the record's sentence, or build the fallback with a test.

## Notes

- **N1.** A test that exists when the unit runs but did not when the suite was listed is silently not run, and the run is green (`run_selftests.py:261`) [R]. No suite does this today: the ids of all 13 are the same bare,
  with `CERASTES_JOBS=1`, and with the PR tier's `static` environment [R]. The unit could report every id it loaded for its class.
- **N2.** `check_sh_problems` sees only the literal `set +e` (`test_run_tests.py:4386`). `set +o errexit`, `set +ue` and `trap 'exit 0' ERR` before the stage pass it and the sandbox tests [R]. The base had the same gap.
- **N3.** `--serial` is green for a suite file with no `unittest.main()` block [R]. `check.sh` never uses it, and all 13 suites have the block [R].
- **N4.** No whole run of the runner exists on the snapshot itself: the three green runs had the older `walker_oracle.py`, `test_walker_oracle.py` and `test_run_selftests.py`; every other script is byte-identical [R].
  The session's final `check.sh` will be the first whole run.
- **N5.** `CLAUDE.md:22` still names only `test_run_tests.py` as the harness self-test; the harness-owner's text for it is not applied.
- **N6.** The order of the output for files and directories mixed in one lint call is untested (that weakening survives) [R]. `check.sh` never mixes them.

## What I found sound

**1. Tests that might not run** [R]. 39 fake suites through the runner (`probes/fakes.py`, `logs/fakes.log`); 38 ended as they should, the other is S4.
  - Red, as wanted: errors in `setUpModule`, `tearDownModule`, `tearDownClass` and class or module cleanups; `SkipTest` from a module fixture or at import; `sys.exit(0)` or `os._exit(0)` at import, in a fixture or in a middle test;
    an exit status changed by `atexit`; an unexpected success; a forked copy that runs on; a split class that shrinks; an ALONE name that matches two classes; repeated ids; an empty suite; a syntax error; a directory named `test_b.py`.
  - Green and counted: a class skipped by decorator, a skip inside a subtest, an expected failure.
  - No test id of the base is gone in any of the 12 suites; 21 are new, and 40 in the new suite. No suite has two classes, or two tests in a class, of one name.
  - With a prerequisite missing in `k3-wt`, `DocBuildWarningsTests` was red in the pool, not skipped: `CERASTES_REQUIRE_E2E` arrives.

**2. Files that might not be linted** [R]. 18 failures injected into a worker at 2 and 8 jobs (`logs/pool.log`): exits, signals, recursion, memory, unpicklable values, wrong types, a closed pipe.
  - Every one that lost or spoiled a result gave exit 2, named the file and never said "clean". The two cases that forked the worker still delivered a true result, except one that gave exit 2.
  - `CERASTES_JOBS` of `0`, empty, `-2` or a non-ASCII digit: exit 2. 99 jobs for 5 files, repeated paths, a file or map that vanishes, an unreadable file, a failed token batch, a missing token result: right, and where I compared them the same as the serial run.
  - 16 weakenings of the pool: 13 killed. The survivors are S5, N6 and one that changes nothing (the check before it already raises).

**3. State carried from file to file** [R]. I poisoned 11 module tables before each file, so that a read before the reset raises: 2173 files of four corpora, no such read, and the same results in another order. A control with an early read was seen.
  On 400 VIR cases with two files changed, the base's lint, the new one at 1 job and at 8 jobs print the same bytes (23 problems); 3 jobs in reversed order gives the same lines.
  The lint-owner's outputs for the pool and the serial run have equal hashes on all four corpora (21519 files), and his lint file is the snapshot's.

**4. The pins** [R]. Of 51 mutations of the real `check.sh`, `check_sh_problems` caught 41. Of the other ten, the sandbox tests of `test_check_parts.py` caught six, one changes nothing (a shell variable named `python3`), and three are N2.
  - Caught among others: `|| true`, `; true`, `&`, a pipe, a redirect, a filter, `--serial`, `--jobs 1`, a variable before the command, the line twice, commented out, in a here-document or under a condition, the export dropped, set to 0, unset or moved to another stage.
  - All 26 old fixtures that are gone were about a single suite's line; each has its twin on the runner's line. All 105 fixtures of the new set are caught.
  - A suite dropped from the table, or renamed on disk, is red before any test runs.
  - The runner's own weakenings, 21 of mine: 13 killed, 8 survive (S1: four, S2: one, S3: three). Dropping the id comparison, counting units instead of ids and ignoring a unit's exit status are each caught.

**5. The nightly parts and the PR tier** [R]. `check_parts.py` is unchanged, and `check.sh` differs only in the self-test stage.

**6. Two units on one path** [R]. The harness-owner's trace shows no fixed path under the tree written by a pooled unit; `.truncated-rtl-file.rto` in it is a false hit of his pattern on the word "truncate". A trace cannot place a deletion made through a directory handle,
  so I ran the 275 pooled units of eleven suites (2315 tests, 7 at once; not `test_lint_viper` or `test_lint_mutate`) with a marker file in `build/vpr`: the marker and every other file of the checkout (`__pycache__` left out) were unchanged at the end. I found no fixed port or socket in the tests.

## Owner claims checked

- Three green parallel runs with equal counts, and the serial counts per suite: the logs say so [R]. I did not repeat them.
- The serial `test_run_tests` was red. All 45 failures and errors are in three classes (LibraryFixtureTests 33, SystemHeaderMacroTests 11, NothingLeftBehindTests 1), and those passed when run again (93 tests, OK): read in the logs [R].
- The times in the reports: not checked.

## Runs that were red for a reason of the checkout

19 of the 275 pooled units failed in `k3-wt`. Three lack `doc/node_modules`. Nine of `test_run_tests` fail the same 37 test and subtest names, equally often, when run serially there, so the pool is not the cause. Seven are of `test_walker_oracle`, not repeated serially.
[I] The cause of these sixteen is the frozen binary, which has `base-wt`'s include path compiled in and so refuses `k3-wt`'s `cerastes.h`.

Not run: `BootstrapGitEnvironmentTests` and the other ALONE classes of `test_run_tests` and `test_mutate`, the whole runner, macOS.
Nothing of mine is still running. `k3-wt/build` is as I found it. Probes: `audit-k/probes/`, logs: `audit-k/logs/`.
