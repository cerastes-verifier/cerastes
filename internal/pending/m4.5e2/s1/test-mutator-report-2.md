# test-mutator report 2 (Task 2: Part A's compiler cells and tests written ahead), M4.5e2 session 1, 2026-12-02, about 17:10 to 17:45 UTC
Base b9a35f5c; record 0065 read as the DRAFT in the worktree (items 2 to 5, 11, 26). **No new test was run through the verifier.** Nothing existing was changed (Flips A and Flips P are NOT applied: see the end).
Runs made: lane `work` only (6 jobs, capped table): the compiler cells (336 compiles, 26 s), one `--check-headers` over the 29 new files copied to build/s0/parta, and a native compile of the 13 positives (52 compiles, all rc=0). Not run: anything in another lane, anything on the Mac, `run_tests.py` over a new file.

## 1. The compiler cells (ran: clang-21 (`/usr/bin/clang-21`, libc++ not involved) and gcc-16 on the box, `-fsyntax-only`, C as `-std=c23`, C++ as `-std=c++20`, no flag / `-Wall` / `-Wall -Wextra`)
Files: build/m4.5e2/s0/cells/c*.c, the script build/m4.5e2/s0/run_cells.sh, the raw result build/m4.5e2/s0/cells.tsv (336 rows), the table below as build/m4.5e2/s0/cells-table.txt. `-` = no diagnostic; ERROR = the compiler refuses the file (every tier). A flag name is the `[-W...]` tag of the warning at that tier and above unless a later column shows another. Apple clang (the Mac) was not measured.

Summary by form (c = C, c++ = C++; "all" = the same at all three tiers):
| # | form | clang | GCC |
|---|---|---|---|
| c01 | `if (a + 1)` on a local array | silent, both modes | `-Waddress` at -Wall (and -Wextra), both modes |
| c04 | `a + 1 == NULL` on a local array | silent | `-Waddress` at -Wall, both modes |
| c05 | `p + 1 != NULL`, pointer parameter | silent | `-Waddress` at -Wall, both modes |
| c06 | `!(p + 1)`, pointer parameter | silent | `-Waddress` at -Wall, both modes |
| c07 | `p + 1 == p + 1` | silent | `-Wtautological-compare` at -Wall, both modes |
| c08 | `p < p` | `-Wtautological-compare` at all tiers, both modes | `-Wtautological-compare` at -Wall, both modes |
| c21 | `p == p` (control) | `-Wtautological-compare` all tiers | `-Wtautological-compare` at -Wall |
| c09 | `p - p` | silent | silent |
| c10, c11 | `&a[1] + 1`, `(a + 1) + 1` (assigned, compared with `&a[2]`) | silent | silent |
| c02 | `p < NULL` | C: `-Wcompare-distinct-pointer-types` at all tiers; **C++: ERROR** | C: `-Wcompare-distinct-pointer-types` at all tiers; **C++: ERROR** |
| c19, c20 | `p <= NULL`, `NULL < p` | same as c02 | same as c02 |
| c12, c13 | `p < 0`, `p > 0` | C: silent; **C++: ERROR** | C: only `-Wextra` (at -Wall -Wextra); **C++: ERROR** |
| c14 | `(p + i)->x`, two-leaf structure | silent | silent |
| c15 | `*(i + p)`, `char i` | silent | silent |
| c16 | `*(i + p)`, `bool i` | silent | silent |
| c23, c24 | `p + u`, `p - u`, `unsigned u` | silent | silent |
| c25 | `i - p` | ERROR (invalid operands), both modes | ERROR, both modes |
| c17 | `return a + 1;` from `int *f()`, local `a` | `-Wreturn-stack-address` all tiers, both modes | C: `-Wreturn-local-addr` all tiers; **C++: silent** |
| c18 | `return &a[0] + 1;` | `-Wreturn-stack-address` all tiers, both modes | C: `-Wreturn-local-addr`; **C++: silent** |
| c03 | `*p++ = *p` (parameter p) | **C only**: `-Wunsequenced` all tiers (C++17 sequences it) | `-Wsequence-point` at -Wall, **both modes** |
| c26 | `*q++ + *q` | `-Wunsequenced` all tiers, both modes | `-Wsequence-point` at -Wall, both modes |
| c28 | `p = p++` | C only: `-Wunsequenced` | `-Wsequence-point` at -Wall, both modes |
| c22, c27 | `p < q` (two parameters); `r = p++; r == p` | silent | silent |

What follows for the rejections (the orchestrator decides; "strictest compiler when they disagree" is the rule of record 0059 item 9 and 0020 item 4):
- `*p++ = *p` (and `a[i] = i++`'s precedent, tag `unsequenced_modification`): GCC warns at -Wall in both modes, clang in C: rejected in both modes. Part B.
- `p < NULL`, `p <= NULL`, `NULL < p`: warns in C by default in both compilers, an error in C++: rejected (record item 5), in C. In C++ the front end may refuse it first, so my pin is C only (c23).
- `a + 1` in a truth test or against `NULL` on a named array, `p + 1 != NULL`, `!(p + 1)`: GCC `-Waddress` at -Wall, clang silent: the strictest-compiler rule says reject, as `g == NULL` is (`array_address_null_test`). I registered ONE pin (the named array's truth test); `p + 1 != NULL` / `!(p + 1)` on a pointer parameter have no pin because no detector exists for them yet: **a question for you**, both fail closed if rejected and unsound-free either way (a null test of `p + 1` is a value test, not a memory access).
- `p + 1 == p + 1`: GCC at -Wall only, clang silent; `p < p`: both warn; I wrote no pin for either (cheap to add if you want them rejected; today `p == p` is accepted in the tree by an existing rule I did not read).
- `return a + 1;` / `return &a[0] + 1;`: clang both modes, GCC C only: reject as `return_local_address` in both modes (record 0065's trap 7; the existing rule is the strictest).
- `p < 0` / `p > 0`: C++ error; C silent (clang), GCC -Wextra: record item 5 rejects an ordering against a null constant, 0 included; no separate pin.
- `i + p` with `char` and `bool`: no compiler warns: accepted (record item 2). `p - p`, `(a + 1) + 1`, `&a[1] + 1`, `(p + i)->x`, `p + u`, `p - u`: silent everywhere: accepted.

## 2. Part A's tests: 29 files (cap 30): 13 positives in tests/memory/, 16 negatives in tests/memory/negative/
Every `expect:` row below was written into the file by a generator before any run (a copy at build/m4.5e2/s0/mk_parta.py.USED-DO-NOT-RERUN; each row's line is the line of the `// <- here` marker, checked by the generator; never run again). Each `error` program is one function per expected error; a function does not hold a second failing row. Twins: each negative's `twin:` is the positive whose program is the same with the right value; `--check-headers` over the 29 files accepted 14 headers (the 13 positives and `ptr_arith_global_past_eq_other.cpp`) and reported the other 15 only as DANGLING TWINS because the positives are not in the lane's tree (they all exist in the worktree: the twins resolve there). Native: the 13 positives compile clean under both compilers, both modes, `-Wall -Wextra -Werror -U__CERASTES__` (52 of 52, rc=0).

### Registered rows
Positives (each `// expect: verified`, `// expect: native-ok`, `// mode: c23, c++20`):
- ptr_arith_add_array.c
- ptr_arith_add_param.c
- ptr_arith_call_interior.c
- ptr_arith_deref_forms.c
- ptr_arith_diff.c
- ptr_arith_global.c
- ptr_arith_heap_one_past.c
- ptr_arith_member_address.c
- ptr_arith_null_param.c
- ptr_arith_operand_types.c
- ptr_arith_order.c
- ptr_arith_struct_elem.c
- ptr_arith_sub.c

Negatives (file | mode | registered rows | twin):
| file | mode | rows | twin |
|---|---|---|---|
| ptr_arith_add_after_free.c | c23, c++20 | error lifetime @ L17 | tests/memory/ptr_arith_heap_one_past.c |
| ptr_arith_add_bounds.c | c23, c++20 | error out-of-bounds @ L15; error out-of-bounds @ L24; error out-of-bounds @ L33 | tests/memory/ptr_arith_add_array.c |
| ptr_arith_add_null.c | c23, c++20 | error null-dereference @ L10 | tests/memory/ptr_arith_null_param.c |
| ptr_arith_add_param_past.c | c23, c++20 | error out-of-bounds @ L13 | tests/memory/ptr_arith_add_param.c |
| ptr_arith_deref_add_one_past.c | c23, c++20 | error out-of-bounds @ L12 | tests/memory/ptr_arith_deref_forms.c |
| ptr_arith_deref_one_past_pointer.c | c23, c++20 | error permission @ L13 | tests/memory/ptr_arith_deref_forms.c |
| ptr_arith_diff_distinct_params.c | c23, c++20 | error pointer-comparison @ L12 | tests/memory/ptr_arith_diff.c |
| ptr_arith_diff_two_objects.c | c23, c++20 | error pointer-comparison @ L12 | tests/memory/ptr_arith_diff.c |
| ptr_arith_global_add_past_end.c | c23, c++20 | error out-of-bounds @ L13 | tests/memory/ptr_arith_global.c |
| ptr_arith_global_past_eq_other.cpp | c++20 | error pointer-comparison @ L13 | tests/memory/global_unnamed_namespace.cpp |
| ptr_arith_member_past_eq_other.c | c23, c++20 | error pointer-comparison @ L17 | tests/memory/ptr_arith_member_address.c |
| ptr_arith_order_two_objects.c | c23, c++20 | error pointer-comparison @ L12 | tests/memory/ptr_arith_order.c |
| ptr_arith_reject_array_truth.c | c23, c++20 | rejected cerastes-array_address_null_test @ L11 | tests/memory/ptr_arith_add_array.c |
| ptr_arith_reject_order_null.c | c23 | rejected cerastes-unsupported_expression @ L11 | tests/memory/ptr_arith_order.c |
| ptr_arith_struct_elem_past_end.c | c23, c++20 | error out-of-bounds @ L17 | tests/memory/ptr_arith_struct_elem.c |
| ptr_arith_sub_before_start.c | c23, c++20 | error out-of-bounds @ L15; error out-of-bounds @ L25 | tests/memory/ptr_arith_sub.c |

### What each negative pins (reason, one per row)
- ptr_arith_add_bounds.c: L15 `a + i` with i == 4 on three elements (one past is 3: more than one past the end); L24 i == -1 (before the start); L33 `i + a` commuted with i == 4. Row: `out-of-bounds`, the bound row of a named array (no null or liveness row).
- ptr_arith_add_param_past.c L13: `p + i`, i == n + 1 under owns_range(p, n), n > 0: `out-of-bounds` (the shape gives off + n <= len only).
- ptr_arith_sub_before_start.c L15 `e - i` (signed), L25 `e - u` (unsigned), e == a + 1, operand 2: `out-of-bounds`; the unsigned one catches a negation implemented through Neg or a wrapped unsigned (trap 3).
- ptr_arith_add_null.c L10 `p + 1`, p may be null: `null-dereference` (the first row of a non-named base).
- ptr_arith_add_after_free.c L17 `p + 1` after `free(p)`: `lifetime` (the liveness row precedes the bound row).
- ptr_arith_diff_two_objects.c L12 `&a[1] - &b[1]`; ptr_arith_diff_distinct_params.c L12 `p - q` of two owned objects: `pointer-comparison`.
- ptr_arith_order_two_objects.c L12 `&a[0] < &b[0]`: `pointer-comparison`.
- ptr_arith_deref_add_one_past.c L12 `*(p + n)`: `out-of-bounds` (the place row of record 0059 item 4: `*(p ± i)` is `p[±i]`).
- ptr_arith_deref_one_past_pointer.c L13 `*q` with `q = p + n`: `permission` (a plain `*q` keeps its rows, owner 447; the cell at offset n is not held). Two-row interplay to check at the probe: the form `p + n` itself must pass its rows.
- ptr_arith_member_past_eq_other.c L17 `q == &s.y` with `q = &s.x + 1`: `pointer-comparison` at the comparison (Flips A: the program of the retired reject_struct_member_arith.c; the row is the existing `==` one-past rule, reached now that `&s.x + 1` is accepted).
- ptr_arith_global_past_eq_other.cpp (c++20 only, the original's mode) L13 `if (&g + 1 == &h)`: `pointer-comparison` (Flips A: the program of the retired global_address_arith_cpp.cpp).
- ptr_arith_global_add_past_end.c L13 `g + i`, i == 5 on four elements: `out-of-bounds` (the program of the retired row global_array_reject_expressions.c L37, bound loosened by one).
- ptr_arith_struct_elem_past_end.c L17 `(p + i)->x`, i == n: `out-of-bounds`.
- Two rejection pins, TENTATIVE TAGS (the cells decide the rejected set; the tags are my reading and the record names none): ptr_arith_reject_array_truth.c L11 `if (a + 1)` -> `rejected cerastes-array_address_null_test` (both modes: GCC -Waddress); ptr_arith_reject_order_null.c (c23 only) L11 `p < NULL` -> `rejected cerastes-unsupported_expression`. EDG's own front-end warnings (a `frontend-warning` row) may have to be added at the first run.

### Assumptions the first run may correct (written ahead from the draft; to be corrected only per question 160 or the probe)
1. A pointer parameter under `owns_range(p, n)` with `0 < n` (or a literal count) is non-null: the null row of `p + i` passes. Positives that rely on it: ptr_arith_add_param (n >= 3 or i < n implies n > 0), ptr_arith_sub round_trip, ptr_arith_diff param_span, ptr_arith_struct_elem, ptr_arith_deref_forms, ptr_arith_null_param (count 2). If the range atom does not give non-null, those positives need `p != NULL`.
2. Record 0065 item 2's value rows for `p + n` (one past the end) on a parameter need `offset_of(p) + n <= len(block_of(p))`, which the range atom's shape line states.
3. `p[n - 1]` and `p[i].x`, `p[i].y` in `ensures` over a range (0060, 0064) with a symbolic index; and `r == n` with `r` a `long` result.
4. `(int)(q - p)` in ptr_arith_member_address: the cast of a `long` to `int` of a value the encoder proves is 1 (offsets of two member addresses in one member block).
5. ptr_arith_global third: `owns(g)` as a requires/ensures atom on a `static` global array, the read `r == g[2]` (values are not known through `owns(g)`: the initial values hold only at `main`).
6. The twin `ptr_arith_heap_one_past.c`: `p + 1` on a one-int heap block is a form the bound row allows (offset 1 <= len 1), formed while the block is live, then freed.
7. Operand `bool b` in `a + b` and `char c` in `c + a` need no conversion row beyond the record's item 2 ("an enumeration or bool operand follows the subscript's rule"); C has `bool` as a keyword in c23.
8. A parameter `p` of a function with no contract (`ptr_arith_add_null.c`): the first failing row of `p + 1` is `null-dereference`, before `lifetime`.

## 3. Pending (not touched; for the orchestrator)
- Flips A (section 11), to be applied at the joined build, not before (deleting or editing them now would break the neutrality check `rejections.py --base` of the gate-closed snapshots): delete `tests/memory/negative/array_reject_pointer_arith.c`, `reject_struct_member_arith.c` and `global_address_arith_cpp.cpp` (their programs return as ptr_arith_member_past_eq_other.c, ptr_arith_global_past_eq_other.cpp, and for `p + i`, `p - q`, `p < q`, the positives ptr_arith_add_param.c, ptr_arith_diff.c, ptr_arith_order.c with their error twins); in `global_array_reject_expressions.c` L37 loses its `expect:` row and keeps its line with a comment (the program returns as ptr_arith_global.c with ptr_arith_global_add_past_end.c). I will apply them when you say so.
- Flips B: the two staging pins retire at Part B (my files reject_ptr_step_incdec.c, reject_ptr_step_compound.c).
- Flips P: not written (decided at checkpoint 1).
- Part B's tests (cap 26) not started; the cells above (c03, c26, c28) are its inputs.
- Files written (all untracked in the worktree): the 29 under tests/memory/ and tests/memory/negative/ named ptr_arith_*; scratch under build/m4.5e2/s0/ (cells/, cells.tsv, cells-table.txt, run_cells.sh, native_parta.sh, parta/, mk_parta.py.USED-DO-NOT-RERUN) and the lane's untracked build/s0/.
