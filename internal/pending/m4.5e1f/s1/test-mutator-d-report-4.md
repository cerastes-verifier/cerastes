# test-mutator-d, M4.5e1f s1: report 4 (Part D's Silicon set, item 3), 2026-12-27

No file of tests/, doc/ or the sources changed. Binaries: S/frozen/d2 (sha256 aa60942f...), S/frozen/a1 (35607687...),
unchanged since the 54 runs of report 3. All runs through memrun, at most 3 at a time, one `cerastes verify` each, the
test file taken from S/d2-wt (same code as W's; on a1 compared against the `expect:` lines of W's version).

- Set: the 40 tests of S/d2/v-d-negatives.txt, each mode of S/d2/v-d.txt: 80 (file, mode), 160 runs; 72 reused from
  report 3, 88 run 02:56Z to 02:59Z.
- d2: all 80 at the `expect:` lines of d2-wt's file (exit 1 with exactly those (category, line) pairs, or exit 0
  "verified").
- a1: all 80 at the `expect:` lines of W's file; F4, F5, F6 print two at each place there.
- c23 and c++20 print the same text on each binary.
- Times (s): sum a1 628, d2 616; max a1 36.4, d2 33.5. None over 1.5 x base + 10 s, so no reruns. Closest to the limit:
  matrix_depth3_alias_cell_matrix c++20, 4.0 / 7.1 (limit 16.0). The load differed between batches (8 to 32).
- Doc examples of V-D, d2 (10 file-modes; 6 are in the set, 4 extra runs): all at their `expect:` lines; matrix and
  aggregates_points verify, array_of_structs verifies, array_of_structs_alias_error `permission @ L25`,
  aggregates_points_alias `permission @ L31`.
- The three "not at a call line" programs v-d-negatives.log says to read (array_rows_param_depth3_spellings_wrong,
  matrix_decl_called_unstated, matrix_depth3_lent_kept_lifetime) are not in the set; each was among report 3's 54:
  c23, both binaries, the same text, at their `expect:` lines on d2. c++20 not run.
- check: python3 -I test-mutator-d/check4.py ("runs checked 164 at expectation 164 not 0"); outputs test-mutator-d/pr/.
