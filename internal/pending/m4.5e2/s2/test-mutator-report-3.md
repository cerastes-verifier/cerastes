# test-mutator report 3 (Task 3: Flips X's re-run, Part X's new tests, the doc example), M4.5e2 session 2, 2026-12-03 16:04 to 17:16 UTC

Lane work, 6 jobs, capped table, outside the window; `refs/tmp/e2-x20` (= e2-il25 plus the eight Part X files), `build/cerastes` md5
`8a4e719c24839c5c98a43152daf61f2b`, `git status --short` empty before the runs and after (the doc example was copied in for its run and
removed again). The frozen binaries are `build/e2s2-frozen/`. Another tenant loads the box (load 4 to 68 during the runs, per group below).
Nothing else of this session ran in lane work. Nothing under `src/`, `scripts/` or any existing test was touched.

**Result in one line: Flips X's re-run, all 425 files (three groups): 0 FAIL, 0 outcome changed.** No ordinary test passed 120 s; 4 ordinary
runs passed 60 s; the runs over 120 s are all `tests/long/` files (list and alone re-timings below). The uniform row stays (the table of
Flips X) unless you read the slow list otherwise. Part X's eight new files: 7 pass, 1 needs a decision (`range_struct_past_end_live.c`).

## Method notes (one accident, disclosed)
- Per-file times: `run_tests.py` has no timing option. Group 1 ran first through the plain harness (no per-file times: wall time only).
  Groups 2 and 3 and Part X ran through `build/m4.5e2/s0/timed_run_tests.py`, which is `run_tests.py` itself with `run_tool` wrapped to log every
  tool run's wall time (the harness is imported, nothing in `scripts/` changed); the time of a `cerastes verify` run is the driver's wall time.
- **Accident:** my first attempt at group 1 started six single-file harnesses in parallel (xargs -P 6); `build/vpr.lock` refuses a second harness, so 71 of the 72
  invocations exited 2 at once without running a test, and one (`doc/.../array_of_structs_alias_error.c`, 2 runs, both PASS, 28 s) ran. Group 1 was
  then run properly, once, as one harness; that one doc file therefore ran twice (both times PASS). The failed invocations ran no test.
- Explicitly named `tests/long/` files ran in group 1 without `--long` (skipped 0): the harness runs a long file that is named on the command line.
  Groups 2 and 3 had `--long`.

## A. The re-run of every existing test whose Viper the flip changed (425 files = your 325 plus 100 heap-view files)
| group | list | files | verify runs | harness result | wall (UTC, box clock = +1 h) | load at start / end |
|---|---|---|---|---|---|---|
| 1 | flipsx-rerun-1-mustfail-tagged.txt (the 60 must-fail files with an expected error at a call or return line, plus 12 heap-view must-fail files) | 72 | 139 | **139 passed, 0 failed, 0 skipped** | 16:05:40 to 16:30:43 (25 min 03 s; the two `tests/long/` files in it are most of it) | 16.4 / 52.9 (1 min) |
| 2 | flipsx-rerun-2-primary-rest.txt | 265 | 517 | **1,165 passed, 0 failed, 0 skipped** (517 `cerastes verify` runs, native-ok runs clang 322 and GCC 322, 4 canaries) | 16:32:03 to 16:48:24 (16 min 21 s) | 68.2 / 21.2 |
| 3 | flipsx-rerun-3-heap-only-rest.txt | 88 | 170 | **318 passed, 0 failed, 0 skipped** (170 verify runs, native-ok clang 72 and GCC 72, 4 canaries) | 16:48:44 to 17:05:30 (16 min 46 s) | 15.5 / 4.5 |
Total: 425 files, 826 verify runs (group 1's 139 + 517 + 170), 0 failures, 0 skips. Every outcome is what it was (all 425 files PASS against their unchanged `expect:` rows).
Group 1's 60 tag-(ii) files, including the 45 `permission` rows at a call or return, are the group you wanted first: none changed (the new row did not add an error at any of those
lines, and none of them lost one).
Files: `build/m4.5e2/s0/g1.log`, `g2.log`, `g3.log` (full `-v` output), `g2.times`, `g3.times` (tool-run times), `g1.wall` to `g3.wall`.

### The slow list (verify runs over 60 s; per-file times of groups 2 and 3)
Group 1 has no per-file times (see the method note); its slow members are the two `tests/long/` files (wall time above) and nothing else known.
| run | c23 | c++20 | group | long? |
|---|---|---|---|---|
| tests/long/memory/negative/owning_global_leaf_replace_member_false_alarm.c | 530.4 s | 473.3 s | 3 | yes (timeout 1080) |
| tests/long/memory/negative/owning_field_loop_chain3_drop.c | 233.0 | 217.0 | 3 | yes (540) |
| tests/long/memory/owning_field_loop_chain3.c | 159.7 | 159.9 | 3 | yes (360) |
| tests/long/memory/negative/owning_field_loop_chain3_free_mid.c | 115.5 | 106.1 | 3 | yes (360) |
| tests/memory/negative/written_atom_member_gives_away.c | 77.5 | 84.1 | 2 | no |
| tests/memory/negative/owning_field_loop_chain_drop.c | 81.1 | 84.0 | 3 | no |
| tests/memory/owning_field_loop_chain.c | 64.6 | (under 60) | 3 | no |
| tests/memory/negative/owning_field_loop_owning_local_drop.c | 62.1 | 61.6 | 3 | no |
| tests/memory/owning_field_cover.c | 60.9 | 60.4 | 2 | no |
Over 120 s: the first three rows (all `tests/long/`, c23 and c++20 each). No ordinary test is over 120 s. These times were taken at load 4 to 68
(group 2's start at 68), so they are upper bounds; the alone re-timings follow.

### The runs over 120 s, and the slow ordinary tests, re-timed ALONE on both builds (c23, one run each, nothing else of the session on the box)
Stopped on your word at 17:16 UTC (nothing decides on them: no ordinary test passed 120 s, so "newly over 120 s" has no candidate). Measured (c23, alone, load about 8 to 9):
| file | lane build (flipped) | frozen build (pre-flip) | difference |
|---|---|---|---|
| tests/long/memory/owning_field_loop_chain3.c | 147 s (17:11:05) | 137 s (17:13:22) | +10 s (+7 percent), both under its 360 s timeout |
The in-flight run of `owning_field_loop_chain3_drop.c` (lane build) was killed cleanly (the script and its verify process, inside the lane's container; no process of mine is left on the box,
checked with `ps`); its figure is lost. **The rest not run: not needed, no ordinary test over 120 s.** The slow ordinary tests (written_atom_member_gives_away, owning_field_cover,
owning_field_loop_chain_drop, owning_field_loop_chain, owning_field_loop_owning_local_drop) were not re-timed alone either; their figures above are the shared-box ones.

## B. Part X's eight new files (ran once, timed; 17:06:31 UTC, load 10)
`run_tests.py -v` through the timing wrapper over `tests/memory/range_struct_past_end.c` and the seven negatives: 22 passed, **2 failed** (both are the one file
`range_struct_past_end_live.c`, one per mode), 4 canaries; every verify run 6.1 to 11.5 s (nothing near 60 s). Log: `build/m4.5e2/s0/px.log`, times `px.times`.
| file | registered row | printed | outcome |
|---|---|---|---|
| range_struct_past_end.c (positive, 4 functions) | verified | verified, native-ok clang and GCC in both modes | PASS |
| ..._pass.c | permission @ L23 | permission @ L23 | PASS |
| ..._local.c | permission @ L24 | permission @ L24 | PASS |
| ..._return.c | permission @ L18 | permission @ L18 | PASS |
| ..._zero.c | permission @ L26 | permission @ L26, one error (no second error from the count-0 callee) | PASS |
| ..._cell.c | permission @ L22 | permission @ L22, one error | PASS |
| ..._maybe.c | permission @ L24 and @ L32 | exactly those two | PASS |
| ..._live.c | permission @ L25 | **two errors at L25**, both `permission`, in both modes (below) | **FAIL, reported, not patched** |
The first run printed no unregistered category and no other line: no question-160 correction was needed in the seven passing files, so there are none to list.

**`range_struct_past_end_live.c` (a second error, so reported with its output rather than patched):**
```
tests/memory/negative/range_struct_past_end_live.c:25: error: permission: calls `watch`, which needs `&p[n]` to point to a live object
tests/memory/negative/range_struct_past_end_live.c:25: error: permission: passes `&p[n]`, which may point outside the structures this function holds
```
The designed error (the new row) is there at the call line. The callee's own live row still fails on the same line (Silicon goes on past the new row's failure, as
for the one-object row of a difference, record 0065 item 4 / question 477). The closing-brace error that the record's paragraph lists for this shape today ("returns without owning
`p[0..n)`") does not appear. Proposed correction, for your word: a second `// expect: error permission @ L25` row (duplicate rows are accepted by the harness; `tests/long`
files already carry three), with the `Pins:` line saying the live row is the callee's own and Silicon assumes the failed new row and goes on. Same rows in both modes. The positive
(`range_struct_past_end.c`) verifies, which is the right-value program of every one of the seven twins (their `&p[n]`, `&p[1]`, `&p[i]` become `&p[0]` or `&p[i]` with `i < n`); a
live-callee right-value call (`watch(&p[0])`) is not in the positive: tell me if you want one added.

## C. The doc example (invariant 8)
`doc/modules/ROOT/examples/memory/range_struct_past_end_error.c` (new, untracked): `// expect: error permission @ L21`, `// mode: c23, c++20`, one `// tag::source[]` / `// end::source[]`
block (the file's lines 4 to 23: a structure `point`, `void ignore(struct point *)`, `pass_past_end(struct point *p, int n)` with `owns_range(p, n)` in the requires and the ensures, the call `ignore(&p[n]);` at L21).
Ran once (copied into lane work, then removed): 2 passed (c23, c++20), 8.5 and 8.6 s; it has no `native-ok` line, so the harness did not compile it; I compiled it with this workstation's clang 23 and gcc 15 (`-Wall -Wextra -Werror`, both languages): clean. **The exact console line, identical in both modes** (as `build/cerastes verify` prints it, path from the repository root; exit status 1):
```
doc/modules/ROOT/examples/memory/range_struct_past_end_error.c:21: error: permission: passes `&p[n]`, which may point outside the structures this function holds
```
It has not been added to any doc page or to `check_doc_examples.py`'s list by me (the pages are yours); it is a default-run test already (the examples directory).

## Not run / notes
- Not run: Part C's tests, Flips C, the drafts; the 16 `ptr_spec_*` files are not in lane work. `check_doc_examples.py` for the new example.
- Lane work is left at refs/tmp/e2-x20 with `git status --short` empty (checked after the doc example's removal). Builds were not touched (held).
- State for a fresh instance: `build/m4.5e2/test-mutator-state.md` (exact: the 16 `ptr_spec_*` files and their unsure rows, the `(void)a;` test bug in `ptr_spec_check_add.c`, the four staging pins).
- Token count: about 270,000 estimated.
