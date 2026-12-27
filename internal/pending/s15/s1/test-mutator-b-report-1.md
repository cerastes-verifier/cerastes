# test-mutator-b, report 1 (S15 session 1): Part L's tests and flips landed; two findings

Below, `W` is the worktree, `S` = `W/build/s15/s1`, `D` = `S/test-mutator`.

**Outcome.** 24 positives in `tests/memory/const_obj_*`, 53 negatives in `tests/memory/negative/const_obj_*`, the doc examples
`const_objects{,_error}.c`, the seven flips and the README row are in the tree; nothing is staged. All runs are as pre-registered
**except three programs in c++20 (finding 1)**. No pre-registered `expect:` line was corrected. No counsel call.

## Decisions needed (both fail closed, neither is unsound)

### Finding 1: C++ cannot initialize a structure from a `const` structure [R]
- `tests/memory/const_obj_local_copy.c` (L24, L25), `negative/const_obj_local_copy_wrong.c` (L17) and the doc example
  `const_objects.c` (L26) are `rejected cerastes-unsupported_expression` in c++20; c23 is right. Text: "a struct copied from a struct
  value that is not a variable, `*p`, a member, a call or (C++) `S{...}`, `S()` ... is not supported".
- Cause: the initializer of `struct S m = c;` is a compiler-generated `eok_lvalue_adjust` (`const S` to `S`) over the variable
  (`D/probe-find/copy_cpp.il`, expr-nodes `...54880` and `...54808`); `copy_struct`'s `lvalue_shape` test (`src/backend/encode.cpp`,
  near line 43950) does not look through it. This session's diff has no hunk in `copy_struct`.
- Probes (`D/probe-find/copy_*.c`, encoder only, Silicon not run), c++20: also refused are `struct S m = *cp;` with a
  `const struct S *cp`, a copy from a `const` by-value parameter, and `struct T t = {c, 3};` (`unsupported_declaration`);
  `m = c;`, `g(c)` and `return c;` pass the encoder. So the `*cp` refusal does not need a frozen local [I: it is the base's].
- Not a lost program (the base refuses the `const` declaration), but the new page sentence "can be read, copied" is false in C++, and
  the doc example fails.
- Options: (a) edg-backend looks through that node (also accepts `*cp`, which widens past Part L); the three files stand as written.
  (b) Keep the refusal: I make the copy test and the doc example fit, and the page says so. I would take (a).

### Finding 2: the freeze of `const` arrays costs much Silicon time [R]
`D/probe-find/dyn_arrays_const.c` (one function, three `const` arrays of 2 or 3 elements, plus calls; `const_obj_local_dynamic.c` with
the scalars' `const` removed):

| Build | c23 | c++20 |
|---|---|---|
| base (`S/frozen/base`) | 83 s | 102 s |
| Part L (`S/edg-backend-b`) | 249 s | over 300 s (timed out) |

- **A correct program that the base verifies and the new build does not (at 300 s), in c++20.**
- l1 emits the same Viper for it as the binary timed (`cmp`); against the base it differs by the freeze's rows only (28 to 34 `exhale`s).
- With no `const` at all the program takes 43 s; with `const` scalars only, 40 s.
- Times are from a shared machine (10 to 15 java processes), at most 3 runs of mine.
- For il-analyst-L or the auditor: the six `exhale forall ... write / 2` are the likely cost [I, not isolated].

## Test change made for the 120 s rule
`const_obj_local_dynamic.c`: the one function is now four (`scalars`, `call_element`, `mixed_list`, `computed`), the same initializer
kinds, one array per function: 35 s (c23), 29 s (c++20). Its `expect:` is unchanged (`verified`). Every other Part L test is under 32 s.

## Flips (the owner's, at their listed outcomes)
- Renamed with plain `mv` (stage as renames): `reject_struct_const_object.c` -> `const_obj_struct_object.c`;
  `reject_struct_value_const_param.c` -> `const_obj_struct_value_param.c`; `reject_case_const_address_taken.cpp` ->
  `const_obj_case_address_taken.cpp`; `fnptr_const_address_taken.c` -> `const_obj_fnptr_address_taken.c`;
  `fnptr_cell_reject_const_param_address.c` -> `const_obj_fnptr_param_address.c`; `fnptr_cell_reject_pointer_to_const_cell.c` ->
  `const_obj_fnptr_pp_cell.c` (`param` gained `requires(pp == NULL || cerastes_live(pp))`).
- New twins: `_wrong` for the first four, `const_obj_fnptr_param_address_keep.c`, `const_obj_fnptr_pp_cell_no_live.c`.
- `fnptr_cell_reject_const_struct_local.c`: the L23 header line is replaced by a comment line, so L29 still names its line.

## Runs [R]
- Part L, every file in each mode, on the `edg-backend-b` binary (`D/probe3/partl.log`): 141 runs, 136 as expected. The other five:
  finding 1 (three, c++20) and the old `const_obj_local_dynamic.c` timing out at 300 s (two). The four holes
  (`reject_goto_array{,_uninit}`, `switch_between_uninit`, `switch_first_array`) are closed. The split dynamic file was run afterwards:
  both modes as expected.
- T-L's 16 programs on `S/frozen/l1`: 32 of 32 keep their verdicts (`D/probe-tl/tl16.log`).
- Headers 13949 of 13949; the 47 native-ok compile runs (clang and g++) pass (`D/native2.sh`).
- `run_contracts.py`: **not run**: no new verified program has a `main`.
- `run_tests.py` itself: not run (my probe compares category and line only). `viper_mutate.py`: not touched (due after Commit 2).
- Not re-run on a build with the pending `const owning` pointer fix.

## Part C preparation (no test edited)
- `D/partc_flips.py`: the 13 known flips; its dry run shows each planned line is the write or call. `--apply` keeps the header's line count.
- `lit_reject_cast_char.c`: `(const char *)"abc"` only adds `const`; item 3 would lift it and the program would verify [I]. On no list.
- Drafts of Part C stay in `D/C/`.
