# edg-backend-v2c report 2: byte_param_in_type is positive identification; every proof of section 2 holds (2026-12-17)

Outcome: **built once, frozen as `build/m4.6/s4/frozen/v2c/` (README: sha256 sums; source tree object id a34b0753817500375b6e117e149aa4deb5bd9220 from the temporary index `build/m4.6/s4/v2c.index`; cerastes sha256 1f201e15...).** No existing program's .vpr or map changed (11322 identical, 18 new files = V2's); no existing rejection pin changed (only 37 added); no STOP. Two pre-registered pins of the test-mutator mismatch by design (below): the orchestrator/test-mutator owns their `expect:` lines. Baseline: report 1.

## What changed (files: `src/backend/encode.cpp`, `internal/encoding.md`; nothing else)
1. **`byte_param_in_type`** (`src/backend/encode.cpp:36969`), rewritten by type kind; the answer is "named" (true) unless shown free [R]:
   - free: `tk_void`, `tk_float`, `tk_complex`, `tk_imaginary`, `tk_nullptr` (variants hold no type or expression: il_def.h:10050, 10183-10187) and `tk_integer` unless it is an enumeration with an explicit underlying type (`has_explicit_enum_base`: `base_type` lives in the supplement; refused);
   - followed: `tk_pointer` (pointee); `tk_typeref` of kinds `trk_none`, `trk_is_typeof_with_type_operand`, `trk_for_type_attributes`, `trk_is_alias`; `typeof(expr)`/`decltype` as before (expression searched via `decltype_arg`); **every other typeref kind is not shown free**;
   - **function type walked fully**: result, every parameter's `type` and `declared_type`, the member function's class; no `extra_info` = not shown free;
   - **array walked through element and bound**: a VLA / variable-size / template-dependent array is not shown free; a bound with `constant_bound_expr_in_local_expr_node_ref` is fetched with `find_local_expr_node(array, lerk_array_bound)` (the method of `check_array_bound_constant`, line ~1058), else the `bound_constant`'s kept expression via `expr_node_from_constant` (c->expr or c->local_expr_ref); a kept expression that cannot be fetched is not shown free; a constant with nothing kept is free;
   - every other kind (class, struct, union, template parameter, fixed-point, vector, pointer-to-member, error, ...) and depth > 32 or a guard overrun: not shown free. A null type holds none (as before).
   **Evidence for the bound (shown before coding)** [R]: `build/m4.6/s4/edg-backend-v2c/arrb.il` (`cerastes-fe.sh --c23 --il_display`, lines ~11380-11440): for `char[sizeof(__s)]` the IL keeps the bound as `local-expr-node-ref ... expr: enk_sizeof` with "array-bound referrer: type char [8]" and a second ref "constant-expr referrer: constant 8UL", i.e. the operand is kept, both routes above find it.
   Trap check: `expr()` runs the type search on every node's type in a byte-range body; vlibc's `src/string.c` uses only integer types, `char *`, `void *`, size_t typedefs and the called routines' function types, all free or followed; proven by `string_src.c` still reaching Viper and the vprdiff below.
2. **A call at a local declaration** (`src/backend/encode.cpp:33451`, in `declaration()`): `byte_param_in_type(v->type)` in a byte-range definition's body, **placed after every other refusal of the declaration** (void/unsupported type, array bound check, list, struct, const without initializer), so no earlier category is reordered; message "...is named in a type of the local variable `q`", same `byte_range` family. **It is needed**: the declaration forms `typeof((char*)__s) q;` and `typeof(sizeof(__s)) q;` (not among the four forms) reach the encoder unrefused otherwise: with the fix both give `cerastes-byte_range` at the declaration's line [R: probes below]; that they were accepted before is [I] (the declaration code never searched its type; I did not run a pre-fix binary on them). Initializers are already searched (expr / constant paths; `string_src_memset_sizeof_parameter.c`).
3. `internal/encoding.md` (item 15's paragraph): says exactly which kinds are free, which are followed, that functions and arrays are walked (bound included), that declarations are searched last, and that the earlier refusals of `typeof (__s) q;` (void * local) and `char b[sizeof (__s)];` stand. No self-test case: `src/driver/selftest.cpp` has no `byte_param_in_*` pattern (grep) [R].

## The four forms (frozen/v2c vs frozen/s3end, tests/vlibc/negative/string_src_memset_*.c, hook `silicon_timeout` + `vlibc_source_fixture`) [R: `edg-backend-v2c/four-forms-v2c.txt`, `four-forms-s3end.txt`]
| file | s3end (before) | v2c (now) | pre-registered expect |
|---|---|---|---|
| `sizeof_function_type` | **accepted** (rc 3: Silicon reached) | `cerastes-byte_range` @ L14, rc 2 | byte_range @ L14: **matches** |
| `sizeof_array_bound` | `unsupported_expression` (enk_sizeof) @ L14 | `cerastes-byte_range` @ L14 (the folded `sizeof`'s type operand is an array whose bound keeps `sizeof(__s)`; `constant()` checks the parameter before `reject_computed_sizeof_operand`, as it always did) | byte_range @ L14: **matches** |
| `local_array_bound` | `unsupported_expression` @ L15 | same, unchanged (fail closed; checks not reordered) | byte_range @ L15: **MISMATCH** (rejections.py: "wrong diagnostic at this line") |
| `typeof_local` | `unsupported_type` (void * local) @ L15 | same, unchanged | byte_range @ L15: **MISMATCH** |
So `sizeof_array_bound`'s category changed from the earlier refusal to `byte_range` by the fix (a new pre-registered test, not an existing one). The two MISMATCH tests need their `expect:` lines corrected under question 160 (reason: the earlier refusal stands, record 0075 item 15 and the coordinator's message), by the test-mutator; I did not touch them.

Extra probes (my own, `edg-backend-v2c/probes/v2c_probe_*.c`, copies of the memset twin with line 14 replaced; run in a scratch build of the same src/include (blob list identical to `v2c.index`'s) because the fixture directory is compiled in as the tree's own `tests/vlibc/negative`; the worktree `probe-wt` is removed) [R]:
| line 14 | result |
|---|---|
| `typeof((char*)__s) q;` | `byte_range` @ L14 "named in a type of the local variable `q`" |
| `typeof(sizeof(__s)) q;` | `byte_range` @ L14 (declaration) |
| `char b[sizeof(typeof(__s))];` | `byte_range` @ L14 (the bound, through the constant) |
| `size_t z = sizeof(char (*)[sizeof(__s)]);` | `byte_range` (pointer to array, bound searched) |
| `size_t z = sizeof(typeof((char*)__s));` | `byte_range` |
| `int (*fp)(typeof(__s));` | `unsupported_type` (pointer to a function type: earlier refusal stands) |
| `size_t z = sizeof(char[__n]);` | `unsupported_expression` (VLA) |
| `typeof(__n) q;`, `typeof(char*) q;`, `char b[4];`, `sizeof(char[4])`, `sizeof(int (*)(size_t))`, `sizeof(int (*)(char*, size_t))` | accepted (rc 3, Silicon reached through the hook) |
| `sizeof(struct S {int x;})` | `byte_range` (struct: not shown free) and `unsupported_declaration` (struct in a block): a new false positive of the positive rule, in a form refused anyway |
| `sizeof(enum {A, B})` | `unsupported_declaration` (enumeration in a block) |
`tests/vlibc/string_src.c` through the hook (no fixture option needed): "Silicon did not finish within 0 seconds", rc 3 = reached Viper with no diagnostic; .vpr written (245,403 bytes) [R].

## Proofs on frozen/v2c
| # | command | exit | counts | time |
|---|---|---|---|---|
| 1a | `frozen/v2c/cerastes --selftest` | 0 | 277 checks passed (frozen/s3end's own count; baseline 264 + V2's 13) | 9 s |
| 1b | `frozen/v2c/cerastes-vir-selftest build/m4.6/s4/v2c/selftest2` + `diff -rq base/selftest` | 0 | 4487 lowering, 1205 rejection, 0 problems; **diff: identical**; the binary's sha256 equals frozen/s3end's (e1a5ef79...) | 16 s |
| 1c | `scripts/format.sh --check` | 0 | 130 files conform | - |
| 2 | `scripts/regen_vpr.py --out build/m4.6/s4/v2c/vpr --cerastes frozen/v2c/cerastes -j 2` then `scripts/vprdiff.py base/vpr v2c/vpr` | 0 | expected 11340, written 11340, missing 0 (478 s); vprdiff: **11322 identical, 0 differences**, 18 only in new = `tests/vlibc/string_src.c` + 17 `tests/vlibc/negative/string_src_*` (`_forms_call_argument/call_defined/const_conversion/implicit_conversion/loop_conversion/repeat_contract/return_parameter/two_returns`, `memcmp_measure_increases`, `memcpy_first_byte`, `memcpy_return_end`, `memset_store_first_zero`, `must_init_read_before_store`, `must_init_return_before_last_store`, `strcmp_no_terminator_test`, `strcpy_terminator_first`, `strlen_zero_length`). Vlibc path: both name the worktree's `third_party/vlibc`: no normalisation needed. | 8m20 |
| 3a | `scripts/rejections.py v2c/rejections.txt --base base/rejections.txt --bin-dir frozen/v2c -j 2` | 1 (its MISMATCH exit) | 4282 runs, 6407 lines (base 4245 / 6367); **0 removed, 0 changed, 37 added**: all `tests/vlibc/negative/string_src_*` (35), `user_tree/src/string.c`, and `string_macro_while_src.c`; the 2 MISMATCHes are exactly `string_src_memset_local_array_bound.c` and `string_src_memset_typeof_local.c` (table above) | 2m31 |
| 3b | `rejtexts.py v2c/rej-out frozen/v2c -j 2`, compared with `base/rej-out` | 0 | 4282 files; of the base's 4245, **0 differ** after dropping each file's first (command) line and rewriting `base-wt/include` to `include` in the text (13 files name the include path of the baseline's own worktree); 37 only in v2c | 1m54 |
| 4 | the four forms and `string_src.c` through the hook | see above | | |
| 5a | `scripts/vlibc_contracts.py check --include-dir third_party/vlibc/include/vlibc --list tests/vlibc/trusted_contracts.txt` | 0 | no output | <1 s |
| 5b | `python3 scripts/vlibc_tree.py check` | 0 | "vlibc tree: third_party/vlibc @ 3e4d20f8 (gitlink, clean)" | - |
| 5c | `scripts/check_vlibc_headers.sh` (the worktree's) | 0 | "11 compilations as non-system files, no diagnostics: vlibc's headers (C23 and C++20); vlibc source files compiled: src/alloc_core.c src/alloc_glue_posix.c src/string.c" | 1 s |
| 5d | `scripts/test_vlibc_contracts.py` | 0 | 190 tests OK | 1 s |

**Audit V2 S5 (per the coordinator's correction: show the script's output in both cases; the script does not fail for an absent file).** The script reads `$ROOT/build/env.sh`, so each case is a copy of the script in a scratch root (`edg-backend-v2c/s5-*`) with an `env.sh` naming the tree and the frozen/v2c binaries [R]:
- real tree (`third_party/vlibc`): `check_vlibc_headers.sh: 11 compilations as non-system files, no diagnostics: vlibc's headers (C23 and C++20); vlibc source files compiled: src/alloc_core.c src/alloc_glue_posix.c src/string.c`, exit 0.
- a copy without `src/string.c` (`s5-nostr`; the real tree untouched): `check_vlibc_headers.sh: 10 compilations as non-system files, no diagnostics: vlibc's headers (C23 and C++20); vlibc source files compiled: src/alloc_core.c src/alloc_glue_posix.c; this vlibc has no src/string.c (an older pin)`, exit 0.
- extra: a copy where `src/string.c` exists but is a directory (`s5-dir`): `check_vlibc_headers.sh: FAIL: .../s5-dir/vlibc/src/string.c exists but is not among the files to compile (is it a regular file or a symlink?)`, exit 1.

## Notes / decisions for the orchestrator
- **Pre-existing leniency left alone** (`byte_param_in_expr`, `enk_constant`): a constant with a recorded expression (`c->expr` or `local_expr_ref`) that cannot be fetched (`o == nullptr`) answers "not named". My new array-bound code answers "named" in that case; the `enk_constant` case is outside my brief ("`byte_param_in_expr` keeps that"). Say if you want it tightened (one line; would need the vprdiff again).
- Expect-line corrections owed (test-mutator, question 160): `string_src_memset_local_array_bound.c` and `string_src_memset_typeof_local.c` (earlier refusals stand: `unsupported_expression` enk_sizeof @ L15 and `unsupported_type` @ L15). A new must-fail pin for the declaration call site would be e.g. `typeof((char*)__s) q;` (byte_range at its line; my probe `edg-backend-v2c/probes/v2c_probe_typeof_cast.c` is a ready body, line 14 there, 15 in the memset twins' layout).
- `scripts/format.sh --check` ok; no script touched; no shellcheck needed. `src/driver/selftest.cpp` untouched.
- Left on disk for the orchestrator: `build/m4.6/s4/base-wt` (a registered detached worktree: `git worktree remove --force` it when the baseline is no longer needed; it has `build/cmake`, ~1 GB with base/), `build/m4.6/s4/base/`, `build/m4.6/s4/v2c/`, `build/m4.6/s4/frozen/v2c/`, scratch under `build/m4.6/s4/edg-backend-v2c/` (`probes/`, `s5-*`, `w/`, `pr/`, `arrb.*`, logs). `probe-wt` is removed. No process of mine is running (the java/z3 on the machine belong to il-analyst-spike).
