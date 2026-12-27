# The planning's spikes of M4.5e1f (2026-12-26)

Run from the planning session with the owner's word (question 1903), two Silicon runs at a time, on emitted Viper
edited by script. Base: S15's frozen base `9e83b3fe0d` (`main` plus the pin move's Commit 1 and S15's session 1)
and its base regeneration. Silicon: the pinned jar and Z3, the driver's flags (`tools/sil.sh`). Every file named
here is beside this one. `tools/errs.py` maps a Silicon error through `<file>.origin` and the base map to a C line.
The base copies (`*.base.vpr`) are not kept (their Silicon outputs are); the base maps are S15's and go with its
build. The spikes' tag text says "record 0080": the record is **0081** (0080 went to MA A2 while this was planned).

## 1. The least share at a call (`min/`, `tools/minform.py`)

The statement set in directly before the amount's binding, the first slot's `perm` replaced by its `lm__<n>`; the
locals declared in place (`var` lines in the middle of the body: the pinned Silicon takes them).

| Program | Base | With the least (c23 and c++20) |
|---|---|---|
| `range_call_reads_unequal_pin` | `permission @ L29`, 7.1 s | verified, 7.4 s |
| `range_call_reads_two_atoms_pin` | `permission @ L29`, 7.5 s | verified, 10.0 s and 8.9 s |
| `range_call_reads_two_atoms_local` | `permission @ L29`, 7.8 s | `lifetime @ L30` (the array's scope exit), 9.1 s |

- **One inhale or two** (`*.one.vpr`: bound and witness conjoined under one guard): the same verdicts, 8.1 s and 9.8 s.
- **Consistency** (`two_atoms_pin.smoke.vpr`): `assert false` after the last statement is reported.

## 2. Order D (`orderd/`, `tools/orderd.py`)

An owned range's marked rows moved before its shape row (unguarded atoms; the length-fact rows left in place).

| Program | Base: Silicon's errors (printed) | Order D |
|---|---|---|
| `range_call_fwd_one_more` | 2 (1) | 1 (1) |
| `range_struct_forward_one_more` | 3 (2: the plain text and "(the member `x` of every element)") | 1 (1: the member's text) |
| `array_rows_forward_past` | 3 (2) | 1 (1: "(every cell of every row)") |
| `ptr_spec_offset_struct_range_short_wrong` | 6 (L33 twice, L42 twice) | 2 (L33 once, L42 once) |
| `heldgroup_lend_strcpy_into_range_param_over` | 3 (2: "needs to own the range", "may be one object") | 1 (1: "needs to own the range") |
| `range_call_unconstrained` | 4 (1) | 1 (1) |
| `range_call_null_positive`, `_negative_count`, `_too_many`, `_null_zero` | 1 (1) | 1 (1), the same row |

Times within 0.8 s of the base in every pair.

## 3. A loop and a copy after a keeping call (`loop/`, `copy/`)

- `loop/loop_after_keep.c` (`keep_slot(&p[1])`, then a `while` over `p[0..n)`): today `permission` at the loop
  ("this loop begins without the permission to every element of `p[0..n)`"). With the two least statements before
  the entry rows, a snapshot `kr_p_p__0__0 := (n > 0) ? min(min(lm__0, lm__1), amt_0) : amt_0`, the row
  `assert none < kr_p_p__0__0`, and `kr_p_p__0__0` for `amt_0` in the entry rows, the two permission conjuncts and
  the back-edge rows: verified, 8.7 s. `assert false` in the body and after the loop: both reported.
- `copy/copy_after_keep.c` (`keep_slot(&s->a[1])`, then `struct B t = *s;`): today `permission` at the copy ("copies
  `s->a`, whose elements the function may not hold (a callee may have kept them)"). With `rd` from the least over
  `[0, 4)`: verified, 9.3 s. `assert false` after `copy_arr_int`: reported.

## 4. Question 394 (`q394/`)

`q394_pick.c` (a structure) and `q394_pick_int.c` (an `int`): `permission` at the function's closing brace,
"returns without owning `*p`, which its contract promises". `q394_nothing.c` (the callee takes nothing): verified.

## 5. Not tried

Ranges over structures, array-member leaves, rows and matrices with the least (T-S); a string buffer; a guarded
atom; the array parts of a `reads` site; read-only blocks; a heap array part in a loop; order D on a guarded atom;
the whole of V-D (about 720 programs); times on the long tier.
