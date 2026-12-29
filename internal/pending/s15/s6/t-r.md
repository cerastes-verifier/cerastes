# S15 session 6, table T-R (il-analyst-L; lines of `647a0f9f3f`)

## Outcome
P section 3's Viper texts for automatic, static and member arrays and for ranges and element atoms HOLD in Silicon: every right text verifies, every wrong twin fails at its
own row, with one expected exception (`program_start` left at `write`, the silent site of section 3's "nets"). Three points of P do not hold as written (below); none is a
soundness change. The heap row (4) could not be run: the form does not exist today for ANY element type.

Texts: `S/hand-r/<name>.vpr` (+ `.out`), made by `build_all.py` (rules in `mk.py`) from `S/frozen/base`'s Viper of the program without `const`
(`S/il-analyst-L/probes/r<n>.c`); run by `vrun.sh`; rows by `collect.py`. Seconds are Silicon alone (4 verifiers, 2 runs at a time, loaded machine).

| row | text | result | s | failing row (method, what) |
|---|---|---|---|---|
| 1 global array (`owns(g)`, `reads(g)`) | r1 | verified | 23 | |
| | r1_w_store (callee writes `g[0].id`) | 1 error | 10 | `all`: the store row |
| | r1_w_mainstore (`main` writes `g[1].id`) | 1 error | 14 | `main`: the store row |
| | r1_w_retwrite (return row at `write`) | 1 error | 11 | `all`: the return's marked row |
| | r1_w_reqwrite (`requires` at `write`) | 1 error | 9 | `main`: the call's precondition |
| | r1_vac | 3 `false` | 18 | each method |
| | r1_w_psWrite_mainstore (`program_start` at `write`) | **verified** | 10 | none: the silent site, the lint's |
| 2 member array, local + `owns(*p)` | r2 | verified | 10 | |
| | r2_w_short (`fz_carr(.., 1)`), r2_w_nofreeze | 1 error each | 21, 16 | `main`: exit row `perm(..) == write / 2` |
| | r2_w_store_callee, r2_w_store_main | 1 error each | 19, 21 | the store row |
| | r2_w_reqwrite, r2_w_retwrite | 1 error each | 11, 16 | the call's precondition; the return row |
| | r2_vac | 2 `false` | 9 | |
| 3 `owns_range`/`reads_range` at call, return, loop; element atom `owns(p[1])` | r3 | verified | 25 | |
| | r3_w_store_range, r3_w_store_elem | 1 error each | 17, 21 | the store row |
| | r3_w_ret_range, r3_w_ret_elem | 1 error each | 20, 21 | the return's marked row |
| | r3_w_req_range | 1 error | 13 | the call's precondition |
| | r3_w_loop_inv (loop places at `write`) | 1 error | 20 | loop invariant on entry |
| | r3_w_short | 1 error | 28 | `main`: exit row |
| | r3_vac | 5 `false` | 22 | |
| | r3_loopkept (range place keeps `p[0].id`, read after the loop) | verified | 17 | |
| | r3_loop_nokept (today's rows) | 1 error | 17 | the assert of the kept value |
| 4 heap view in C | none | **not run** | | refused without `const` (below) |
| 5 loop over a local array, `a[i].count = i`, then `a[2].id` | r5 (kept row in `plain`, none in `lent`) | 1 error | 11 | `lent`'s check, as wanted (value forgotten) |
| | r5_no_kept | 2 errors | 9 | both checks: today's rows forget `id` |
| | r5_w_lentkept (kept row although the call takes the half) | 1 error | 10 | loop invariant not preserved (fail closed) |
| | r5_w_bodystore (body writes `a[1].id`) | 2 errors | 9 | the store row; `lent`'s check |
| | r5_vac | 4 | 9 | `false` in each method, `lent`'s check |
| 6 two `owns_range` over a type whose every leaf is `const` | r6 | 1 error | 12 | `same`: `two(x, x)`, the existing overlap row (`permission`, "which may be one object, once to own it") |
| | (callee `two` and `main`'s `two(x, y)` verify); r6_vac | 3 | 11 | |
| 7 two arrays in one function | r7 / r7_vac | verified / 2 `false` | 10 / 9 | the base without `const`: 15 s (noise of a loaded machine) |

Not tried: `reads_range` in a loop (its text does not change), the heap (no form), an element atom over a global (no form), a member array in a `static` object
(its `program_start` rows are row 1's amounts per element leaf). No hand text exists for the range place of a loop whose call takes the half (row 5 shows it for the array place).

## Where P section 3 (and section 2) does not hold as written
1. **The heap forms do not exist today for any element type**, so "In C a view of several ... from `malloc`, `calloc`, `realloc`, with `owns_block(p, n)` and `free`" and
   "a member of a structure ... in C a heap block" have nothing to open. On the base, without any `const`: `calloc(n, sizeof(struct item))` / `malloc(n * sizeof(..))`: "a counted
   allocation of structures (M8, decision 0065 items 1 and 20)" (`encode.cpp` 50320; the const net at 50519 is behind it: dead code for structures); `malloc(2 * sizeof(..))`: "a
   constant allocation size other than `sizeof(T)`"; `malloc`/`free`/`owns_block` of a structure with a member array of structures: M8, decision 0064 item 15 (question 348).
   Probes `probes/{h1,h2,h3,r4}.c`. So `const_mem_reject_array_heap.c` cannot flip (its refusal is the constant-size one): five flips in Commit 10, not six. Section 3 should
   drop "The heap (C)" (keep: in C++ and in C these stay refused as for every element) and the heap cases of the twins and audits.
2. **An element atom (or range atom) over a global array is refused for every element type** (M8, decision 0065 items 1 and 7). Over a global only the whole-array `owns(g)` and
   `reads(g)` exist; element atoms and ranges are over pointer parameters. A wording change in "Which arrays".
3. **Loops: the kept-value row of a `const` leaf is a NEW row**, not today's: today a write of `a[i].count` (field `v_int`) marks every place of the field reached, so no value of
   `id` is kept (r5_no_kept, r3_loop_nokept). With the row (`forall k .. id == old[lh](id)`) it verifies, and with a call that takes the half and does not restate it the row must be
   left out (with it: the invariant is not preserved). Section 3's text holds; `ArrayPlace` and `RangePlace` need an `unsaid` of their own (and `RangePlace` the flag).
No row of the texts needed a `p != q` fact for the all-`const` pair (1556 holds: nothing is stated, the overlap row does the work).

## Sites of the lowering that P section 1 does not name (or names only by a line that hides the condition)
The one trap (il-analyst-V's interface notes, confirmed in the code): a member array of structures is one `ArrLeaf` whose `is_const` is the OUTER flag only. Every place below
that reads `al.is_const` alone needs `al.is_const || <element leaf>.is_const` per element leaf (or `has_const_leaf(al.element)` for a skip test).
1. `freeze_rows` 6635 and 6653: the SKIP tests under `members_only` (silent if missed: no freeze). 6653 is the freeze statement itself.
2. `scope_exit` 7183-7187 (`held {local_share(&x, al.is_const)}`); `array_scope_exit` per element leaf.
3. `program_start_method` 2517 (`given {owns_share(al.is_const)}`, a global structure's member array): silent if missed.
4. `atom` 15641 (`part_amount`); `call_atoms` synth part 22697/23143 (`y.is_const = al.is_const`) and 24142; `atom_returns` 29756; `range_places` 31972 (`rp.amount`).
5. The loop: `ha.unsaid = al.is_const && ...` (33121); value rows 36036/36080 need the new exception (point 3 above). `HeapArr` already honours `unsaid` (36136).
6. `unsaid_const_fields` 13813: `if (!l.is_const) continue` skips a member array of structures too, not only range atoms, element atoms and global arrays.
No site found that needs a change in the trusted allocations, in `loop_range_least`/`least_statement`, or in the struct copy (a copy of a structure with such a member is
element by element, probe `c1.c`).

## Proposed `cerastes:const-leaves` heads (for the lint-owner; lowering follows this)
The word of an element type `E` with a `const` leaf is unchanged: `struct_0_item=0:int` (`<E>=<path>:<suffix>`, only `E`'s `const` leaves).
It stands on these heads, first of the line's words, one word per type, and nowhere new otherwise:
1. `method fz_carr_struct_0_item(r: Ref, n: Int) // cerastes:const-leaves struct_0_item=0:int` (the name is `fz_carr_` + the type's suffix).
2. `method program_start() // cerastes:const-leaves struct_0_item=0:int cerastes:struct-types GB_g__0=struct_0_item` for a global or `static` array of `E` that is not `const`.
   (Probed: `program_start` of a global array already carries the witness `GB_g__0=struct_0_item`, so today's rule puts the word there once the program is accepted.)
(Superseded: the outer type's word lists the element leaves through the member, record 0078 item 10 "The nets".) 3. Every head that has a witness of a structure `S` with a member array (at any member depth) of elements `E`: `alloc_<S>`, `program_start`, methods and `__wf`.
   Example: `method alloc_struct_1_shelf() returns (r: Ref) // cerastes:const-leaves struct_0_item=0:int`. `S`'s own word stands beside it only if `S` has `const` leaves of its own
   (the member array of `E` is not one of them).
The lint's `required` set therefore is: the witness types of the head, `alloc_<type>`'s type, `fz_carr_<type>`'s type, and the element types (with `const` leaves) of the member
arrays of those types. `fz_sarr_<E>` and `alloc_arr_<E>` keep their heads.
Text with a `const` leaf's half and none of these heads in the file: none found (local array: `fz_carr_<E>`; C's array without initializer: the same; global: `program_start`;
pointer parameter: the callee's witness; a caller of such a callee has the array or a witness itself; member array: the outer structure's witness, `alloc_<S>` or `program_start`).
The case to watch: a range or element atom's caller whose array is `const` as a whole keeps `fz_sarr_<E>` and no new text (today's).
