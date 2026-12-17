# test-mutator-14 report 1 (QL3 should-fix 5, 6, 7). 2026-12-16

**Outcome.** Done, installed in W and in audit-c3. [R] `NothingLeftBehindTests`: 47 OK (72 s; was 32 / 31 s) in W and in audit-c3; `test_viper_mutate.py`: 72 OK (10 skipped, as before) in both; `run_tests.py --check-headers`: 9956 of 9956 ok. Not run: the whole `test_run_tests.py`, anything on macOS.

Files (W): `scripts/run_tests.py`, `scripts/viper_mutate.py`, `scripts/test_run_tests.py` (`test_viper_mutate.py` unchanged). Worked in `build/m4.6/s3/test-mutator-14/ws/`, installed `.new` then `mv`.
audit-c3: `viper_mutate.py`, `test_viper_mutate.py` are `cmp`-equal to W's. `run_tests.py` equals W's except the V2 hunk (VERIFY_OPTIONS_ALLOWED and its comment, 5 lines): the task said "match W's" but it differed before by exactly that hunk, so I kept it. `test_run_tests.py` differs from W's by the same 242 diff lines as before (V2 parts). The pre-edit audit-c3 copies are `test-mutator-14/c3_run_tests.old`, `c3_test_run_tests.old`.

## Design decision to check
The brief says to kill the tool's group first, then sweep. The table must be read BEFORE the kill: a killed driver's children are reparented, and the tree no longer leads back to the tool (`test_run_tool_kills_a_child_of_its_own_session_at_a_timeout` needs it). So round 1 reads the table (bounded, `PS_TIMEOUT_S` = 5), then kills the group and the pid unconditionally, whatever the table held. If `ps` fails the kill is immediate; if `ps` hangs it is delayed by at most 5 s (the twin tests show this). A SIGSTOP freeze first would give no delay, but a frozen orphan after a harness SIGKILL is worse; not done.

## Should-fix 5 (`ps` unreadable)
- `kill_process_tree` (run_tests.py): round 1 kills `root`'s group (`kill_process_group`) and `root` itself (unless `reaped`) whatever the table shows; then the sweeps as before. `reaped` keeps the group kill only (the ql2 behaviour).
- Bounds: `PS_TIMEOUT_S = 5` (was 30) per table read, at most `KILL_SWEEPS` = 10 reads; `KILL_WAIT_S = 30` for the wait after a kill: `reap_bounded(proc.wait)` in `run_in_group` and `wait4_bounded(pid)` (WNOHANG polling) in `viper_mutate.run_silicon`'s exception path. A tool that does not die is reported on stderr and left. Added `import time` to run_tests.py.
- Tests: `test_a_tool_past_its_timeout_is_killed_when_the_process_table_cannot_be_read` (run_tool and viper_mutate.run_silicon; `process_table` -> []; killed within 3.5 s, tool `exec sleep 5`, child gone); twin `test_twin_the_table_only_kill_...` (ql3's table-only kill: the tool runs its 5 s, child alive); `..._exits_normally_leaves_its_group_dead_when_the_process_table_cannot_be_read` + twin; `test_a_ps_that_hangs_delays_the_kill_by_its_bound_only` (fake `ps` that sleeps; bound 1 s) + twin (bound 6 s); `test_the_wait_for_a_killed_tool_is_bounded` + twin (`KILL_WAIT_S` None waits for the tool's end); `test_the_bounded_reap_of_the_mutation_tool_...` (with its twin in the body).
- The existing "no tree at all" assertion now reads `(2, [ROOT])` (the pid is killed whatever the table shows, then one read that finds nothing new): a changed expectation of a harness unit test, not an `expect:` line.

## Should-fix 6 (a stop kills only what the harness started)
- `kill_process_tree(root)` with `root == os.getpid()` takes only the descendants (children of the harness, transitively), never sid/pgid members, never the caller; `stop_everything` calls it unchanged (docstring updated).
- Tests: `test_a_stop_of_a_harness_that_leads_a_pipeline_leaves_the_other_members_of_its_group` (QL3's probe: bash `set -m`, `stub.py | sh -c '... exec sleep 600'`; preconditions asserted: the stub leads the group, the sleep is in it; SIGTERM to the stub: the sleep survives), twin `test_twin_a_stop_that_kills_its_whole_group_...` (the stub's `kill_process_tree` wrapped with the old by-pgid kill: the sleep dies), and a mocked-table case `test_a_stop_kills_the_descendants_of_the_harness_and_nothing_else_of_its_group`.

## Should-fix 7 (no session column)
- `process_table`: where `ps` has no `sid` keyword (the second variant, three columns) the session of each process is read with `os.getsid` (`session_of`; None for a process that is gone or refused). So H4's child in a group of its own is found by `sid == root` on a `ps` without the column.
- Tests with a fake `ps` first on PATH (refuses `sid=`, else runs the real one): `test_a_ps_without_a_session_column_has_the_sessions_from_the_kernel`, `test_a_child_in_a_group_of_its_own_is_killed_after_a_normal_exit_where_ps_has_no_session_column` (three tool paths), twin `test_twin_without_the_kernels_session_ids_...` (`session_of` -> None: the child lives).
- macOS: **[I] not verified.** I recall BSD/macOS `ps` having `sess` as a session pointer, not an id, and `sid` as an unknown keyword (exit 1, which the harness reads as "no column"); `os.getsid` is POSIX and in the macOS libc. Untested: whether `getsid` of another process in another session succeeds on macOS (POSIX allows EPERM; then `session_of` gives None and the code falls back to the group kill and the descendants, as the brief asked). Next session: on the macOS CI image run `ps -A -o pid=,ppid=,pgid=` and `python3 -c 'import os;print(os.getsid(1))'`, and `test_a_ps_without_a_session_column_has_the_sessions_from_the_kernel` (it asserts the harness's own session is found) settles it.

## Weakenings checked by hand [R]
In a scratch copy: no unconditional kill (a pid only if in the table, no group kill) -> 3 failures; `own = False` -> both stop tests fail; `session_of` -> None -> 4 failures; `wait(None)` -> the bound test fails; `PS_TIMEOUT_S` ignored -> the hung-ps test fails.

## Leftovers
`ps` shows no process of mine. Stray `sleep 600`s of my weakened runs (found by cwd under the scratch dir) were killed by pid; the one `sleep 600` under another bash (lint-owner-5's `proofs.status` command) and others are not mine. Scratch copy `ws/` left under `build/m4.6/s3/test-mutator-14/`.
