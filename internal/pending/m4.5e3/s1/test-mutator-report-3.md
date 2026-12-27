# test-mutator, briefing 3: four planted faults (report 3)

6 of 6 Silicon runs used (3 at once, through `S/tools/memrun`), on `S/k2/vpr` (c23) and `S/k2/st`. Nothing in W/tests or W/scripts was edited; no commit, no index change.
Files: `S/test-mutator/carriers3/` (`mkplants.py`, `base/`, planted `.vpr` + `.map`, `.out`, `.time`). Rows appended to `S/carriers.md` ("Briefing 3").
`oldinv` was planted by an inline script (`old((` -> `((` on L78-80 of `base/oldinv.vpr`), not by `mkplants.py`.

## Lint (the hardened `W/scripts/lint_viper.py`, CLI, `-j 1`)
Every planted file: clean. So each of the faults is a real limit of the lint (none is refused). Every unplanted copy: clean.

## Verdicts (the harness's mapping, `viper_mutate.map_errors`; `verdict.py`)
1. `old` off a class read in a method.
   - Named test `forall_set_one_old_second_write.c` (L56, L90): **does NOT carry**. Silicon still reports `postcondition @ L21`, from L89: the conjunct `a[j] == v`, which fails when j == 0 (the body's `a[0] = 7`), has the same category and source line. The L90 error is gone, the report set is unchanged.
   - Other must-fail test `inc_all_second_invariant_wrong.c` (the read is in a loop invariant; `old` off L78-80): **carries**: `invariant-preserved @ L18` lost, file verifies. No draft written.
2. Constants.
   - User's index, `ptr_spec_forall_offset_index_wrong.c`, `- 1` dropped on L43 and L96 (all 8 places): **carries**: `postcondition @ L18` lost, verified.
   - Class's tie, self-test `e2c4_two_args_p_p1_false_fail`, `+ 1` dropped on L45: **carries**: `assert:assertion.false @ L87` lost, verified.
3. `forall_sorted_loop_reversed.c`, L81 and L82 together: lint clean, **carries**: `invariant-preserved @ L19` lost; `postcondition @ L27` reported instead.
4. Landed `forall_unindexed_root_loop_wrong.c`, `a[m]` through `b` on L99, 100, 120, 121, 122, 124, 137, 138 (none left): lint clean, **carries**: `invariant-preserved @ L23` lost, verified.

## For the orchestrator
- Record item 11 / the table: name `inc_all_second_invariant_wrong.c` for the `old` limit, not `forall_set_one_old_second_write.c`. Counsel's reading of that file was wrong.
- The `old` limit's carrier is a loop-invariant row. No must-fail test carries an `ensures` row of it (by survey of the files with `cerastes_old` and `cerastes_forall` in `tests/`; the doc examples with both were listed but not read).
  If the record wants one: by reading, the second-write test with `&& a[j] == v` removed, as a NEW test (the existing file and its `expect:` stay). Not written, not run.
- The two constants were planted in one direction (dropped). The other directions were not run.

## Not run
No unplanted run (the baselines are the tests' own `expect:` lines; k2's Viper equals the base's by `S/k2/cmp-vpr.txt`: 17738 compared, 0 differ, 10 new). No c++20 mode. No suite, no lint beyond the files above.

## Addendum: the `ensures` carrier of the dropped `old` (asked by the orchestrator after the hand-back)
New file `W/tests/memory/negative/forall_old_kept_wrong.c` (untracked: not staged, not committed). It is `forall_set_one_old_second_write.c` without `&& a[j] == v`; `#include <stddef.h>` dropped; new `Pins:` line.
- `run_tests.py --check-headers`: 14806 of 14806 ok.
- `run_tests.py` on the file, both modes: 2 passed, no front-end warning. Binaries: **W's build** (`W/build/cerastes`), not `frozen/l1`; `git diff 081d3e04 -- src include` is empty, and only `selftest_cases109.inc` is newer by mtime than the binary.
  Viper kept in `S/test-mutator/old/vpr` (not `build/vpr`); log `S/test-mutator/old/run.log`.
- Planted: `old(..)` off the read on L55 and L88 (no other `old` in either file): both modes verify, so the test turns red. Lint of planted and unplanted files (4): clean.
- 4 Silicon runs for this addendum (2 by the runner, 2 planted), 10 in all for briefing 3 and its follow-up.

## Second follow-up: Audit L's other admitted faults (6 Silicon runs, 3 at once)
Rows: `S/carriers.md`, last section. Files: `S/test-mutator/carriers4/` (`mkplants.py`, `base/`, planted `.vpr` + `.map`, `.out`, `.time`). Lint: `S/l1-wt/scripts`, all planted and unplanted files clean.
All six faults turn an existing must-fail test red. No new test was written; nothing in W/tests or W/scripts was edited here.
Not covered (by reading): one element left out of an arithmetic obligation row (every element of those tests can fail). Not run: the unplanted files, c++20, the `__wf` framing rows of a binder-free read.

## Third follow-up: `requires .. ==> (0 == 1)` (1 Silicon run)
`forall_unindexed_root_wrong.c` (c23, `S/k2/vpr`), L56's consequent replaced by `(0 == 1)`: the final lint (W/scripts) says clean, Silicon verifies, `postcondition @ L24` is lost. Row in `S/carriers.md`; files `S/test-mutator/carriers5/`. Second run not needed.

## Fourth follow-up: `tests/memory/negative/forall_invariant_entry_state.c` (Audit L re-read, F2)
The auditor's `q4.c` with the house header (untracked: not staged). `permission @ L18`; twin `tests/memory/forall_fill_range.c`.
`--check-headers` 14807 of 14807; both modes on W's build: 2 passed, no front-end warning (`git diff 081d3e04 -- src include` empty). Viper in `S/test-mutator/entry/vpr`.
Planted once (c23): the entry row moved above `i := 5`: Silicon verifies; lint of planted and both unplanted files clean. 3 Silicon runs. Rows for it and for F1's three in `S/carriers.md`.

## Mutation lane for Commit 1: `viper_mutate.py` over the five new must-fail tests
Viper: `regen_vpr.py --cerastes S/frozen/l1/cerastes` into `S/test-mutator/mut-c1/vpr` (10 files, byte-equal to `k2/vpr` and, for `old_kept`, `old/vpr`). The tool mutates the first mode (c23); `--rows expected`, 3 jobs, `MEM_ONE=16G`, one runner (`run.sh`; java seen at most 5).
Results: `mut-c1/*.jsonl`, `*.log`, `owed.md`. The new `forall_invariant_entry_state.c` is not in the lane (as told).

| class | mutants | killed | survivors |
|---|---|---|---|
| assert-dropped | 38 | 5 | 33 |
| clause-dropped | 8 | 1 | 7 |
| conjunct-dropped | 12 | 0 | 12 |
| bound-widened | 105 | 41 | 64 |
| guard-true | 37 | 13 | 24 |
| amount-raised | 4 | 4 | 0 |
| all | 204 | 64 | 140 (0 invalid; every base run gave its `expect:`) |

Per test (killed/survivors): wf_tie_wrong 3/17, wf_state_wrong 2/14, unindexed_root_wrong 37/26, unindexed_root_loop_wrong 5/69, old_kept_wrong 17/14.

**Every failing row is killed when dropped:** tie L130, state L163 and L185, root L103, loop L121 (`clause-dropped`), old_kept L88. The survivors are on rows that hold in these tests (`--rows expected` takes every row of the expected C line, and here a whole contract or invariant is one line).

**Why no survivor is owed (all 140):** the base compiler emits byte-identical Viper for all five tests (`k2/cmp-new-tests.txt`: 10 compared, 0 differ; `old_kept` checked here with `frozen/base`), so no row in them is new to Commit 1.
The tool's own `--new-vs S/base/vpr` still calls 52 of its 77 unkilled groups NEW: its default shape is the whole row, so the rows of a new program count as new. `owed.md` lists them.

**Survivors by kind**, with an existing test whose failing row is of the same kind:
| kind (survivors) | rows (Viper lines, c23) | killed elsewhere by | run? |
|---|---|---|---|
| `__wf` framing (21) | tie 127-129; state 162, 184 (and the weaker mutants of 185) | this lane: `forall_wf_state_wrong` 185 dropped; `array_rows_forall_beside_unframed` (row made vacuous) | yes |
| `__wf` obligation, overflow (10) | tie 130, 131; state 163 (weaker mutants) | `forall_site_overflow` (row dropped); 131 is the constant `2147483647 != -2147483648` and cannot fail | yes / by reading |
| return: the contract's ownership rows (33) | root 90-101; old_kept 82-87 | `range_callee_keeps_kept`, `range_return_sum_term_kept_cell` (pointer-contract rows, no quantifier in them) | by reading |
| return: the clause (7) | root 102, 103 (weaker mutants); old_kept 88 (weaker) | `forall_ensures_three_wrong` (row made vacuous) | yes |
| loop framing `assert`, entry and body end (38) | loop 97-100, 135-138 | `forall_invariant_outside_array` (both narrowed), `forall_invariant_entry_state` (entry row moved), `forall_invariant_unframed_read` | first two yes; dropping ONE back-edge row alone: none known |
| loop invariant, clause (11) | loop 116, 118, 121, 123 | this lane: 121 dropped; `forall_sorted_loop_reversed` | yes |
| loop invariant, flag (20) | loop 117, 119, 120, 122 | `forall_fill_local_skip`, `forall_fill_local_far` | by reading |
"Yes" for a named existing test means an earlier planted run of this session showed its row carries the error, not a `viper_mutate` run over that test.
