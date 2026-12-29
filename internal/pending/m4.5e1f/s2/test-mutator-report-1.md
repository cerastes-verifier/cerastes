# test-mutator report 1: table T-P, items (1) to (3); item (4) not run (S/frozen/p0 absent at 2026-12-29T03:37Z)

Base: S/frozen/base/cerastes (9591cb2729). C mode only (`--std=c23`): no C++ run. Every run through S/tools/memrun.
Nothing under tests/ or scripts/ was touched. Scratch: S/test-mutator/.

## Programs
- gen.py -> tp/<shape>_{R,Wb,Wa}.c: shapes 1 to 16 (76 files; 16a has R only). Checked lines are tagged /*RB*/, /*WbB*/, /*WaA*/.
  R holds the true forms of the checks, Wb one false check in the body, Wa one false check after the loop.
- gen_g.py -> g/g01..g11 (regression programs). nk/: every tp program with the keeping call taken out (main argv: `take` given an `ensures`).

## Results
- R and W with the keep: every one `permission` at its loop (both Wb and Wa end there too, so the base times are of a false alarm).
  Exception: shape 10 is `rejected cerastes-unsupported_annotation` (exit 2), see finding 1.
- The same without the keep, on the base: every R verified, every Wb one `check` at its body line, every Wa one `check` after the loop.
  This is the validation that the wrong programs are wrong for the one intended reason, and the comparison for item (4).
- G: 11 of 11 verified.

## Findings
1. Shape 10 cannot be measured: a written range atom in a loop invariant is refused ("a range atom written in an invariant: M8,
   decision 0065 items 1 and 14"). internal/notes/m4.5e1f.md says it "takes its amount from the first slot at the loop's entry"
   and that T-P must place it. Nothing of that exists on this base: item 6 has nothing to do for it.
2. My first G programs kept a share of an `int` cell beside an `int` range: the base rightly refused the `ensures` (the cell may be
   an element), and g05 then ran past 180 s. The keep is now on a `char` cell. No tool defect.
3. Without the keep, a heap block's array read in a loop INVARIANT is refused (`this loop invariant reads p->a[2], which this loop
   does not hold`); with the keep the same program says `begins without the permission`. Shape 9 now reads it in the body only. Outside this row.
4. Slow on the base without any keeping call: 14b (two cells beside the range) 38 to 48 s; g05 (two ranges and a cell, `return`
   in the loop, verifies) 84 to 92 s; 14a, 14c, 14d, 14e 13 to 17 s; all others under 11 s.

## Which shapes should keep today's text (a prediction: NOT measured, p0 does not exist yet)
The candidates are the shapes that hold two or more atoms of one Viper field: 14a to 14e, g04, g05, g10. `many_read_atoms`
(question 1917: two read ranges, or two read cells) would exclude 14b, 14c, g04 and g05 and NOT 14a (one cell), 14d (owned range),
14e (owned cell) or g10. `many_field_atoms` (question 1919: any two atoms of the field) would exclude all of them, 14a included,
although one read range beside one cell was measured harmless at calls (T-S). 07b (one `reads(*s)` with two array parts) counts
as one atom under both rules. Whether either set is exactly the slow set is what item (4) measures. Independent of time:
16a (element given away) and 16b (owned range only read; item 6 leaves owned places unchanged) must stay `permission`.

## Left for item (4)
Run tp/ and g/ on base and p0 back to back (same jobs, 300 s; base's comparison for tp is run/nk), table S/t-p-time.md, then
S/tools/probe.py on each R (needs --keep-vpr runs on p0). State: S/test-mutator-state.md.

# T-P, items 1 to 3: the spikes on the base binary (9591cb2729), seconds of the whole `cerastes verify`, 180 s limit, at most 6 runs at once, other sessions' load beside them

| shape | R with keep | Wb with keep | Wa with keep | R no keep | Wb no keep | Wa no keep |
|---|---|---|---|---|---|---|
| 01f_scalars_for | permission 5.0 | permission 5.0 | permission 5.0 | verified 7.3 | check 7.4 | check 7.3 |
| 01w_scalars_while | permission 5.0 | permission 4.9 | permission 5.0 | verified 7.0 | check 7.0 | check 7.0 |
| 02_offset | permission 4.8 | permission 4.7 | permission 4.7 | verified 5.6 | check 5.7 | check 5.6 |
| 03_string | permission 4.7 | permission 4.7 | permission 4.7 | verified 5.5 | check 5.5 | check 5.6 |
| 04a_struct2 | permission 5.2 | permission 5.1 | permission 5.2 | verified 6.1 | check 6.3 | check 6.2 |
| 04b_struct3 | permission 5.3 | permission 5.4 | permission 5.4 | verified 7.3 | check 10.3 | check 7.9 |
| 05_rows | permission 4.8 | permission 4.9 | permission 4.8 | verified 4.7 | check 4.9 | check 4.8 |
| 06_matrix | permission 5.0 | permission 5.0 | permission 5.0 | verified 5.6 | check 5.8 | check 6.1 |
| 07a_part_one | permission 4.5 | permission 4.7 | permission 4.5 | verified 5.3 | check 5.4 | check 5.4 |
| 07b_part_two | permission 4.7 | permission 4.7 | permission 4.7 | verified 5.6 | check 5.9 | check 5.9 |
| 08a_guarded_n | permission 4.7 | permission 4.6 | permission 4.7 | verified 4.7 | check 4.7 | check 4.7 |
| 08b_guarded_flag | permission 4.6 | permission 4.6 | permission 4.6 | verified 4.7 | check 5.3 | check 5.0 |
| 09_heap_part | permission 7.1 | permission 7.1 | permission 7.1 | verified 7.6 | check 7.6 | check 7.4 |
| 10_written_atom | rejected 0.1 | rejected 0.1 | rejected 0.1 | - | - | - |
| 11_main_argv | permission 6.6 | permission 6.5 | permission 6.2 | verified 6.8 | check 7.0 | check 7.0 |
| 12_nested | permission 4.7 | permission 4.7 | permission 4.7 | verified 8.0 | check 9.6 | check 8.2 |
| 13_lend_in_body | permission 4.8 | permission 4.8 | permission 4.8 | verified 8.1 | check 9.3 | check 7.7 |
| 14a_one_cell | permission 5.3 | permission 5.4 | permission 5.4 | verified 14.9 | check 16.1 | check 15.8 |
| 14b_two_cells | permission 54.9 | permission 54.8 | permission 54.6 | verified 37.9 | check 47.8 | check 41.1 |
| 14c_two_ranges | permission 14.1 | permission 13.9 | permission 14.0 | verified 13.8 | check 16.8 | check 14.0 |
| 14d_owns_range_written | permission 3.7 | permission 3.7 | permission 3.6 | verified 13.6 | check 14.0 | check 13.2 |
| 14e_owns_cell | permission 3.5 | permission 3.5 | permission 3.5 | verified 13.7 | check 15.1 | check 13.2 |
| 15a_two_slots | permission 3.5 | permission 3.5 | permission 3.5 | verified 9.1 | check 8.7 | check 9.3 |
| 15b_slot_twice | permission 3.6 | permission 3.5 | permission 3.5 | verified 8.8 | check 8.7 | check 8.6 |
| 16a_given_away | permission 3.2 | - | - | - | - | - |
| 16b_owned_read | permission 3.1 | permission 2.4 | permission 3.1 | verified 6.9 | check 4.7 | check 6.5 |

14b repeated (with keep): R 62.4, Wa 62.6, Wb 62.2

## Regression programs G (all `verified` on the base; `run/gbase`)

| program | seconds |
|---|---|
| g01_loop_then_keep | 7.3 |
| g02_return_in_loop | 7.7 |
| g03_break_in_loop | 7.8 |
| g04_two_ranges_return | 16.5 |
| g05_two_ranges_keep_after_field | 92.3 (again 83.9) |
| g06_array_members_return | 9.9 |
| g07_loop_in_other_branch | 5.4 |
| g08_nested_return_before_keep | 7.6 |
| g09_owned_written_before_keep | 5.3 |
| g10_cell_and_range_return | 10.7 |
| g11_guarded_return | 5.2 |
