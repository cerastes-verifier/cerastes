# test-mutator-d report 4 (M4.7 session 2): tests for audit round 2, written before x3

## Outcome
[R] Written from the rule, no test run on a new build. 22 new files in `tests/memory/`, one removed (our own
`negative/static_local_ext_get_put_consumed.c`). 344 gcc/clang compiles 0 failures; headers 11374 of 11374;
cross-file problems 0; every positive has an `error` twin. Front end only, no Silicon (frozen x2 with the
`silicon_timeout` hook): no warning in any new or changed file, and the four new `rejected` pins already give their
lines. Hashes `test-mutator-d/prerun-x3.sha256`. Waiting for x3.

## 1. (C) for the other outputs (`static_local_ext_*`)
- `other_outputs_not_handed_out.c` (+ `_checked`): `reads` and `live` results of a member's type, `owns(*r->b)` and a
  struct result's `owns(*r.p)` beside a `static` nobody hands out: verified. The positive also holds il-analyst-d's
  dropped pair row on three loaded shapes.
- `rejected` (`unsupported_declaration` at the `static`), each twin that positive: `reject_reads_part` (a05b),
  `reject_live_part` (b12), `reject_member_load` (a04), `reject_struct_result` (e21).
- Leaf covers: `leaf_kinds.c` (enumeration, `bool`, typedef, pointer leaf: verified) + `_checked` (four `error check`
  rows, one a function).

## 2. The consuming call (each positive `verified`, each twin `error permission`)
| Positive | Twin |
|---|---|
| `consume_param` (r6e) | `_twice` (second delete) |
| `consume_ctor_dtor` (r6a) | `_use` (write after) |
| `get_put_consumed` | `_use` (write after) |
| `consume_two_locals` (one `static` of the given type) | `_promised` (`ensures` promises it back; closing brace) |
| `consume_loop` | `_twice` |

**Rule change of our own pin:** `static_local_ext_get_put_consumed` was `error permission` (a false alarm, M4.8) and is
`verified`. Record 0076 Consequences still names `p = get(); put(p);` as a limit (M4.8): that sentence goes with the fix.

## 3. The address of an element and of an array
No pin existed for either. New: `address_arg_element` (`&arr[2]`), `address_arg_member_element` (`&st.arr[1]`),
`address_arg_array` (`fill(arr, 4)`), each `error permission` at the call; twin `address_arg_array_internal.c`
(verified, all three calls).

## The x3 run, as I will make it
All `static_local_ext_*` and `fnptr_ext_*` (both directories), which hold every file I corrected, `-v -j 2`, time per
file: `timed.py <x3 tree> -v -j 2 <files>`.
