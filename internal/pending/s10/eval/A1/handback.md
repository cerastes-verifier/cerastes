claude-mythos-5-2

# A1 (Pointers and lifetimes): hand-back of the security evaluator, S10 session 1

Frozen build `build/s10/frozen/eval/` (16b59a7724), both modes, through the bench with `S10_SHARE=A1 S10_RUNS=2`.
Kept: `internal/pending/s10/eval/A1/` (`ledger.md`, `state.md`, `findings/`, `programs/`). Scratch: `build/s10/eval/A1/out/`.

## Totals
36 hypotheses: **1 refuted** (a finding), 31 held, 1 known class, 1 held by a refusal I did not run (`realloc`), 2 not reached.
About 120 single programs (85 by hand, 36 generated vacuity probes) and 6 sweeps (42 + 35 + 20 + 12 + 20 + 84 variants), each in c23 and c++20. No lint refusal on a
verified program, no internal note, no tool failure; one "not measured" (a heavy sweep template, split and rerun).

## Finding
- **F-A1-01, unsound, W1** (`findings/F-A1-01.c`, `.claim.md`, `.cause.md`; twin `F-A1-01.twin.c`; second program
  `F-A1-01.global.c`). `a[ordered(&h)] = (free(p), 7);` where `ordered` requires `cerastes_live(h->p) && cerastes_live(h->e)`
  and orders the two pointers: verified in both modes, although C leaves the two operands of `=` unsequenced and C++17 runs
  the right one first. ASan (gcc 16 and Apple clang 21 at -O0, as C and as C++, and the contracts builds) reports
  `invalid-pointer-pair` inside the freed block at the callee's comparison. The twin that passes the pointers as arguments
  is `unsequenced`. Cause: a call's sequencing record has an `lv` atom only for a consuming block site
  (`src/vir/lower.cpp` 26733-26744); a callee's liveness share has none, and only the caller's use row of a pointer
  ARGUMENT (`ptr_use`, 8772-8786, at 26127) stands in for it, so a `live` of a loaded pointer (`h->p`, `*pp`) or of a global
  pointer meets no row (record 0028 item 13 promises one for liveness cells). Same class verified without a run that shows
  the other order (W3 only: the four compilers here evaluate arguments left to right): `programs/h36_live_loaded.c`,
  `h36_live_loaded_pp.c`, `h36_live_loaded_order.c`, `h36_live_loaded_kill.c`, `h35_struct_call_live_free.c`.

## Known class (one line each)
- `==`/`!=` in a contract of a function with a body is identity in the model (record 0037 item 12, annotations.adoc 215-230):
  `programs/h29_contract_identity.c` (refused for its member arithmetic; no verified program of mine), `h29_check_identity.c`
  (a `check` draws the row: `pointer-comparison`).

## Held, by group (programs in the ledger)
- Ended objects through every route tried: for-init, label and `case` declarations, compound literals in substatements and
  clauses, loop iterations, `do`/`for` conditions and steps, `do {} while (0)`, break/continue/goto/return out of nested
  blocks and switches, out parameters, struct results, array cells, members, statics, globals, parameters (H01-H04, H07,
  H09, H12, H14, H15, H17, H26, H27, H31, H34); 42 uses of a freed pointer's value (H16).
- Bounds: 74 out-of-bounds forms over arrays, rows, members, arrays of structures, pointer cells, a global pointer, a heap
  block, odd index types (H25); heap lengths against byte counts, 35 forms, and the wrapping product (H13, H18).
- Sequencing: guards against stores (H22), the two operands of `=` in C and C++ (H23), a read beside `free`/`kill` in a
  sibling operand (H24), initializer lists (H21), a struct value beside `free` (H05, H35).
- Comparisons: string literals of one spelling undecided both ways (H28), one-past equality in conditions (H33), the order
  of members against the run (H32). Leads: function-pointer calls (H06), `address_or_null` (H19: wrong message only).
- Vacuity: 11 rich right prefixes with a false `check` after them, in the callee and in `main` (H30).

## Fail closed and wrong message (details at the ledger's end)
c++20 refuses `<stdlib.h>` with `<stddef.h>`; constant multiples in `malloc` and heap arrays of structures refused; c++20
refuses members' orderings and reports C++17-ordered assignments; `*(*m + k)` forms refused; `a[u - 1]` reported as
`overflow`; `(c ? &s : NULL)->y` reported as `permission`, not `null-dereference` (wrong message).

## Not reached
- H08 as a sweep (one-past equality over rows, heap members, arrays of structures) and H11 (a pointer cell across iterations).
- Record 0041 items 7-9 and 12, record 0042's markers, record 0045 beyond sweeps 3 to 5, `const` conversions at depth 2,
  `--strict-init`/`--strict-owner`, `main(argc, argv)` and `ARGV_LIVE`, orderings in contracts beyond one program (H30 p06),
  item 1e's edge cases, walking pointers and `keeps` in loops, predicates. The lead on the two liveness disjuncts was read
  (it must be proved, and I found no way to prove it of a freed block) but not attacked with a program.

## What I did not check
- No witness for an unsequenced or dead-value use that no sanitizer sees: such "held" lines rest on the tool's report alone.
- F-A1-01's class was not searched beyond `live` through a struct member, a pointer to a pointer and a global: `cerastes_string`,
  zero-count ranges, predicates, function-pointer types' contracts are open. I did not check whether `tests/` holds the shape.
- I read about 1,500 of lower.cpp's 47,000 lines; the ranges are in `state.md`.

## Question
- Is the struct copy of a dead pointer member (a struct value whose leaf's object ended, copied and never used) meant to be a
  use (`struct_ptr_uses` says yes, C23 6.2.6.1p6 suggests it is none)? It decides whether `h35_struct_call_live_free.c`
  is a second wrong program or only a program of F-A1-01's class.
