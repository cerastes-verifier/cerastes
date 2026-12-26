# MA A1 code survey

Main checkout at `7992343d2d`; the pin move is not in it. `E:` is `/home/matt/Documents/cerastes/cerastes/src/backend/encode.cpp`; other paths are relative to `/home/matt/Documents/cerastes/cerastes/`. Nothing was run.

## 1. The call path

**Gates in `call` (E:31562) before the hook, in order**
- E:31584-31601: if `cx_.const_depth > 0`, refused as `unsupported_expression` ("a call of … that the compiler evaluated at compile time"). [read]
- E:31603: `library_callee_ok`, for contracts and annotations. [read]
- E:31704-31715: in a contract or annotation, only a callee marked `pure` or `predicate` passes; the rest go to `reject_call_in_annotation`. [read]
- E:31729: heap shapes go to `heap_call`. [read]
- E:31733: `callee_for_call(callee, e->position)`. [read]

So the two hooks never see a folded call or a call in a contract.

**The hooks**
- `callee_for_call` (E:39576) refuses `main` and `reserved_rejected_`. It then calls `bodiless_callee_usable` when `verified_body` is null, then `function_of`. [read]
- `bodiless_callee_usable` (E:39555) tests `lib_trust`, `routine_has_contract` (else `call_without_contract`), templates, and redirection. [read]
- They see only the routine and a position, not the arguments. [read]
- Other callers of `callee_for_call`: E:28976, 30782, 40847, 43016. [read]

**After the hook**
- E:31769: the argument count must equal `f->params.size()`. [read]
- E:31985-31992: the IL call type must equal `f->ret`. [read]
- `src/vir/check.cpp:12665`: argument types must equal parameter types. [read]

**The contract**
- It is held in `requires_` and `ensures_`, vectors of `Clause{expr, loc}` (`src/vir/vir.h:1282-1283`), beside `trusted_reason` (1317) and a null `body`. [read]
- `encode_contract` (E:11821) builds it from `contracts_of(r)`: EDG-parsed registered attributes with `al_post_func` on `source_corresp.attributes` (`src/backend/annotation_il.h:218-238`). [read]

**Precedents for a contract built directly as VIR**
- `heap_view` (E:38144-38264) is the model. It uses `prog_.add_function`, `add_param`, `requires_.push_back`/`ensures_.push_back`, `trusted_reason` and `vlibc_routine = true`. It is memoized by (routine, pointee, counted), outside `fns_`. [read]
- `fn_dispatcher` (E:30871-30905) does the same for function types. [read]
- `abort`, `strlen` and `memcpy` use vlibc attributes. `memcpy` adds a recognized `ByteShape` (E:36828). [read]
- `cerastes_strlen` is a specification term (E:24537), not a function. [read]

**What a `__builtin_bswap64` entry must produce**
- A Function with one u64 parameter and a u64 result.
- Clauses made with `b_.formal`, `b_.result` and `b_.binary`.
- Known `loc` on the function and on each clause (`check.cpp:6189`, 6439). [read]
- A non-empty `trusted_reason`. [read]
- It must also survive E:31755; see section 8, item 1.

## 2. System files

**Where it is decided**
- By path: `seq_in_verified_file` (`src/backend/il_query.cpp:126-156`) calls `is_system_file` (`verify_config.cpp:155`). [read]
- `verified_body` (E:6982) returns null when the body's position is not in a verified file. So a call of a system `static inline` without a contract is `call_without_contract`. [read]

**In `Encoder::run`**
- E:52306 skips contract-less library routines. [read]
- E:52312-52318 skips any bodiless routine whose first declaration is not in a verified file, after `reject_markers_on_system_redeclaration`. [read]

**How vlibc attaches a contract**
- The contract goes to the one routine entity. The first declaration with must-match attributes gives them to it (`third_party/edg/src/attribute.c:4768-4867`). [read]
- `lib_trust` (E:37668) decides by each attribute's own position. It then finds the secondary declaration that carries the contract, and its tag (E:37784-37860). [read]
- `vlibc_header_of` only words messages. `vlibc_class_problem` checks the `vlibc_` pairing. [read]

**A contract header over a system `static __inline__` with a body, C, today**
1. `reject_reserved_name` (E:52252) is silent: no program-written position. [read]
2. `check_reserved_library` (E:52253) returns false: internal linkage in C (E:35937). [read]
3. `lib_trust` (E:52263) refuses, called or not, since the run loop calls it for every routine:
   - If the name is in the generated list, E:37717 reports `annotation_reserved_library`: "is declared `static` by the program". The wording is wrong here. [read]
   - If it is not, E:37762 reports "which vlibc does not cover or which has no C language linkage". [read]
4. If linkage passed, E:37769 (`has_body`) would refuse next: "beside another source of contract or a body". [read]

In C++, clang 21's `_addcarry_u64` is `extern "C" __inline constexpr`, not static. A listed name would pass E:37717 and stop at `has_body`. [inferred] The front end probably also demands `constexpr` on the redeclaration. [inferred]

**The same redeclaration in the program's own file**
- It appears to be accepted today. `lib_trust.has` is false and `routine_has_contract` is true. `function_of` then trusts it as "trusted, never verified: declared in a system file" (E:10460). [inferred]
- Parameter markers there are refused (E:23022), so `CERASTES_MUST_INIT` is unavailable. [read]

## 3. `builtin_function_kind`

- The only read under `src/` is E:46111, in `sdk_assert_condition`. It tests `special_kind != sfk_none` first, because the field is in a union (`il_def.h:12301-12320`). [read]
- `enk_builtin_operation` has one case, E:18846: a static assertion that holds one is skipped. [read] Elsewhere it falls to default refusals. [inferred]
- Inventory lines 1618-1622: builtins are ordinary `eok_call`s, `compiler_generated`, with no declaration position; `does_not_return` is set for trap and unreachable. [read]
- EDG makes a real routine entry with a type and C linkage (`third_party/edg/src/sys_predef.c:608-655`, `symbol_tbl.c:12141`). Parameters are unnamed. [inferred]
- `collect_entry` pushes every `iek_routine`, so the run loop meets builtins and leaves them at E:52312. [inferred]

**Types in EDG's table (`builtin_defs.h`)**
- `__builtin_bswap64`: `unsigned long long (unsigned long long)`. [read]
- `__builtin_clzll`: `int (unsigned long long)`. [read]
- `__builtin_expect`: `long (long,long)`. [read]
- `__builtin_addcll`: three `const unsigned long long`, then a pointer. [read]
- **`__builtin_add_overflow`: `bool (...)`**, with no parameter list (118006-118007, 59832, 65742). [read]

## 4. Out-parameters and types

Model, `tests/memory/init_must_init.c`:
```c
void init(int *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 0)
```
- vlibc's `memcpy` and `strcpy` use `CERASTES_MUST_INIT` with `cerastes_owns_range`. [read]
- In VIR the marker is `Param::init = MustInit`. `function_of` sets it from `markers_`, and `check_marker_atoms` checks it. [read] A table entry skips both. [inferred]
- `Owns` atoms need ghost-amount numbers, which `finish_atoms` handles (E:12086, 28252). `heap_view` avoids this because block atoms have none. [read]
- The only precedent for types that vary by call is `heap_view`, one Function per pointee. [read]
- `function_of` cannot serve `add_overflow`: one Function per routine, and `check_signature` refuses `has_ellipsis` as "a variadic function" (E:7269). [read]

## 5. Pure contexts

- **Contracts, checks, invariants:** a trusted function's call is `call_in_annotation` (E:31714). [read]
- **`pure` and predicate bodies:** `mention_function` (E:22478) accepts only specification routines and lemmas, whether or not the body is read. `mention_statement` handles only asm and declarations. [read]
- **Lemmas and ghost code:** only calls of lemmas (E:40833). [read]
- **`pure` on a system or built-in function:** `spec_marker_in_system_file` (`annotation_checks.cpp:3398`). [read]

`__builtin_bswap64(x)` in a `requires` would need:
- a branch in `call` before E:31704, outside the lane's hooks;
- a `pure` Function with a table-made `pure_body`, applied through `b_.apply`, since the lint refuses bodyless Viper functions (`scripts/lint_viper.py:27330`); [read]
- an exemption in `mention_function` for `pure` bodies.

## 6. The verdict

- It is printed in `src/driver/pipeline.cpp:100-103`, not in `verify_main.cpp`: "verified (N functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here". [read]
- `options.note` is appended; `verify_main.cpp:878-888` uses it only for self-test hooks. [read]
- `src/driver/selftest.cpp:1355` pins the text. [read]
- Nothing counts or names the trusted contracts used. They appear only as tags in the Viper (`src/viper/emit.cpp:493`). [read]

## 7. Existing pins

`tests/scalar/negative/reject_builtin_expect.c`:
```c
// expect: rejected cerastes-call_without_contract @ L11
// c-only: __builtin_expect is a GNU builtin
// twin: tests/scalar/assert_holds.c
// Pins: 0015 item 6: only the exact expansion of assert is recognised; another use of __builtin_expect is rejected
// (tag observed with the pre-0015 binary: __builtin_expect has no contract)
#include <cerastes.h>

int pick(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
{
  if (__builtin_expect(x, 0)) {
    return 1;
  }
  return 0;
}
```
`tests/scalar/negative/reject_builtin_unreachable.c`:
```c
// expect: rejected cerastes-call_without_contract @ L12
// c-only: __builtin_unreachable is a GNU builtin
// twin: tests/scalar/noreturn_libc.c
// Pins: 0015 item 1: __builtin_unreachable is not in the trusted table
// (tag observed with the pre-0015 binary: a function with no body and no contract)
#include <cerastes.h>

int leave(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
{
  if (x > 5) {
    __builtin_unreachable();
  }
  return x;
}
```

Other files that contain `__builtin_`:

| File | Builtin | Expect |
|---|---|---|
| `tests/scalar/negative/reject_builtin_trap.c` | trap | `call_without_contract` @ L12 |
| `.../reject_assert_shape_callee.c` | expect | `call_without_contract` @ L14 |
| `.../reject_assert_shape_third.c`, `_no_not.c`, `_second_arg.c` (macOS) | expect | `call_without_contract` @ L13 |
| `.../config_read_has_builtin.c` | expect, in `#if` | `config_macro_read` @ L7 |
| `.../config_read_tainted_has_builtin.c` (Linux) | expect, in `#if` | `config_macro_read` @ L8 |
| `tests/annotations/negative/config_read_cpp_has_builtin.cpp` | expect, in `#if` | `config_macro_read` @ L7 |
| `tests/memory/negative/lit_reject_builtin_strlen.c` | strlen, folded | `unsupported_expression` @ L10 |
| `tests/scalar/assert_cassert.cpp` | comment only | header not read |
| `doc/modules/ROOT/pages/verifying.adoc:343, 1205-1206, 1888` | `___memcpy_chk`, trap, unreachable | prose |

- A contract for `__builtin_expect` flips `reject_builtin_expect.c`. It probably also flips `reject_assert_shape_callee.c`, because `abort` has a contract. The three macOS shapes should stay refused through `__assert_rtn`. [inferred]
- No file under `tests/` or `doc/` includes `<immintrin.h>`, `<x86intrin.h>`, `<stdckdint.h>` or `<stdbit.h>`. [read]

## 8. Traps

**Encoder and VIR**
1. **E:31755, outside the hooks.** `contract_only(callee)` is true for a builtin, so it enters `atom_edges_`. [read]
   - If the table's Function is not in `fns_`, `fns_.at(d)` at E:31266 throws. That is loud. [inferred]
   - If it is, E:31309-31321 counts it as calling every escaped function. It then gains the atoms of the `static` locals those reach, so such a local's value is lost after a `bswap`. That is silent. [inferred]
   - The test that exempts vlibc is `lib_trust(r).has` (E:12516), and that result is memoized in the run loop before any body is read. [read]
2. **`vlibc_routine`** left false makes `&s` of a `static` local passed to an out-parameter count as leaked (`src/vir/vir.cpp:5371-5385`). [read]
3. **Positions.** `loc_of` falls back to the current statement (E:5826), so a memoized Function carries its first call's position. A failed `requires` in a later call would point its note there. [inferred]
4. **Static assertions** that call a builtin are skipped with no report (E:18868). [read]
5. **Identity.** Key on `special_kind == sfk_none`, the kind and a null position, not on the name alone. [inferred]

**Checks that do not see a table contract**

6. **Termination** is assumed: `decreases_assumed` (`src/vir/lower.cpp:36935`). There are no recursion edges, since E:31751 needs a body. This is right for builtins. [read]
7. **The frame** comes only from the contract's atoms, so a table entry that omits a written pointer is unsound with no report. [inferred]
8. **The lint** requires only a non-empty reason (27334-27339). `lint_static_atoms` judges only the three texts in `STATIC_ATOM_REASONS` (29448), so a new reason text escapes it, which hides item 1. [read]
9. **`tests/vlibc/trusted_contracts.txt`** covers vlibc headers only. Nothing goldens a table. [read]
10. **`two_readings`** compares preprocessed tokens; a builtin changes nothing there. [inferred]

**Scripts and a new `tests/intrinsics/`**

11. `scripts/rejections.py:56` hard-codes four directories, so the lane's rule 2 comparison would miss `tests/intrinsics/negative`. [read]
12. `scripts/run_tests.py` discovers `tests/`, but the lists at 483, 504, 507-515 and 886 omit the new area. It would get no twin rule and no dual C/C++ run. [read]
13. `scripts/mutate.py:236` defaults to `tests/scalar`. It has no builtin-specific code. [read]
14. `scripts/run_contracts.py` runs contracts only in C++ with GCC 16; a `.c` test does nothing there. It cannot reach a contract that exists only in the table. [read for the first part, inferred for the second]

**Surprises**
- `builtin_function_kind` is read at E:46111, not near 46563.
- `add_overflow` is variadic in the IL, so "checked against the call's types" needs the arguments, which the hooks do not receive.
- EDG can fold `bswap`, `clz`, `ctz`, `popcount`, `parity`, `expect` and the overflow family (`folding.c:11094-11160`). Such a call with constant arguments stays refused at E:31584 whatever the table says. [inferred]
- `_bswap64`, `_popcnt64`, `_rotl` and `_lrotl` are macros in clang 21, so the callee's name is `__bswapq` and so on. [read]
- The `<stdbit.h>` question has a number and an answer: 1030, "a", 2026-12-24 (`internal/questions.md:4115`). `ma.md` says no number was taken.
- Record 0047 (lines 55 and 399) says the encoder has no table keyed by a function's name. A1 must amend it too.
