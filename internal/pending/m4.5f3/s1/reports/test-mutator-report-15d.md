# test-mutator report 15d: the length's upper bound, exactly (frozen/a4, 2026-12-10)

Outcome: **the program CAN be stated; the twin kills an off-by-one at the bound (weakened by one, Silicon VERIFIES). The reasons of report 15c for "no twin" are withdrawn.** build/cerastes = frozen/a4 (sha256 9b41de3d0922c6ef). Both new tests ran alone once: 12 passed, 0 failed (c23 and c++20, plus native-ok clang and GCC for the positive), no correction. `--check-headers` 8784 of 8784 ok.

## Two corrections to the suggested form [R]
1. `requires(cerastes_seq_len(s) == (__typeof__(sizeof 0))-1)` is refused: `error: conversion: the value may not fit in unsigned long (a conversion must be exact)` at the requires line, both modes: the cast of `-1` to an unsigned type is a conversion the project does not allow (integer semantics are real integers, no wrapping). `SIZE_MAX` from `<stdint.h>` (an exact constant, 18446744073709551615) is accepted.
2. A `use_` function cannot take the sequence (`cerastes-sequence`: "a ghost sequence where only a `pure` function's parameter or result stands one") and no program can construct a sequence of length SIZE_MAX to pass, so there is no use function: the pure function's own `__wf` method is verified anyway (as seq_at_negative.c and the other twins without a use).

## The tests (both modes) [R]
- `tests/annotations/seq_len_size_max.c` (`verified`, `native-ok`): `at_max(s)`, `requires(len(s) == SIZE_MAX)`, `ensures(r, r == SIZE_MAX)`, returns `cerastes_seq_len(s)`: verifies, the row "fits size_t" holds at the boundary.
- `tests/annotations/negative/seq_len_one_past_size_max.c` (`error conversion @ L13`, twin: the positive): same `requires`, returns `cerastes_seq_len(cerastes_seq_concat(s, cerastes_seq_of(int, 1)))` = SIZE_MAX + 1: the driver says "the length of the sequence may not fit in `unsigned long`", at the return line, in both modes.

## The weakening [R, Silicon]
Kept Viper `build/vpr/tests/annotations/negative/seq_len_one_past_size_max.c.c23.vpr` line 58: `... ==> !((sq_len(sq_cat(s, sq_one(1))) < 0) || (18446744073709551615 < sq_len(sq_cat(s, sq_one(1)))))`; weakened by one (`18446744073709551616 < ...`) in `mut/manual/w_len-upper-exact_seq_len_one_past_size_max.vpr`. Silicon [R]: base: `Silicon found 1 error` (`Assert might fail` at that row); weakened: **`Silicon finished verification successfully`**. The twin therefore sits exactly one past the bound: a comparison weakened by one there is caught. (Two Silicon runs; no process left. Rewrite of the report-15c remark: the upper bound of the length IS pinned by an exact twin.)
