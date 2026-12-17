# test-mutator-15 report 1 (QL4 blocking 2: a stop killed the reader of `> >(tee log)`). 2026-12-16

**Outcome.** Done, installed in W and in audit-c3. [R] `NothingLeftBehindTests`: 50 OK (74 s; was 47) in W and in audit-c3; `test_viper_mutate.py`: 72 OK in both; `run_tests.py --check-headers`: 9956 of 9956 ok. Not run: the whole `test_run_tests.py`, macOS.

Files (W): `scripts/run_tests.py`, `scripts/test_run_tests.py`. `scripts/viper_mutate.py` needs no change [R]: its `__main__` calls `rt.install_stop_handlers()` (line 873), so it takes the fix through `run_tests`. Worked in `build/m4.6/s3/test-mutator-15/ws/` (scripts copy that runs: `ws2/scripts`), installed `.new` then `mv`.

## The fix (run_tests.py)
- `install_stop_handlers()` (main thread only, after the thread check) records `_INHERITED_CHILDREN` = the pids whose ppid is this process, read from `process_table()` (one `ps`, bounded by `PS_TIMEOUT_S`; if `ps` fails the set is empty and the old behaviour remains).
- `kill_process_tree(root == os.getpid())`: the children of the harness are taken without the inherited ones, and `victims -= _INHERITED_CHILDREN` after the descent, so their descendants (reached only through them) are not killed either. Docstrings of `kill_process_tree`, `stop_everything` and `install_stop_handlers` say so.
- [I] An un-reaped child keeps its pid, so a pid in the set is not reused by a tool the harness starts (the harness waits only for its own Popen objects).

## Tests (NothingLeftBehindTests, test_run_tests.py)
- `test_a_stop_leaves_a_child_the_harness_had_before_it_installed_its_handlers_and_kills_the_one_it_started`: a bash script forks `sleep 600` and `exec`s the stub (so the sleep is the stub's child before any Python runs; asserted via /proc PPid); the stub installs the handlers and starts its own `sleep 600`. SIGTERM to the stub: the inherited sleep survives, the stub's own sleep dies.
- Twin `test_twin_a_stop_that_forgets_the_inherited_children_kills_the_one_it_had_before`: the stub clears `rt._INHERITED_CHILDREN` after the install: both die.
- `test_a_stop_leaves_the_descendants_of_an_inherited_child_and_kills_those_of_its_own` (mocked table, `_INHERITED_CHILDREN` patched).
- Weakening by hand [R] (scratch copy `ws3`, deleted): the two filters removed -> the real-child test and the descendants test fail (2 failures).

## audit-c3
Same hunks patched into `build/m4.6/s3/audit-c3/scripts/run_tests.py` and `test_run_tests.py` (pre-edit copies: `test-mutator-15/c3_run_tests.py.old`, `c3_test_run_tests.py.old`; patches `run_tests.py.patch`, `test_run_tests.py.patch`). Confirmed [R]: its `run_tests.py` differs from W's only by the 5-line V2 hunk (VERIFY_OPTIONS_ALLOWED + comment, `diff` lines 334-338); its `test_run_tests.py` differs from W's by 242 lines, the same as before (V2 parts); `viper_mutate.py` and `test_viper_mutate.py` are `cmp`-equal.

## Leftovers
No process of mine is running (`ps` shows no `sleep 600`, run_tests or viper_mutate). Scratch `ws/`, `ws2/` left under `build/m4.6/s3/test-mutator-15/`.
