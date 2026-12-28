# test-mutator-b report 2 (S15 session 5): Part M's tests, steps 3 to 5

`$B` = `$S/test-mutator-b`.  [R] = read in output of this session, [I] = inferred.

## Result [R]
- **Counting run on m3** (`$B/count.log`, 1079 s, 4 at a time): all 41 `const_mem_*.c`, the then 149 `negative/const_mem_*`, `struct_array_reject_members.c`, `const_arr_reject_element_leaves.c`, `fnptr_node_reject_const.cpp`, the three `const_member*` page examples, each mode: **504 passed, 0 failed**; native-ok clang 77, GCC 77.
- **m4** (`$B/m4.log`, 123 s): the 41 files with a contract without a body or a contract type, and the five new truth-clause pins: **99 passed, 0 failed** (clang 11, GCC 11).
- All 350 (file, mode) pairs also give the expected front-end/encoder outcome on frozen m4 through the no-Silicon hook (`$B/probe.py`). `--check-headers tests/memory`: 10143 of 10143.
- Now in the tree: 41 positives, 154 negatives `const_mem_*`.
- **No wrong program verified.** One twin of mine verified and is sound (audit M, `ANSWER-two-atoms.md`): `two_atoms_result_differs`, dropped.
- **Not run:** `viper_mutate.py` (step 6, waits for your word). No full `run_tests.py`.

## Question 1545 (measured on the build before any change, `$B/pins.log`): all five gave exactly the listed outcome, both modes
- `reject_struct_const_member.c` -> `memory/const_mem_struct_declared.c` + `negative/const_mem_struct_declared_store.c`.
- `fnptr_cell_reject_const_member.c` -> `memory/const_mem_fnptr_cell.c` + `_store`.
- `struct_array_reject_members.c`: the L26 expect line replaced by a comment line (L31 moved to line 1; no other line of the file moves).  `const_arr_reject_element_leaves.c`: L39 likewise.  Their Pins comments and the `// <- here` of the freed line edited.
- `fnptr_node_reject_const.c`: **renamed to `.cpp`** with `// mode: c++20` (a `.c` test cannot list `c++20` alone: the dual-mode header rule); its `@ L13` line is unchanged.  C positive beside it: `const_mem_fnptr_node.c` + `_wrong`.

## Corrected `expect:` lines of new tests (question 160), all from a first run
- `reject_array_global`, `_local`: a second line (the use behind the refused declaration).  `reject_array_owns_range`, `_reads_range`: a second line (the `ensures`).  `reject_cpp_heap`: a second line (`free`).  `reject_cpp_owns_block`: tag `_annotation` -> `_expression`, a second line.
- `struct_declared_store`: L20 -> L21.  `reject_goto`: the `frontend-warning branch_past_initialization` line removed (suppressed by item 2).
- `reject_cpp_owning_{param,param_body,result,local,member}`: tag `_expression` -> `unsupported_declaration`, one line each.
- `reject_owning_range`, `reject_silent_owning`: `c-only` (C++ refuses the owning block first).  `reject_uninit_result`: the program says `ref_to_uninit` (`uninit` does not apply to a function).
- Page example `const_member_error.c`: L15 -> L16.  Lines of the five truth pins: taken from the build.
- Programs changed with no `expect:` change (my draft errors): every store twin now writes the value the cell holds (only the store's row can refuse); static `const` stores go through a pointer local; `'a','b','c'` for the string; folds over variables; `two_atoms*` restate the values; `loop_heap_place*` got a heap function; bodiless drafts restate their `const` leaves (1549).

## Dropped (duplicates or not reachable)
`local_store_direct_cast`, `dynamic_store`, `pointer_global_store`, `fnptr_store` (= `fnptr_cell_store`), `reject_memset_param`, `_static` (one byte-range row); `local_array` + 4 twins and `reject_memset_element` (arrays are refused, 1546); `array_owns_range` (a range over a member array is not built, M8); `two_atoms_return_same` (`owns_block` beside `owns` of one pointer is refused: the row at a `return` is not reachable); `two_atoms_result_differs` (above); `two_atoms_global_bodiless` (refused by 1549: now `reject_silent_no_owns_back`, pointer form).

## run_contracts, sweep over the new verified programs with a `main` (+ tutorial, page examples) [R]
34 programs; level 1: 30 same, 4 no-base; level 2: 9 same, 21 refused ("a value parameter used in a postcondition must be const"), 4 no-base.  0 stopped or different.  no-base: programs that call a function nobody defines.

## Slowest ten of the counting run (seconds, loaded machine, 4 at a time) [R]
`const_array_store` c23 55, `array_wrong` c23 51, `const_array_static_store` c23 51, `fnptr_node` c23 44, `copy` c++20 43, `array_memset` c++20 43, `const_object_static_store` c23 42, `fnptr_cell` c23 39, `exit_before` c++20 36, `fnptr` c++20 35.  Alone under load 80: at most 28 s.  None near 90 s: none made smaller.

## For you
1. **No pin for audit M2's issue 3** (exit 3): tests/README.md makes exit 3 fail whatever the test expects.  Pinned instead: the way out, `const_mem_lend_readonly_restated.c` + `_wrong`.  `$S/audit-m2/p/v2_group_nocast.c` is ready for when a row is built.
2. **Found, not Part M** [R: base and m3]: a loop that lends the block of a bodiless `owns(*r)` result, in a program with no heap operation at all, is `permission` at the call ("needs to own `*o`"), with or without `const`.  `$B/hp/u1_plain_nohp.c`.
3. **The page's message** (`@@member_error@@`): `const_member_error.c:16: error: permission: writes `a->number` without owning it: the object it points to may have ended, or `a` may be one past the end of its object`.  It does not say that `number` is `const` (a local says "is a `const` object").
4. A bodiless `requires(owns(g))` over a **global** with a `const` member and no `owns(g)` back is accepted [R].  [I] right: a static object is no heap block, and the caller lends its whole half.  By pointer it is refused.
5. Coverage limits: `pred_node_fold_owns` fails for the missing block token with or without `const`; `check(false)`-style vacuity twins stand beside the positives.

## Files for the commit
`$B/commit-files.txt` (210 paths: 41 + 154 `const_mem_*`, 3 page examples, 6 tutorial examples, the two 1545 files, 3 deletions, `fnptr_node_reject_const.cpp`).  `tests/README.md` is not mine (unchanged by me).  The 1540 files are Part P's and not in the list.
