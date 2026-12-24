# test-mutator report 5 (S12 session 1): the scope exit at a `break`, the battery's unrun mutant

## Outcome
Two must-fail tests close N1. The single permission row of the battery mutant, dropped, does not make the twin verify (nor turn it green-to-red): the next row fails at the same line. [R] unless marked. No existing test or `expect:` line touched.

## 1. N1
- [R] Search (`test-mutator/brk/find.py`, `all.py`) over `il-analyst/regen1` and the new tests' texts: 1690 `goto l_brk__k`; a loop `break` behind scope-exit rows stands in two must-fail programs, neither with an array: `jump_break_cell_consumed` (a scalar cell) and `owning_field_break_out_leak` (a struct). (The 12 gotos with exit rows that are not loop breaks are `switch` breaks.)
- [R] With the rows before the `break`'s goto dropped, c23 and c++20: `jump_break_cell_consumed` VERIFIES (so an existing test catches a dropped loop-`break` exit of a scalar cell); `owning_field_break_out_leak` still fails (`assert false`, the holder check, line 119). No existing must-fail test has an ARRAY's exit at a loop `break`.
- [R] New (both `error permission`, c23 and c++20):
  - `tests/memory/negative/array_loop_break_exit_read.c` @ L28 (p21; twin `tests/memory/jump_break_cell.c`)
  - `tests/memory/negative/loop_return_frame_array_break_read.c` @ L33 (p19; twin `tests/memory/loop_return_frame_array_structs.c`)
  Changed from the probes: the unused `n` and its `requires` are gone; p21's `if (i >= 0)` wrapper is gone.
- [R] `cerastes verify`, `frozen/base` and `frozen/new1`, both modes (8 runs): that one error each.
- [R] With the break's 10 exit rows dropped, all 8 texts VERIFY.
- [R] Lint, worktree `lint_viper.py` (md5 0165f32e): the 4 new1 texts clean; the 4 new1 MUTANTS (rows deleted, maps renumbered) also clean, so the tests are the only guard besides the lowering.
- [R] For you: the BASE-emitter texts of `loop_return_frame_array_break_read` are refused (`v_a__2 ... is not exhaled before this goto l_end`), 1 problem per mode, by the base lint too. It is the old-shape over-refusal auditor-L2 named for p19; the new lowering's text is clean (0 refused).

## 2. The battery's unrun mutant ("a permission row dropped") on `negative/loop_return_frame_array_kept.c` (lifetime@34, new1 c23 text; `test-mutator/brk/perm/`)
| Dropped from landing `l_ret__1` | Silicon |
|---|---|
| nothing | fails, line 203 (`assert forall`, `a[1].y`'s `v_int`) |
| line 203 alone (the row the error stands on) | does NOT verify: line 204 (`d_int`), same source line and category, so the test stays as it is |
| all five `assert` rows (201-205) | does NOT verify: the `exhale` at 208 fails |
| 203-205 and the `exhale`s 208-210 (that member and the liveness cell) | VERIFIES |
So no single row of them is load-bearing here: the sibling `assert` rows overlap, and the `exhale`s repeat the `assert`s. The landing's `assert`s name the error; the `exhale`s have no `.map` entry [R: none for lines 206-210], so [I] a driver run with only the `assert`s dropped would report an unmapped failure and the test would still fail. Not run through the driver.
The battery's own mutant drops a different row (an `ensures` row, `len(block_of(p_b__0)) == 1`, `tools/lint_battery.py:299`); I ran what the briefing names, not that one.

## 3. Checks
- [R] `run_tests.py --check-headers`: 11395 of 11395 ok, 0 orphan goldens, 1 skipped.
- Not run: `run_tests.py` on the two new files (verified by `cerastes verify` directly), `test_run_tests.py`, native compile (no `native-ok` on them).

No processes left. The mutation lane waits for your word.
