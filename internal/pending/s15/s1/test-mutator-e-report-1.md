# test-mutator-e, report 1 (S15 session 1): Part C's tests and flips are in W and pass

W = the worktree, S = W/build/s15/s1, E = S/test-mutator-e.

## Outcome
- [R] Files in W: the harness patch, `partc_flips.py --apply`, the drafts, the two `const_find` examples, and two LL2 must-fail tests. Nothing is staged.
- [R] New and flipped tests: **333 passed, 0 failed, 0 skipped** over 118 files, every mode, native-ok clang 54 and GCC 54 (`E/run1.log`, `-j 12`, binary copy sha256 24bc996f.., per-file times in `E/run1.err`).
- [R] Harness: `NativePolicyTests` and `EvaluateVerifyTests`, 66 tests OK; `--check-headers`: 14234 of 14234 ok, 0 orphan golden files, 1 skipped.
- No wrong program verified. No decision is needed.

## For the orchestrator
- **The page's console line** (`memory.adoc` 2067) is what this build prints, both modes [R: `E/page.log`].
- **Point 3, exact console text** [R: `E/console.log`; files `E/console/const_{word,int}.c`, both `void f(void)`, write at line 6]:
  - `((char *)word)[0] = 'J';`, c++20: `const_word.c:6: error: permission: writes `(&word[0])[0]`, but `word` is a `const` object`
  - the same in c23 prints the same line after a front-end warning:
    `"const_word.c", line 5: warning #550-D: variable "word" was set but never used` (with its two source lines)
  - `*(int *)&k = 1;`, both modes: `const_int.c:6: error: permission: writes `*&k`, but `k` is a `const` object`
  - The place is printed as `(&word[0])[0]` and `*&k`, not as the source spells it. The page quotes only "but `word` is a `const` object", which holds.
- **The two LL2 tests** [R]: `tests/memory/negative/const_conv_write_zero_fill.c` (`permission @ L12`) and `const_conv_write_conditional_address.c` (`permission @ L13`), both `twin: const_conv_owns.c`, pass in both modes.
  Their Viper has the two shapes of should-fix 4: `fz_arr_int(v_a, 3)` before a store into an element that only `zero_arr_int` wrote; `t__2` bound in both branches of an `if`, then `t__2.v_int := 9`.
  Controls without the write (`E/control/`) verify in both modes. These tests pin the source forms only; the lint's two holes (`internal/notes/s9.md`) are not closed by them.
- **Times** [R]: under `-j 12` the slowest files took 120 s (`const_conv_find_string.c`), 111 s (`const_find.c`), 91 s (`const_find_error.c`), 90 s (`const_conv_owns.c`), both modes and native builds together. Alone, one run of the first two takes 12 to 14 s.
- **Point 5** [R]: `run_contracts.py --sweep`, three new verified programs have a `main`. Level 1: 3 same at -O0 and -O2. Level 2: 2 same, 1 refused by g++ (`const_conv_fnptr_contract_mixed.c`: "a value parameter used in a postcondition must be const", a C++26 rule for `differ(unop *t, unop const *u)`). 0 stopped or different (`S/test-mutator-e-sweep{1,2}.log`, `S/test-mutator-e-sweep2.report`).
- **Harness self-test**: in scratch copies, dropping `c_only is not None` or the tag test fails it; dropping `kind == "verified"` does not, and cannot: `golden` with any warning is already a header error, so that condition is redundant, not untested behaviour.
- Decision 0025 already names `bad_return_value_type` (modified in W, not by me).

## Every changed `expect:` line of an existing test, compared [R: `git diff`]
I compared them with the plan's section 2 and question 1522: all 39 files (13 known + 27 of 1522, `reject_owns_const_cell_inner.c` in both) are at exactly the listed outcome. No other existing `expect:` line changed. All are in `tests/memory/negative/`.

Edited in place (23):
```
char_reject_malloc_const_cast.c: unsupported_expression @ L12 -> leak @ L14
fnptr_kconst_reject_const_cast.cpp: unsupported_expression @ L27 -> permission @ L28
fnptr_kconst_reject_drop_const_return_member.c: unsupported_expression @ L20 -> lifetime @ L20, null-dereference @ L20, lifetime @ L25
heap_char_reject_const.c: unsupported_expression @ L13 -> leak @ L15
lit_reject_cast_away_const.c: unsupported_expression @ L11 -> permission @ L12
ptr_spec_reject_diff_qualifiers.c: unsupported_expression @ L11 -> pointer-comparison @ L11, lifetime @ L16
ptr_spec_reject_elem_forms.c: unsupported_annotation @ L67 -> 
ptr_spec_reject_range_forms.c: unsupported_annotation @ L111 -> 
reject_contract_qualifier_cast.c: unsupported_expression @ L9 -> permission @ L15
reject_contract_qualifier_cast_cell.c: unsupported_expression @ L10 -> permission @ L18
reject_contract_qualifier_cast_levels.c: unsupported_expression @ L9 -> permission @ L17
reject_contract_qualifier_const_cast.cpp: unsupported_expression @ L9 -> permission @ L15
reject_contract_qualifier_levels.c: unsupported_expression @ L9 -> permission @ L17
reject_contract_qualifier_pointer_pointer.c: unsupported_expression @ L10 -> permission @ L18
reject_contract_qualifier_result.c: unsupported_expression @ L9 -> permission @ L15
reject_contract_qualifier_static_cast.cpp: unsupported_expression @ L9 -> permission @ L15
reject_free_const.c: unsupported_expression @ L11 -> invalid-free @ L11
reject_owning_const_int.c: unsupported_annotation @ L8 -> permission @ L14
reject_owns_block_const.c: unsupported_annotation @ L8 -> permission @ L13
reject_owns_const_cell_inner.c: unsupported_annotation @ L9, unsupported_annotation @ L10 -> permission @ L16
reject_owns_const_inner.c: unsupported_annotation @ L9, unsupported_annotation @ L10 -> permission @ L16
reject_owns_const_int.c: unsupported_annotation @ L10, unsupported_annotation @ L11 -> permission @ L16
reject_owns_const_pointer_cell.c: unsupported_annotation @ L10, unsupported_annotation @ L11 -> permission @ L18
```
(`ptr_spec_reject_elem_forms.c` loses L67 and `ptr_spec_reject_range_forms.c` loses L111, other lines unchanged, as listed. `..._drop_const_return_member.c` keeps its `frontend-warning bad_return_value_type @ L20`.)

Removed, now `verified` under `tests/memory/const_conv_*`, each with a `_wrong` twin (16 = fourteen of 1522 (1) and two of (4)):
```
const_array_reject_cast_away_c.c -> const_conv_array_cast_away.c (twin error permission @ L12)
const_array_reject_const_cast.cpp -> const_conv_array_const_cast.cpp (twin error permission @ L12)
const_array_reject_owns_range_param.c -> const_conv_owns_range_param.c (twin error permission @ L18)
str_reject_owns_atom_const.c -> const_conv_str_owns_atom.c (twin error permission @ L19)
reject_struct_const_pointee_contract.c -> const_conv_struct_member_atom.c (twin error permission @ L19)
reject_owns_range_pointer.cpp -> const_conv_owns_range_pointer.cpp (twin error permission @ L18)
reject_owning_const_local.c -> const_conv_owning_local.c (twin error leak @ L12)
reject_owning_const_result.c -> const_conv_owning_result.c (twin error leak @ L15)
reject_owning_field_const_pointee.c -> const_conv_owning_field.c (twin error leak @ L23)
reject_owning_global_const.c -> const_conv_owning_global.c (twin error leak @ L13)
reject_owning_static_local_const.c -> const_conv_owning_static_local.c (twin error leak @ L14)
fnptr_kconst_reject_contract_mixed.c -> const_conv_fnptr_contract_mixed.c (twin error precondition @ L34)
fnptr_kconst_reject_owns.c -> const_conv_fnptr_owns.c (twin error permission @ L26)
lit_reject_cast_char.c -> const_conv_lit_cast_char.c (twin error permission @ L11)
fnptr_kconst_reject_cast.c -> const_conv_fnptr_cast.c (twin error permission @ L26)
fnptr_kconst_reject_drop_const_return.c -> const_conv_fnptr_return.c (twin error permission @ L35)
```

## Not run
The Viper lint over these runs, `run_selftests.py`, `test_run_tests.py` whole, the mutation lane (step 6: after Audit C). No counsel call. No process of mine is left.
