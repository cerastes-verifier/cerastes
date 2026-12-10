# test-mutator report 9: corrections after il-analyst report 3 (2026-12-10); nothing run

Outcome: (1) and (2) done by hand, reasons in each header (question 160); (3) nothing to do. No verifier or `run_tests.py` run. Checked [R]: all edited positives compile clean natively (clang-21, gcc-16, C23 and C++20, -Wall -Wextra -Werror -U__CERASTES__) and through cerastes-fe in both modes; `--check-headers` 8734 of 8734 ok. The Part A run will be report 10.

## (1) the six positives (applications in a `__wf` and a pure body's definition check are known only through their callee's `ensures`)
Gave `tbl` `CERASTES_ENSURES(r, r == cerastes_seq_of(int, 5, 6, 7))` and `same` `CERASTES_ENSURES(r, r == s)` (their whole value, not only the length: the files also compare `take(tbl(), 2)` with `of(int, 5, 6)` and `at(tbl(), 2)` with 7 in a pure body, which the length alone would not give) in `seq_typeof_{take,drop,at,nested}.c`, `seq_typeof_concat.c` (it passed already; same text for uniformity) and, for `tbl` only, `seq_in_function_contract.c`. A header line in each says why. Checked the rest of the positives by grep: no other positive applies `tbl()`/`same()` in a contract or pure body; `seq_in_check.c` and `seq_in_loop_invariant.c` (check and invariant positions unfold the real function) passed in the probe and are unchanged; `seq_of.c`'s `tbl` already had its `ensures`.
Twin: `negative/seq_at_in_contract.c` (`error out-of-bounds @ L16`, twin of seq_in_function_contract.c) got the same `ensures` on `tbl`, on the signature's line so that no line moves, so that its row fails because index 3 is read in a sequence of length 3 and not because `tbl`'s value is unknown in the `__wf` (expect line unchanged, L16 still the `requires`). `seq_at_in_check.c` and `seq_at_in_invariant.c` unchanged (their positions unfold).

## (2) the four `_of` twins
`seq_of_out_of_range.c`, `seq_of_unsigned_negative.c`, `seq_of_variable_element.c`, `seq_range_narrowing.c`: expect both `error conversion @ L<n>` and `error postcondition @ L<n>` at the return line; the caller's `use_*` function with the cascading `check` removed from the first three (`seq_range_narrowing.c` had none). The added expect line moved the code down by one, so the expects are L12, L12, L12 and L13 (new files, correction in the header).

## (3) `seq_len_as_count.c` and its twin: unchanged, as instructed.

## Open [I]
- `seq_typeof_*` bodies and contracts now rely on Silicon proving `take(tbl(), 2) == of(int, 5, 6)`-style equalities from `r == of(int, 5, 6, 7)` (sequence extensionality): if any fail at the run, it is a test mistake to correct by hand, not a finding.
- The 4 `_of` twins' second error depends on the implied-`ensures` row printing at the same line as the `conversion` (il-analyst's measurement: both at the return).
No process of mine is running.
