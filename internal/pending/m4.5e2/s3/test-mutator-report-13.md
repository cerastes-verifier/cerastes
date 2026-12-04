# test-mutator report 13 (instance 13, Task 14): the timed run on the final tree (local)

Changed no file under tests/, doc/, src/ or scripts/. Built nothing. No commit. No background job left.

## The run (ran, local)
- Tree: the session worktree, build = the final joined build (src/ = e2-j44), no rebuild.
- File list: `git ls-files -o --exclude-standard tests doc/modules/ROOT/examples` = 141 untracked files, plus the 4 modified
  files that still exist (`git diff --name-only HEAD`; the 10 deleted ones are skipped) = 145 files, in build/e2s3-tm13-files.txt.
- Command (local, 8 jobs, one runner, under the lock):
  `TIMES_OUT=$W/build/e2s3-tm13-times.txt flock $W/build/m4.5e2/local-run.lock python3 internal/pending/m4.5e2/s2/s0/timed_run_tests.py -j 8 $(cat build/e2s3-tm13-files.txt) > build/e2s3-tm13-run.txt 2>&1`
  with TMPDIR=/tmp/claude-1000/s/074123931779/scratchpad, `. build/env.sh`.
- `uptime` before: `06:03:45 up 1 day, 10:39, load average: 5.73, 8.53, 9.82`. After: `06:15:11 up 1 day, 10:51, load average: 37.25, 37.20, 25.55`.
  (Load climbed to 37 during the run: the auditors' single-file probes and, I think, other tenants; every time below is a "local time" under that load.)
- Wall time: 686 s (start stamp to end stamp; build/e2s3-tm13-{start,end}.txt). The previous timed run (tree e2-j43) took 707 s.
- Result: **436 passed, 0 failed, 0 skipped, native-ok runs: clang 77, GCC 77.** Harness exit 0. (The first timed run had 430 passed:
  the difference is the 6 test-rows of the files added or changed since.)
- Failures: none, so nothing to repair or report.

## The kept Viper (step 2, done the moment the run ended)
- `cp -a build/vpr build/m4.5e2/lint/vpr-final` (the directory did not exist; no -2 needed), done before anything else
  (before --check-headers, which does not touch build/vpr anyway).
- The run's id: **20261204T110347Z-b199c8b2** (MANIFEST line 1: "# run-id: 20261204T110347Z-b199c8b2"; harness
  message "build/vpr: run 20261204T110347Z-b199c8b2, 216 files expected").
- The copy holds 433 files: 216 `.vpr` files + the MANIFEST (217 lines: the run-id line and 216 entries; 216 listed =
  216 present). Identical file counts to build/vpr at the time of the copy (433 each).
  (Only the 216 `.vpr` files of the verified tests that keep Viper; the failing tests and rejected files keep none per the harness's rule.)

## Tests over 30 s (local time, load 5.7 at start, 27 to 37 during; `uptime` at the end of the run above)
50 `cerastes verify` runs were >= 30 s; ONE was over 60 s; none reached the 120 s class. Full list: build/e2s3-tm13-over30.txt.
- Over 60 s: tests/memory/negative/ptr_spec_loop_offset_apply_wrong.c --std=c++20: **70.3 s** (its c23 run: 56.5 s). Report 12 re-timed
  this file alone at 11.8 s (c23) and 12.7 s (c++20) at load 3.7, so the 70 s is load: the run had load 27 to 37.
- 45 to 60 s: ptr_spec_loop_offset_apply_wrong.c c23 56.5; negative/ptr_spec_apply_quantified_callee_second_pointer_wrong.c c++20 51.4, c23 47.8;
  ptr_spec_global_const_offset.c c23 48.0, c++20 44.0; ptr_spec_offset_struct.c c++20 45.1.
- 30 to 45 s (44 runs): ptr_spec_loop_offset_apply.c (44.0, 39.1), ptr_spec_range_offset_block.c (43.5, 40.5), ptr_spec_loop_offset_forall.c (42.0, 39.5),
  ptr_spec_check_base_offsets.c (41.4, 34.4), ptr_spec_check_offset_apply.c (40.9), negative/ptr_spec_check_offset_forall_bounds_wrong.c (40.9, 33.9),
  ptr_spec_offset_struct.c c23 (39.6), and 30 to 40 s: ptr_spec_check_offset_forall_value_wrong, ptr_spec_check_offset_apply_value_wrong, ptr_spec_apply_offset_check_wrong,
  ptr_spec_result_order, ptr_spec_loop_offset_forall_frame_wrong, ptr_spec_result_add, ptr_spec_range_offset_var, ptr_spec_argument_constant_first_wrong,
  ptr_spec_range_offset_loop, ptr_spec_check_offset_forall, ptr_spec_elem_atom_get_set, ptr_spec_forall_two_args_one_root, ptr_spec_range_offset_get_set,
  ptr_spec_forall_offset_args, ptr_spec_ens_offset_forall, ptr_spec_second_pointer_value_wrong, ptr_spec_elem_atom_zero, ptr_spec_loop_offset_forall_wrong,
  ptr_spec_invariant_walk, ptr_spec_range_offset_markers, ptr_spec_range_offset_enumerator_bare_c, ptr_spec_range_offset_bool (each with both modes where listed in the file).
- Nothing was near the 60 s ceiling on a quiet machine (the only one over 60 s is a load artifact, re-timed alone at 12 s).

## --check-headers (ran, after the run and the copy)
`python3 scripts/run_tests.py --check-headers`: **7155 of 7155 headers ok, 0 orphan golden files, 1 skipped**
(tests/differential/verifast: unmodified VeriFast originals without expect headers, as before).

## State
build/m4.5e2/test-mutator-state.md has a Task 14 section. Scratch left: build/e2s3-tm13-*.txt (file list, run output, times, stamps, over30 list).
Handoff to the lint-owner: read build/m4.5e2/lint/vpr-final/ (MANIFEST + 216 .vpr). Do not run another harness run in the session worktree
without first re-copying build/vpr, which another run overwrites.
