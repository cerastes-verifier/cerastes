# test-mutator (second instance), M4.5e1f session 1: report 1 (item 1, ended 2026-12-26 23:51Z)

## Done
- 53 Part A drafts into tests/ (list: S/test-mutator-b/moved.txt): 52 new files with `git add -N`; F3
  (tests/memory/negative/range_call_reads_two_atoms_local.c) replaced in place, header lines only.
  F1/F2: `rm` of negative/range_call_reads_unequal_pin.c and negative/range_call_reads_two_atoms_pin.c (not staged).
  The three struct_array_copy_* drafts stay in S/test-mutator/drafts/.
- Comments only: the five tests/viper-smoke/memory/s45_r_*.vpr headers (pin's path; line counts kept, no `// expect:` line touched).
- scripts/test_run_tests.py: not changed. I found no count pin in it that depends on the number of test files.
- `run_tests.py --check-headers`: 14347 of 14347 headers ok, 0 orphan goldens, 1 skipped (the allowed VeriFast directory).
- `test_run_tests.py RealTreeTests SkipAllowlistTests RealHelperHeaderTests ClassifyRealSiliconTests`: 13 tests OK.

## One rule slip
ClassifyRealSiliconTests runs Silicon (two JVM runs, one after the other, on viper-smoke/fail_kinds.vpr and
termination_kinds.vpr, about 8 s together): a verifier run in item 1, and not through memrun. I had not read the class
before naming it. Both ended; no process of mine is left.

## One draft changed before the move
memory/negative/range_least_branch_vacuity.c: `CERASTES_CHECK(n < 2)` -> `CERASTES_CHECK(c == 0)` (and its `Pins:` line).
`n < 2` is false on the `c == 0` path too, so the twin would still report `check @ L33` if the least statement cut the
keeping path only. `c == 0` is false on the keeping path alone. Same line, same `expect:`. Consequence for the base
(by reasoning, not run): `permission @ L32` only, where the draft reported `permission@L32,check@L33`.
Original: S/test-mutator-b/range_least_branch_vacuity.c.orig.

## Predictions
- Not yet run with the statement set in (predictions until item 2): the positives and the vacuity twins, except the T-S
  shapes' analogues. The 13 element-given-away twins were run with it set in (predecessor, gonecheck).
- No other draft's `expect:` line looks doubtful to me on reading (read in full or by their check and call lines:
  scalars, chars, string, guarded, element_array, reads_parts, two_keeps, branch, fnptr, loop_body, predicate,
  write_through, twice_write, the two "until session 2" pins, the 394 pair). Not read: offset, rows, matrix, struct,
  member_array (generated on the same pattern).
- Coverage limit: in each two-function vacuity twin only `borrowed`'s check is false; `owned`'s lend has only the
  smoke sweep and the self-tests against a cut path.
- Cosmetic: negative/range_least_chars_gone.c has an unused `int` `take` beside `take_char`; left (removing it moves L57).

## Not run
No run of the new or changed tests (item 2). No run_contracts. Not the whole test_run_tests.py.
