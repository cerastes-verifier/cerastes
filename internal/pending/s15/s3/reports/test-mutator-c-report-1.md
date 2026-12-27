# test-mutator-c, report 1 (2026-12-27, about 16:27Z)

## Outcome
Items 1a-1g, 2 and 3 done. **No refused shape was accepted: nothing urgent.** 30 new test files and 1 header, all pass
through run_tests.py, 86 results, 0 failed [R test-mutator-c/logs/mine_all.log], on a copy of W/build/cerastes of 15:36Z.
`--check-headers`: 15043 ok, 0 orphans [R]. No existing expect line changed; the 21 flip drafts are not in tests/.
Counsel calls: none. No process of mine is left.

## The new tests [R; list: test-mutator-c/new-files.lst]
- 1a: `memory/negative/const_arr_header_reject_members.c` + `memory/headers/const_arr_header_members.h`: `unsupported_annotation` at header L14, L17, L20 (member of a table element, matrix cell, `bool` element).
- 1b: `memory/negative/sizeof_string_reject_macro_contract.c`: `unsupported_type` in `check` and `ensures`.
- 1c: `memory/negative/const_arr_reject_local_cube.c` (7 spellings), `..._local_matrix_member.c` (5), `..._local_shapes.cpp` (`constexpr`, `using`), `..._member_shapes.c`, `..._member_shapes.cpp`, `..._member_param_shapes.c`. Every one refused, every mode.
- 1d: `..._reject_matrix_structs.c` (static, local, member), `..._reject_extern_zero_aggregates.c` (structures, rows; c23), `..._reject_element_leaves.c` (owning, marked, volatile, const, empty, string, literal address, read-only address; static, and two local forms).
- 1e: `memory/const_arr_member_param.c` + `negative/..._store.c` (`permission`), `..._keep.c` (`lifetime`), `..._vacuity.c` (`check(false)`).
- 1f: `memory/const_arr_{local,member_local}_clause_{nested,array_member,rows}.c` + `negative/..._store.c` (`permission` at the store into the last cell). 12 files; positives 7.2 to 9.2 s, twins 5.7 to 7.5 s per mode run [R time1.sh, load about 35].
- 1g: `scalar/negative/reject_constant_bound_{matrix,bool,enumeration}_element_wrong.cpp`: lines 10, 10, 12 (enum at file scope; the "NEEDS Part A" comment dropped).
- 2: `tests/README.md`: a sentence in the `memory/` row (`const_arr_*`, `_member_*`, `_local_*`, `sizeof_string_*`) and one in `scalar/` for `sizeof_string_return.c`, which arrives with the flips.

## Run contracts (item 3) [R test-mutator-c/sweep{1,2}.txt]
44 new verified programs with a `main` (mine and test-mutator-b's, with const_table.c); 43 swept (`const_arr_zero.c` is c-only, the sweep builds C++20).
Level 1: 43 same at -O0 and -O2. Level 2: 8 same, **35 do not build with the opt-in** ("a value parameter used in a postcondition must be const"),
so level 2 compared only 8. 0 stopped or different.

## Findings (all fail closed; nothing built)
1. 1c, member forms: a structure with a 3D member or an array-of-matrix-structure member is refused WITHOUT `const` too, at the member's declaration
   [R probes/c/mut_member.c, mut_param.c]. So only the LOCAL forms are refused though the mutable form is accepted (mut_cube.c, mut_sm.c encode).
   The member pins do not test a `const`-specific gate.
2. By-value parameter: more than 7 array elements is refused (0063 item 13), and a contract cannot name a matrix cell or a struct-array element of
   the parameter. So `const_arr_member_param.c` has `b[2]`, `m[2][1]`, `v[1]`, states only `b` in `requires`, and reads the rest in code.
3. Two refusal texts mislead (tags and lines are right): `const int R[2][2];` with external linkage says the array is "reached through a typedef ... write the
   array declarator" [R probes/d/rows.c]; a string for a `char` array member says "brace elision" although it is fully braced [R probes/d/misc.c line 15/20].
   For the page or notes, or a text fix if edg-backend is spawned again.

## Not done (second message)
Final pass over all new files and the 21 flips on the frozen final build; `viper_mutate.py` over the new must-fail twins.
