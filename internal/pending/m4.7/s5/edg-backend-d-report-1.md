# edg-backend-d report 1 (M4.7 s5, Audit R S2 and N1)

S = `$W/build/m4.7/s5`, D = `S/edg-backend-d`. [R] = read or run this session, [I] = inferred.

## Outcome

Both fixes are in `src/backend/encode.cpp` (31+/11- against `refs/tmp/m4.7-s5-p1`), builds clean, format clean. No commit made. [R]
Diff (includes the layout-only format changes of `check.cpp` and `selftest_cases83.inc`): `D/w.diff`.

- **S2** cause: `init_cell_value` had no function-pointer branch (only `deep_array_initializer` calls it: an automatic array whose element structure has an array member). It now does what `init_element_value` does: constant through `fn_initial_constant`, expression through `value_as`. [R]
  The same omission also refused, with other texts, a variable as an element ("where this version takes none") and an array of structures with a `K *q[2]` member (`kk`, `kk0`: `unsupported_type`); both are accepted now. [R]
- **N1**: `reach_text` follows arrays ("a pointer to an array of 2 pointers to `int (int)` where a pointer to an array of 2 pointers to `pos_fn` is expected"). A callee with no source text gets no `c_text`: the row says "calls a function pointer, which may be null", and `e9`'s array read row "reads an element of the array member, whose index may be outside the array". [R]

## Readers of an initializer cell and what each does with a K [R: read, probes in D/p, D/pp]

| reader (callers) | K |
|---|---|
| `init_cell_value` (`deep_array_initializer`) | **was missing**, fixed |
| `array_element_value` (1-D array, matrix, array compound literal) | had it |
| `init_element_value` (struct local, array of structures of scalars, struct value and struct compound literal, nested, designated, short list) | had it |
| `read_array_element` (global and `static` arrays, matrices, leaves of struct arrays, `build_value_tree`) | had it |
| global/`static` structure leaves; global scalar; local scalar | had it |
| `scalar_literal_value` (`(unop){f}`, `&(unop){f}`) | no K branch, **not changed**, see below |
| `ghost_value`, `lemma_value` (`constant_initializer`) | not probed; a K value is refused by `refuse_ghost_fn_value` or by `constant_value` [I] |
| `local_const_value`, case values, `static_assert` | integer only [I] |

Refused by older rules for every element type, unchanged: matrix of structures (`m1`), struct-in-array-in-struct-array (`n2`), array compound literal of structures (`cl2`), a structure value as an array element's initializer (`sv`).

## For you (nothing blocks)

1. Scalar compound literals of K, unchanged by this work, all fail closed [R]: C `(unop){f}` verifies (folded; still a conversion site: `(pos_fn *){zero}` fails `function-type`, another K is refused). C `&(unop){inc}` is refused "`int (*)(int)` (a function pointer ... where this version takes none: specification functions, predicates and ghost code take none, M8)", while `&(int *){&x}` is accepted: the text names another form. C++ `(unop){f}` is refused "not a function's name or a null pointer" (old binary too). The record opens array compound literals only. Recommendation: build nothing; a "Not built" line if you want one.
2. Seen, not checked against an integer twin: a row for `a[1].t[0](1)` says "calls `t[0]`".

## Proof [R]

- Probes without Silicon, C23 and C++20: `u5k`, `n5k`, `n6k`, `n7k`, matrix member, nested, designated, short list, dynamic, folded `const` element, `K **` elements all encode; another K is refused at its line (`k3`, `k4`, `k5`, `c2`, `d14`).
- Silicon through memrun, one run at a time: `D/sil/all.c` (C23) and `all.cpp` (C++20), 7 s each. In both: exactly seven errors, each at its marked line (`null-dereference` hole L77, rest L82, folded null L92, `K **` null L97, temporary L108; `function-type` for the element that breaks K L86; wrong `check` L102). The nine `ok_*` functions verify, their `check`s of element values included.
- Viper: `regen_vpr.py -j 6` over all `fnptr_* struct_array_* array_* matrix_*` tests and doc examples (2664 files). 2336 against `S/p1/vpr`, the 328 newer ones against the frozen p1 binary. **Every `.vpr` is identical.** 29 files' `.map` differ (4 against p1/vpr, 25 among the newer), in one way only: "calls `the called pointer`" -> "calls a function pointer" (N1). No category, line or verdict changes.
- `format.sh --check`: 150 files conform (it changed `check.cpp` and `selftest_cases83.inc`, layout only; `encode.cpp` already conformed). Rebuilt after.

Not run: `run_tests.py`, the lint, the VIR self-test, `check.sh`. No pin of a test or a page added for S2 (not my files): `D/sil/all.c` is a ready program.
Processes: none of mine left (other agents' Silicon runs are live and were not touched).
