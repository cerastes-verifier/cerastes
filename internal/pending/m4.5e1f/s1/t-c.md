# T-C: the copy forms with a first-slot `rd` (il-analyst, 2026-12-26)

Frozen base `S/frozen/base/cerastes`; edit `S/test-mutator/minform.py --copy` (the least statement before `rd`'s
binding, over `[0, N)` of the bound source slot); runs through `S/test-mutator/sil.sh` (memrun), one at a time.
Files and outputs: `S/il-analyst/tc/` (`<f>.c`, `<f>.{base,inhale,witness,smoke}.vpr`, `.out`, `.time`; `results.txt`).

## Which forms exist

`array_copy_stmt` (lower.cpp 8366) is reached only for a whole-structure copy's **array member whose elements are
cells** (encode.cpp 44510-44520: `lf.array && !lf.aggregate_element`; `aggregate_element` = an element that is a
structure or an array, vir.cpp 109-113). One form, one `rd` per array member, `copy_arr_<t>` for `t` in `int`, `schar`,
`bool`, `ptr_int`, ... (seen). **Arrays of structures and matrix members have no `rd`:** they are copied by per-cell
leaf stores (reads need `perm > none` only; `copy_structs.vpr` has no `copy_arr_`). So T-C's "arrays of structures,
rows" are no shape. A named-object self copy (`t = t`) makes no call.

## Spikes (all by T-S's first row: built)

| File | What | base | edited | smoke | witness |
|---|---|---|---|---|---|
| `copy_int` | `int a[4]`, source `*s` through a pointer (guarded `d != s`) | `permission` at the copy (1 error) | verified, 12.5 s (base 8.4 s) | reported (1 of 1) | verified |
| `copy_kinds` | `char c[3]`, `int *p[2]`, `_Bool b[2]`, one kept each, 3 methods | 3 errors, one at each kept member's copy | verified, 15.4 s (18.5 s) | reported (3 of 3) | verified |
| `copy_forms` | `*d = *s` (pointer to pointer), a nested structure's member, a global source, a self copy that verifies | 3 errors at the 3 kept copies | verified, 12.0 s (10.1 s) | reported (4 of 4) | verified |

Smoke probe: `assert !(N > 0)` after the last statement of each method (it reports unless an earlier statement of the
path cut it). Witness: `lm`/`lw` assigned from the written-out terms, then the two asserts.

**Outcome: the form is built** (T-S row 1): `array_copy_stmt` writes one least statement per field (`v_<sfx>`,
`d_<sfx>`) over `[0, N)` of `block_of(src)`, directly before `rd`'s binding; `rd`'s two terms become `lm`. The
statements' count is the literal `N`, the base the `src_name` local, no offset. Part C's extra lines: the lint's view
puts back `perm(B.f)` with `B` the bound slot itself.
