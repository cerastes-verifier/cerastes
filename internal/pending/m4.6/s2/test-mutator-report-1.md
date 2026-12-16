# test-mutator report 1 (M4.6 session 2, Part A): files written, NO run yet

Outcome: 74 files written in the working tree (not committed); no verifier or test run made; waiting for your message naming `build/m4.6/s2/frozen/a/`. [R]
Checks made without a verifier: `python3 scripts/run_tests.py --check-headers` -> 9459 of 9459 headers ok (0 orphan golden, 1 skipped); every `expect: error/rejected ... @ L<n>` equals its `// <- here` marker line (script check, 0 bad); all 23 positives compile clean with gcc 15.2 and clang 23, C23 and C++20, `-Wall -Wextra -Werror -U__CERASTES__` (the harness's flags; two files needed `(void)` uses and were fixed). Processes: none.

## Counts (list: 54; additions: yours + the coordinator's)
- 23 positives in `tests/memory/` (list's 20, plus `char_forall_copy_loop.c` (F1 invariant), `char_forall_copy_check.c` (F1 check), `char_strinit_high_byte.c` ("\xff")).
- 34 twins in `tests/memory/negative/` (list's 29, plus `char_forall_copy_loop_wrong_byte.c`, `char_forall_copy_check_differs.c`, `char_strinit_high_byte_other_reading.c`, and two the list lacked: `char_forall_fill_wrong_value.c` (P14) and `char_array_member_wrong_post.c` (P04)).
- 17 pins in `tests/memory/negative/` (`rejected`): the list's 5 (`char_reject_subscript_char_array.c`, `char_reject_subscript_char_loop.c`, `char_reject_wide_init.c`, `char_reject_utf16_init.c`, `char_reject_utf8_init.cpp`), `char_reject_utf32_init.c`, `char_reject_too_long_init.c` (C only, tag `excess_characters_in_literal_ignored`), `char_reject_u8_c23_init.c` (C23 only, M8), `char_reject_raw_init.cpp` (C++20, M8: your message), four F1 pins (`char_reject_forall_later_cast_sign.c` [char read under `(unsigned char)`: C's signed-to-unsigned same-width conversion, mod 256], `..._narrowing.c` [short read under `(signed char)`], `..._minus.c` [unary minus of a signed char read], `..._check.c` [the sign-changing cast in a check]), the four audit pins (`char_reject_global_string_pointer.c`, `char_reject_malloc_const_cast.c`, `char_reject_compound_literal_string.c` (C only), `char_reject_func_value.c`).
- Total 74 (= 54 + 20). Generator: `build/m4.6/s2/test-mutator/gen_*.py` (list of written files: `written.txt`; positives: `positives.txt`).

## Deviations from the pre-registered list (each a decision of mine; tell me if you want it otherwise)
1. N15 (`char_loop_read_no_bound.c`): the list's cause (drop `0 <= i`) also opens the measure `n - i` to overflow (a second error), so the twin drops `hits <= i` (overflow at `hits++`, one error). P11 now has `0 <= hits && hits <= i` and `ensures 0 <= r` (not `r <= n`), so each dropped conjunct is the only fault. N16 replaces `hits <= i` by `hits == i`.
2. N20: the list's `n + 1` count would be a contract overflow, not a postcondition. P13's callee now returns `a[n - 1] - b[n - 1]`; the twin weakens the requires to `forall(..., n - 1)` (postcondition at the return).
3. N26: a constant measure `CERASTES_DECREASES(n)` (termination at the clause), not a loop to `i <= n` (which would add an out-of-bounds error).
4. N23 is `second_X` (`reads_range(p, n + 1)` under `n <= 100`) in P16, twin drops `n <= 100` (overflow at the requires line).
5. N22 follows `tests/annotations/negative/seq_range_wrong_len.c` (the function forgets the last element), not `n + 1` (overflow in the ensures).
6. Static-local positives (P03, P20) cannot prove a non-main function's entry value (record 0063, 0041 item 12): P03 guards what it reads, P20 checks the literal's bytes in `main` and the size in a function; N04 is accordingly "the entry value is unknown".
7. Globals: P02/P19 check values in `main`; functions take explicit `cerastes_reads/owns(g)` atoms.

## Expectations I am least sure of (first-run corrections, each with its reason in the header, to be listed in report 2)
- Tags of the rejected pins: `cerastes-unsupported_declaration` for wide/UTF forms (from `string_array_elems`, `encode.cpp` ~3649: [R]), `cerastes-unsupported_expression` for the four audit pins ([I]: guessed from nearby sites; `(char[]){"abc"}` may differ), `cerastes-unsupported_annotation` for the F1 pins ([R]: the existing pins), `excess_characters_in_literal_ignored` for the too-long pin ([I]: EDG's `ec_excess_characters_in_literal_ignored`, needs the driver's `--diag_error=1828`). wchar_t/char16_t may be `unsupported_type` in C++ (then I split the file by mode).
- Range reads/writes past the end expect both `out-of-bounds` and `permission` at the line (as `range_index_bound_high.c`, `range_loop_fill_high.c`); local/global arrays only `out-of-bounds`.
- N25 (`p[i - 1]`, unsigned underflow): expect only `overflow`; if the path goes on, `out-of-bounds` may join it.
- `CERASTES_CHECK('\xff' == -1)` and `char a[1] = {'\xff'}` (P06) rely on EDG folding the constant to -1 (C23 int constant, C++ char): a finding if not.

## Open points
- `tests/memory/negative/array_reject_string_array.c` (F2): not deleted yet; to be removed with `rm` after the first run shows `char_strinit_local.c` verifying (it covers its form `char s[] = "abc"` in a local).
- Asked nothing of the orchestrator. After your go: P18, P01, P09, P16 first, then the rest (`-j 5`), then `--check-headers` and `viper_mutate.py` on the new must-fail tests in a private `--vpr-dir`.
