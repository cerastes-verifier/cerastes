# test-mutator-V, instance 2: lane A, pairs (M4.8 session 1)

## Verdict
Done except the two items owed below. No wrong program verified. 73 new test files (list: S/lane-a/mine.txt), each with the rows its
header expects on the frozen base, both modes unless C-only or .cpp. Table with every file: S/lane-a/pairs.md.
1. `twin-exempt`, 86 files: 81 reasons hold; 3 twins were missing and are written (heap_array_loop_struct_part_maybe_null_order,
   own_walk_block_site_contract_list, own_via_cond_unfold_only); 2 markers were stale (cerastes_h.cpp, shadow_checks_not_other_names.cpp).
   The 5 markers are replaced by plain comment lines, line count unchanged (two of the files are golden tests; run, PASS).
2. Gaps: Part E's shapes (8 new files); audit A3's rows (22 pairs `array_rows_param_depth3_*`, one more held); Audit J's three sets
   (9 files `own_list_nodes_byref_*`); the dispatcher with a result block (its row had a pair: fnptr_ct_result_values + _unwritten;
   question 824's refusal for a type with an implementer had none: 3 files `static_local_ext_dispatcher_block_*`).
3. Question 1020: a self-test for the signal paths is written and passes standalone, not added to scripts/ (yours).
4. Pins of 2209: F21, F22, R10, each with its positive (R10's positive also needed an `error` twin).

## For you to decide
1. **F22 is not a defect.** `struct P ga[2];` has external linkage and no initializer: record 0041 item 3 says its value is unknown
   (another unit may define it). `int gs[2];` fails the same way; with `static` both verify. The pin is written and its comment says so.
   The note (m4.8.md l. 701, J2-4) and the plan's F22 read it as a false alarm: correct the note / drop the M8 row, your call.
2. **A lint false alarm on correct Viper** (lint-owner): a range of structures with an array member beside a range over matrices
   (A3's x03): `lint_viper.py` (base) reports 4 rows, "no type witness entry names `p_a__0`" in `f_both__0__wf`. The pair verifies and
   fails as expected but would turn check.sh red: held in S/lane-a/held/ (2 files), not in tests/.
3. **Add the self-test** S/lane-a/selftest_1020_patch.py to scripts/test_run_tests.py (after TwoReadingsDriverTests; it uses
   rt.load_env, os, signal, subprocess, tempfile, time). 3 tests, OK on the frozen base (runner selftest_1020_run.py, 7 s): the
   reading's child killed; SIGINT and SIGTERM to the driver; the twin without the FIFO. The FIFO is `stdlib.h` in a -I directory,
   which only the user-directories-first reading opens.
4. **The 300 s limit** ran once by hand on the base (exit 3, "did not finish within 300 seconds"). A cheap test needs src/driver:
   a `TwoReadings` limit that can be set (used at two_readings.cpp wait() and build_reading, today `kTimeoutSeconds`) and a hook
   `--cerastes_verify_selftest=readings_timeout` in verify_main.cpp that sets it to 0, as `silicon_timeout` does; the test is
   commented out at the end of the patch. Otherwise a 300 s self-test, or none.

## Expect lines changed after a first run (all in new files)
- `array_rows_param_depth3_forward_wrong.c`: A3 measured two rows in `bad_fw_reads_two_to_owns` (needs to own; may be one object);
  the base reports the first only. The second is in the emitted Viper (position map), so it is masked, not dropped. One expect
  line removed, the others renumbered.
- Code changes after a first run (categories unchanged; lines renumbered where they moved): unused-variable reads and
  `[[maybe_unused]]`; `pairing_return` lost `(void)a` (refused: a row pointer as a value); `forward`'s `g_*_rr` helpers no longer
  add (A3's sums overflow); negatives that call an `ok_` function carry it; one matrix file split in two (the first failed `check`
  made the second unreachable); `dispatcher_block_stays*` `where` reworked; `matrix_member_designated_init.c` `.n = 0` (C++ warns).

## Ran / not run
- run_tests.py on the frozen base (memrun, 1 at a time): the first twins, the 5 edited positives, Part E, .cpp pair, pins, dispatcher.
  --check-headers ok (16756 of 16756, with others' files in the tree).
- clang4 lane, frozen base binary: the ported and list files, then all new .c once more (`tmv2-final`: 145 runs in header modes, rows
  and lines compared exactly: 0 mismatches). The harness was NOT run over the ported (`array_rows_*`) and `own_list_*` files:
  their native-ok was checked by gcc-16/clang-21 -Wall -Wextra -Werror compiles only (all 31 new positives clean).
- lint_viper over the emitted Viper of the new tests: clean but for the held pair. Slowest run 49 s.
- Not run: check.sh, any mutation, the suite's existing tests beyond the 5 edited.
- Owed: F18's four shapes (M4.8's last session, after S20).
- Files in tests/ that are not mine (other agents', untracked) and tests/README.md's change: not touched.
- Left on clang4: ~/cerastes-lanes/m4.8/runs/tmv2-* (mine). No process of mine runs. counsel calls: none.
