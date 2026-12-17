# test-mutator-8 report 2 (the group kill must hold when the harness itself is stopped). 2026-12-16

**Outcome.** Done and installed. The harness could not pass the new cases before the fix (a signal to `run_tests.py` or `viper_mutate.py` did not reach the Silicon in its own session): fixed, no change to verdicts or output. The duplicate method is renamed. New/changed cases pass: `NothingLeftBehindTests` 19/19 in the working copy and in the tree; with `VlibcSourceFixtureTests`, `SiliconProverCapTests` and `SiliconExhaleModeTests`: 42 tests OK in the tree (28 s) [R]. Nothing was left running (`ps` for `sleep 600` and my python runs: empty).

## Fix (`scripts/run_tests.py`, `scripts/viper_mutate.py`)
- `run_tests.py`: a registry of live tool groups (`_LIVE_GROUPS`, lock), `start_tracked` (Popen in its own session, registered, refused once stopping), `untrack_group`, `stop_everything(signum)` (kills the tree of every registered group and of this process's own descendants, flushes, `os._exit(128 + signum)`: no unwinding, so a worker thread cannot start another tool), `install_stop_handlers` (SIGTERM, SIGINT, SIGHUP; main thread only). `run_in_group` uses `start_tracked`.
- `viper_mutate.py` `run_silicon` uses `rt.start_tracked` and untracks after `wait4`.
- The handlers are installed **only in each file's `if __name__ == "__main__":`**, never by `main()`, so in-process callers (the unit tests call `rt.main` and `vm.main` thousands of times) never get them.
- Exit statuses: SIGTERM 143, SIGINT 130, SIGHUP 129.

## Cases (`NothingLeftBehindTests`, test_run_tests.py)
Each starts the real script as a subprocess in a fixture root (copies of run_tests.py, viper_mutate.py, lint_mutate.py, lintcmp.py from the tree under test; a fake `java` that records its pid, starts `sleep 600 &` and records that pid; a `.vpr` test for the harness; a `.c` test with a kept Viper and map for the mutation tool), waits until the fake Silicon runs, sends the signal, and checks exit status and that neither the fake java nor its child is alive:
- `test_a_signal_to_run_tests_leaves_nothing_of_its_tree` (SIGTERM, SIGINT), `test_a_signal_to_viper_mutate_leaves_nothing_of_its_tree` (both).
- Twins, each leaves the fake Silicon alive: `test_run_tests_twin_without_the_handlers_...` (both signals; handlers not installed), `test_viper_mutate_twin_without_the_handlers_...` (SIGTERM: handlers not installed; SIGINT: handlers not installed **and** no tree kill, because the mutation tool also cleans up on KeyboardInterrupt in its main thread, so the handler alone is not what a SIGINT twin can remove there).
- Weakening check done by hand: with `install_stop_handlers()` removed from both `__main__` blocks, the two positive cases fail on all four signal/tool pairs (statuses -15/-2 instead of 143/130, run_tests under SIGINT never stops) [R].
- Found while writing them: `alive()` of the earlier cases could raise `ProcessLookupError` when a `/proc` entry vanished while read (a flake); now treated as gone. Cleanup of the twins kills the pids read at start, not the files' later content, and waits/closes the tool's pipes.

## Duplicate method
`VerifyOptionsHeaderTests.test_the_allow_list_holds_the_two_strict_options_and_the_vlibc_source_hook` existed twice (identical bodies, the second shadowed the first); the second is renamed `..._in_the_second_reading`; both bodies kept. A scan of all classes in the file shows no other duplicate [R].

## How it was run
Edited and tested in copies under `build/m4.6/s3/test-mutator-8/ws/` (scripts copied, other dirs symlinked), installed with `.new` then `mv` (run_tests.py, viper_mutate.py, test_run_tests.py), `--check-headers` green after. In the copy I also ran the 19 classes built on the fake verifier/front end (199 tests, plus the new ones): all pass except `FakeGoldenRelativePathTests.test_relative_path_from_the_root`, which fails only because the copy's ROOT is the scratch dir while the test makes its temporary directory under the real `build/` (an artifact of the copy, not of the change; not run in the tree). `test_viper_mutate.ExhaleModeTests` (fake java) passes. **Not run:** the rest of `test_run_tests.py` and `test_viper_mutate.py` (they include real-Silicon classes), as instructed.

## Notes for the orchestrator
- `walker_oracle.py:1921` (not mine) is still a plain `subprocess.run(timeout=)` on the front end (see report 1).
- The new cases use `tempfile` under `/tmp` like the file's other cases.
