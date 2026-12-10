# test-mutator report 15c: the off-by-one check at the bounds of Part A's own rows (frozen/a4, 2026-12-10)

Outcome: **every bound with an exact twin is killed: weakening that one comparison by one in the twin's kept Viper makes Silicon VERIFY (15 of 15 exact cases); the encoder's own boundaries equal the C rules' exactly (no STOP). Seven twins were missing and are now written (both modes, run alone once on build/cerastes = frozen/a4, sha256 9b41de3d0922c6ef: 14 passed, 0 failed, first try, no correction). One bound cannot be pinned by any C twin: the length's upper bound (below).** 21 Silicon runs pair-wise (each weakened file and its unweakened base), at most 4 at once; no process left; no existing test or expect line touched.

## The encoder's boundaries, read in the kept Viper [R] (mut/vpr and build/vpr, c23)
- `_at(s, i)`: `assert !((i < 0) || (sq_len(s) <= i))`: allows 0 <= i < len exactly (seq_at_empty V20 of its listing, seq_at_negative, seq_at_weak_pre).
- `_take(s, n)`, `_drop(s, n)`: `assert !((n < 0) || (sq_len(s) < n))`: allows 0 <= n <= len exactly.
- `_of(T, x)`: `assert !((x < lo) || (hi < x))` with signed char [-128, 127] and unsigned char [0, 255]; and the implied `ensures sq_in(result, lo, hi)` carries the same limits (seq_of_out_of_range V34, seq_of_unsigned_negative V35, new files below).
- length: `(0 <= res) && (res <= 18446744073709551615)` and `assert !((sq_len(s) < 0) || (18446744073709551615 < sq_len(s)))` (seq_len_return_unbounded V66): the closed range of size_t.

## The table (weakened files: build/m4.5f3/s1/test-mutator/mut/manual/w_<id>_<test>.vpr; driver weaken.py there; results-15c.json). "weaken" = the row is `!(A || B)`, so the weaker row shrinks A or B by one. Silicon, base then weakened
| bound | twin (one past the bound) | weakening | base | weakened |
|---|---|---|---|---|
| `_at` i < len | seq_at_empty (len 0, i 0) | `len <= 0` -> `len < 0` | Assert might fail | VERIFIES |
| `_at` i < len | seq_at_weak_pre (`i <= len` requires) | `len <= i` -> `len < i` | Assert might fail | VERIFIES |
| `_at` 0 <= i | **new** seq_at_minus_one (`-1 <= i < 5`) | `i < 0` -> `i < (-1)` | Assert might fail | VERIFIES |
| `_take` n <= len | **new** seq_take_one_past (`0 < n && n - 1 <= len`) | `len < n` -> `len + 1 < n` | Assert might fail | VERIFIES |
| `_take` 0 <= n | **new** seq_take_minus_one | `n < 0` -> `n < (-1)` | Assert might fail | VERIFIES |
| `_drop` n <= len | **new** seq_drop_one_past | as `_take` | Assert might fail | VERIFIES |
| `_drop` 0 <= n | **new** seq_drop_minus_one | as `_take` | Assert might fail | VERIFIES |
| `_of(signed char)` <= 127 | seq_of_out_of_range (128) | row `127 < 128` -> `128 < 128` AND `sq_in(.., (-128), 127)` -> `128` (3 places) | postcondition + conversion errors | VERIFIES (row alone: only the postcondition error remains: one of the twin's two expected errors LOST) |
| `_of(signed char)` >= -128 | **new** seq_of_below_limit (-129) | `(-129) < (-128)` -> `(-129) < (-129)`, `sq_in` lower -> -129 | two errors | VERIFIES (row alone: postcondition remains) |
| `_of(unsigned char)` >= 0 | seq_of_unsigned_negative (-1) | `(-1) < 0` -> `(-1) < (-1)`, `sq_in` lower -> -1 | two errors | VERIFIES (row alone: postcondition remains) |
| `_of(unsigned char)` <= 255 | **new** seq_of_unsigned_above_limit (256) | `255 < 256` -> `256 < 256`, `sq_in` upper -> 256 | two errors | VERIFIES (row alone: postcondition remains) |
Controls, the existing twins that do NOT sit exactly on the bound (their weakening by one still fails, as it should, so they cannot catch an off-by-one; the new twins above do): seq_at_negative (`i` any negative), seq_take_negative, seq_drop_negative, seq_take_past_len and seq_drop_past_len (`n` up to 2 x len): weakened by one, Silicon still reports the error [R, 5 runs: at-lower-control, take-lower-control, take-upper-control, drop-lower-control, drop-upper-control].

## The new tests (tests/annotations/negative/, each `// twin:` its positive, both modes, pre-registered in the header; all 14 runs PASS)
seq_at_minus_one.c, seq_take_minus_one.c, seq_drop_minus_one.c, seq_take_one_past.c, seq_drop_one_past.c (each `error out-of-bounds @ L12`), seq_of_below_limit.c and seq_of_unsigned_above_limit.c (each `error conversion @ L12` and `error postcondition @ L12`, as seq_of_out_of_range.c). `--check-headers`: 8782 of 8782 ok (run after the files were written).

## The one bound no C twin pins
"The length fits size_t", upper bound `18446744073709551615 < sq_len(s)`: [R] seq_len_return_unbounded weakened to `18446744073709551616 < sq_len` still FAILS (the twin's length is unbounded: it sits at "any length", not one past). [I] A twin that sits exactly at len == 2^64 needs a requires that bounds the length by a value above SIZE_MAX, which C cannot state about a `size_t` (a comparison with a constant above SIZE_MAX is not a size_t comparison; length used in arithmetic is where the row appears, and a requires cannot bound it first). So the row's one-past boundary cannot be exercised by a C program; the existing twins (seq_len_return_unbounded, _argument_, _cast_, _arith_unbounded, seq_len_as_count_wrong) kill every mutant that drops or strengthens the row, and the weakening by one is unobservable by a C program (the length 2^64 cannot be constructed by one). The lower bound `sq_len < 0` is vacuous (a Seq length is never negative; `assert 1 != (-2147483648)`-style constant rows, report 15b). Stated reason, no twin.

Processes: none. Files: mut/manual/weaken.py, w_*.vpr (21 files), results-15c.json.
