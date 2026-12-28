# test-mutator-b, report 1 (2026-12-27, about 16:10Z)

## Outcome
No twin verifies. Tasks 1 to 4 stand for the static forms AND the frozen locals. 123 new test files are untracked in `tests/memory/` (with `negative/`, `headers/`) and `doc/modules/ROOT/examples/memory/`; all of them passed through `run_tests.py` on a copy of the build, none on a final frozen build (second pass owed). The 21 changed files of 1532/1535 are drafts only; nothing tracked under tests/ or doc/ changed. [R `git status --short -- tests doc`]

## Builds used [R]
- `test-mutator-b/build/`: 15:11:36Z, without il-analyst-l's point 6 (frozen locals of structures and rows ended internal).
- `test-mutator-b/build3/`: 15:52Z copy of W/build (built 15:36Z, lower.cpp 15:35:59Z). Frozen locals work.
- The W/build of 15:10:29Z had a debug print ("DBG cmp ...", encode.cpp); gone by 15:11Z.

## 1. Table T-F: `S/t-f-a.md`
- At the listed outcome with the changed files (`test-mutator-b/flips/tests/`, harness, 15:52Z build): 119 results, 0 failed (all modes, native-ok gcc and clang for the 19 positives). [R `harness-flips.log`]
- `array_rows_reject_const.c`: program byte for byte, but six expect lines move the code down by two, so the six lines name **L16, L21, L26** (the three statements you listed as L14, L19, L24; measured unchanged at L14, L19, L24). Please confirm.
- `fnptr_const_tab_reject_matrix.c`: same name, header only, `out-of-bounds @ L26`.
- Names: `const_array_reject_*` -> `const_arr_{bool,enum,typedef,struct,matrix,zero}_reader.c` (function `use` sums every element); `fnptr_const_tab_reject_struct` -> `const_arr_struct_fnptr_table.c`; `const_obj_reject_*` -> `const_arr_local_matrix.c`, `const_arr_member_local_{bool,enum,pointer,rows,structs}.c`; `const_stat_struct_reject_*` -> `const_arr_member_stat_{bool,enum,matrix,pointer,structs}.c`; `reject_sizeof_string` -> `tests/scalar/sizeof_string_return.c`.
- `// twin:` lines naming any of the 21: none (grep of tests/ and doc/). Regenerate the drafts: `python3 test-mutator-b/flips/make.py`.
- "Any other existing test": not run by me. edg-backend report 3 [its R]: base Viper identical, only these 21 files change refusal texts (frozen/s3d, before point 6): repeat on the final tree.

## 2. Corrections to the drafts (new tests only)
- `const_arr_header.c`: `holder` is `static` (an external function's contract over a header table's member is refused, 841). No extra header-form refusal pin: `const_arr_header_reject_address.c` stands, and the member form is NOT pinned [gap; say if wanted].
- Pointer positives: cells read into locals, the locals also used in the return (C++ EDG counts contract-only and `(void)` uses as "never used"). Twins `ptr_wrong`, `local_ptr_wrong`, `rows_fnptr_wrong`, `typedef_wrong`, `ptr_vacuity`, `reject_contract` use their objects in code likewise.
- `row_param.c`: no local pointer to a row. `reject_element.c`: `unsupported_type`, main reads nothing, three frontend-warning lines. `reject_member_fnptr.c`: main reads nothing, one warning line. `reject_owns_lend.c` split: `free` is `const_arr_reject_free.c` (`unsupported_type`). `reject_case.c`: `(void)m;` -> `;`, one warning line. `reject_spec.c`: `T` is not `static` (a C warning in the inline pure function).
- `cpp_spellings_wrong.cpp`: two categories stood at each other's lines. `sizeof_string.c`: the contract casts `(int)sizeof("abc")`; `sizeof(NAME)` in code. `sizeof_string_bound_wrong.c`: `cerastes_reads(buf)`. `local_loop.c`: the invariant states the table's values.
- New: `const_arr_init_fold.c` + wrong twin (four values); refusal pins `sizeof_string_reject_static_assert.c`, `const_arr_reject_string_rows.c` (tag `unsupported_declaration`), `const_arr_reject_member_copy.c`, `const_arr_reject_ptr_fold.c` (c-only), `const_arr_reject_free.c`.
- keep-written's three bound pins (NOT added): all three `rejected unsupported_expression` at the bound on the 15:11Z build, the enum one with the enum at file scope (then L13). Copy: `test-mutator-b/probes/kw/`.

## 3. Runs [R]
- Vacuity twins first: all x-counts as expected (static 15:11Z; frozen locals 15:52Z).
- Positives all verify, twins all fail at exactly their lines, after the corrections above. Slowest under load 74: `member_vacuity` 111 s, about 10 s at load 33; no test needed shrinking.

## Findings for you (none unsound; nothing built)
1. **`sizeof(NAME)` with the program's own `#define NAME "hello"` is refused inside a contract** (`CERASTES_CHECK(sizeof(NAME) == 6);`, also in `ensures`; `unsupported_type`), accepted in code; `sizeof NAME` passes in contracts. Smallest: `test-mutator-b/probes/sz/check.c`. Still so on the 15:52Z build. Fail closed; not pinned.
2. A loop that writes through a pointer loses a frozen local's values (the invariant must state them); the same for a mutable array and for a frozen `int` array on the base build (`probes/loop/`). A `static const` block keeps them. Fail closed, older than Part A; for the page or notes.
3. Page note: an element comparison `Q[0] == &x` folded by C in code is refused (pinned); contracts are not affected.

## 4. Doc examples (in place, passed the harness incl. native-ok)
`const_table_error.c` output (c23 and c++20, path shortened):
`const_table_error.c:22: error: out-of-bounds: reads `prices[i]`, whose index may be outside `prices``

## Not done
No final-frozen-build pass; no viper_mutate.py (not in the briefing). Counsel calls: none. Context: well past 300k tokens: a second pass wants a fresh agent (`test-mutator-b-state.md`). No process of mine is left.
