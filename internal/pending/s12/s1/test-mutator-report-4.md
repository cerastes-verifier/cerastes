# test-mutator report 4 (S12 session 1): the scope-exit `exhale` no lint rule reads
- [R] Search: 3896 must-fail programs (c23) in `S/base/vpr`; the 260 with a lifetime-end `exhale`, a permission/liveness atom in an `ensures` and a local's address run through Silicon with every `exhale ..lvloc(` dropped (`test-mutator/scope/`). Not run: c++20-only `.cpp` (grep found none with such an `ensures`).
- [R] Outside a loop, one catcher for a handed-back local: `tests/memory/negative/ptrptr_live_inner_escape.c` (kept base text: 1 error; the one `exhale` dropped: verified). It is the closing brace of a `void` function: **no existing test catches it at a `return` statement**, in or out of a loop.
- (Also verify with their rows dropped, but at a block's end, not an `ensures`: `owns_inc_dangling`, `struct_addr_dangling`, `struct_literal_object_after_{block,else,for,if,switch}`.)
- [R] New: `tests/memory/negative/loop_return_frame_local_returned.c` (permission@20; twin of `loop_return_frame_array_structs.c`, no positive of its own). c23 and c++20, `frozen/base` and `frozen/new1`: that one error ("returns `*r` without holding it").
- [R] Its new1 text with the one `exhale` dropped from the landing verifies in both modes; unmutated: 1 error.
- [R] `--check-headers`: 11358 of 11358 ok. No processes left.
- Gap left, yours to call: a `return p;` of a local OUTSIDE a loop has no such test; if `ret()` dropped the `exhale` there, the suite's closing-brace test would not see it. One more small twin would close it (not written: not asked).

## Added after the report was accepted
- [R] Outside a loop: `tests/memory/negative/return_local_returned.c` (permission@15; twin of `result_owns_null_guard.c`): that one error on base and new1, both modes; verifies with the `return p`'s `exhale` dropped.
- [R] Audit L's row 4: `loop_return_frame_local_returned.c` is a scalar local of the loop's body. Added `loop_return_frame_struct_local_returned.c` (permission@25; structure local, loop's body) and `loop_return_frame_function_local_returned.c` (permission@20; scalar, function's own level), both twins of `loop_return_frame_array_structs.c`: that one error on base and new1, both modes; each verifies with its landing's one `exhale` dropped (`test-mutator/scope/mutants4/`). Not written: a structure local at the function's level (same return walk over all open scopes, `lower.cpp` 22772 to 22774 [R read]).
- [R] `--check-headers`: 11361 of 11361 ok. No processes left.

## Repair of `loop_return_frame_freed_in_loop.c`
- [R] The lint's refused row was not `abort()`'s: it is the loop's back-edge leak row, whose exemption comes from the scalar-guarded invariant `freed == 1 || cerastes_owns_block(q)` (refused with and without `abort()`, also as a clause of its own). The same refusal hits the correct control program `test-mutator/ctl/freed_in_loop_held.c` (verified by Silicon on base and new1): a lint false refusal, record 0067's layer only.
- [R] New shape: `int **pp`, `free(*pp); *pp = NULL;` under `*pp == NULL || cerastes_owns_block(*pp)`; permission@23, one error, base and new1, both modes. Without the free and the NULL disjunct it verifies (`test-mutator/scope/v/pp_ctl.c`). `twin:` unchanged.
- [R] The six late files regenerated on new1 into `S/new-tests/late/` (12 files, no MANIFEST, so linted by file name): `lint_viper: 12 files clean`. `--check-headers` 11361 of 11361. `S/new-tests/vpr` still holds the first shape's text of this file (stale).
