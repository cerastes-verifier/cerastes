# Survey for MA A1: `-m<feature>` and header intrinsics at `9e83b3fe0d`

All `path:line` are blobs of `9e83b3fe0d`. "EDG" means the pinned fork `9a224d16f2`, read with `git show`. I ran neither cerastes nor the front end. The only programs I ran were `clang-21 -dM -E` and `gcc-16 -dM -E`, output to stdout.

**Most important finding (item 5):** in C++ on Linux, EDG turns every header function that carries `__target__` into a multiversion function flagged `is_ifunc`. cerastes refuses calls to those today. This affects `_pdep_u64`, `_pext_u64`, `_mulx_u64` and `_rdrand64_step`.

## 1. The driver's options

- **Accepted list** [read]: `parse_args`, `src/driver/verify_main.cpp:197-349`. It takes `--help`/`-h`, `--version`, `--std=c++20|c23`, `--keep-vpr[=]`, `--strict-init`, `--strict-owner`, `--timeout=`, the self-test hooks, `-I`, and `-D`. `-U` is parsed and always refused.
- **`-m...` today** [read]: the catch-all at `:326-330`: `option "…" is not supported by "cerastes verify"`, exit 2.
- **`-D__BMI2__` today** [read]: `:319` calls `macro_refusal`. `src/driver/edg_args.cpp:172-180` refuses any reserved identifier; `:152-156` handles `__CERASTES__`; `:157-164` handles every `-U`.
- **Internal defines** [read]: `build_edg_command`, `verify_main.cpp:504-514`. It pushes `-D__CERASTES__=1`, then `-D_FORTIFY_SOURCE=0` on macOS only, then `--clang_version=`. These bypass `macro_refusal`.
- **Include directories** [read]: `:499` and `:564-576`, from configure-time constants (`src/driver/tool_paths.h.in:13-15`).

What `-mbmi2` has to change:

| Place | Change |
|---|---|
| `Args` (`:83`), `kUsage` (`:61`), `parse_args` (before `:326`) | A closed table of flag to macro. Refuse on a host that is not x86-64. |
| `build_edg_command` (`:504`) | Push `-D__BMI2__=1` beside `__CERASTES__`, before the user's options. |
| `VerifyConfig`, set at `:743-756` | A new field, so the encoder can refuse an intrinsic whose feature is off. |
| `is_program_defined`, `src/backend/macro_channel.cpp:100-103` | Only `__CERASTES__` is exempt. A system header that expands `__BMI2__` outside `#if` would give `program_macro_in_system_file` with no position. I grepped glibc, libc++ and clang 21's headers: none does (only a comment, `adxintrin.h:37`). |
| `po.note` (`:918-928`) | If the success line should name the flags. |

## 2. Predefined macros

- **Read at run time** [read]: `$EDG_BASE/lib/predefined_macros.txt`, EDG `src/macro.c:12258-12333`, called at `:13356`. The driver sets `EDG_BASE` at `verify_main.cpp:365`. `scripts/bootstrap.sh:281` names the base `bases/docker/dev-env/clang` on Linux.
- **Origin** [read]: the file is checked into EDG, made by `make_predef_macro_table` from Fedora clang 21.1.6. It is not made from the installed clang.
- **Variation by option** [read]: each line has a mode label (`clang`, `clang_c`, `clang_cpp`, `strict`, `cpp`, `all`…). There is no instruction-set mode, and adding one needs a fork change. The only route without one is `-D`.
- **Baseline** [read]: it defines `__SSE2__` and `__x86_64__` (lines 333, 461) and none of the seven feature macros.
- **What the flags define** [measured, clang 21.1.8 and gcc 16, C23]: each flag adds exactly one macro with value `1`, and nothing else changes. They are `__ADX__`, `__BMI__`, `__BMI2__`, `__LZCNT__`, `__POPCNT__`, `__RDRND__` and `__RDSEED__`.

## 3. The two readings and configuration macros

- **No real compiler runs** [read]. The readings are cerastes's own executable run twice with `--cerastes_preprocess annotated|erased` (`src/driver/two_readings.h:4-8`; `spawn`, `two_readings.cpp:1104-1179`).
- **Flags propagate by themselves** [read]. The readings use a copy of the run's own command line (`verify_main.cpp:710`, `two_readings.cpp:1086`), as does the pragma gate (`verify_main.cpp:901-903`). A `-D` pushed in `build_edg_command` reaches all of them.
- **Instruction-set macros are off the list** [read]. Record 0011, item 4: "the feature-test macros (…: group F) and the instruction-set macros (`__SSE4_2__`, `__AVX2__`, ...: group G), both left to M8 by the owner (question 672 (ii))". `internal/questions.md:3118-3119`: "(ii) groups F (`__cpp_*`, `__cpp_lib_*`) and G (instruction-set macros) later, as stated residuals".
- **Pinned** [read]: `src/driver/selftest.cpp:1586-1617` asserts that `__x86_64__`, `__SSE4_2__` and `__AVX2__` are not listed.
- **Today** [inferred]: `#ifdef __BMI2__` in a verified file is accepted and silently reads as false. `#if defined(__x86_64__)` is accepted and true.

## 4. Attributes

- **`target("bmi2")` on a user's function is refused** [read, not run]: `unsupported_attribute`.
  - The allow-list (`src/backend/encode.cpp:67-75`) lacks it, and `check_attributes` rejects at `:6586-6588`.
  - EDG knows the attribute (`src/attribute.c:366`, kind `ak_target`), so the tag is not `unrecognized_attribute`.
- **Attributes in system headers are exempt** [read]: `encode.cpp:6559-6562` skips entries positioned there; the events gate does the same (`src/backend/pp_events.cpp:314-317`). Record 0046 item 7 (`:205-215`): "held to the allow-list unless it is written in a system file".
- **Reading `target` from the IL** [read]:
  - It is a known kind. Its arguments are `aak_raw_token`, and the token text includes the quotes: `"bmi2"` (EDG `attribute.c:10801-10815`).
  - Unknown attributes are kept as `ak_unrecognized` with name and raw tokens (`RECORD_UNRECOGNIZED_ATTRIBUTES=1`, `cmake/EdgFrontEnd.cmake:56`; EDG `attribute.c:4500-4504`).
  - In C it should be on `r->source_corresp.attributes` [inferred]. In C++ it is not on the routine a call names (item 5).

## 5. Identifying a system header's intrinsic

**Helpers** [read]:

| Helper | Meaning |
|---|---|
| `in_library_file` (`src/backend/il_query.cpp:177`) | vlibc's shim directory (and the fixture) |
| `!in_verified_file(p)` (`:121-153`) | Platform directories, `<cerastes.h>`, the system fixture, or no position |
| `is_system_file` (`src/backend/verify_config.cpp:155-188`) | Excludes library directories but includes `<cerastes.h>` |

No helper means "platform only". The test has to be built [inferred]:

- `body_scope(r)` has a block with `position.seq != 0`, and that file is under `verify_config().system_dirs`. That excludes `cerastes_header` and library files; exclude the system fixture too.
- `has_internal_linkage_or_inline(r)` (`encode.cpp:50873`).
- Not a class member or template.
- The exact name and exact type list.

`verified_body` (`:7009`) returns null for these functions, so it cannot be the test. A directory also given with `-I` leaves `system_dirs` (`verify_config.cpp:69-125`), which fails closed.

**The C++ trap** [read, except where marked]:

- clang mode sets `gnu_version = 40800` (EDG `cmd_line.c:5350-5353`), and Linux builds have `GNU_FUNCTION_MULTIVERSIONING=1` (`cmake/macro-conf/support/platform/linux/base.cmakedef:28`).
- For a C++ function with `target` outside `extern "C"`, `decls.c:10767-10813` makes two routines:
  - a representative, with `is_ifunc = TRUE` (`attribute.c:10898-10901`);
  - a target-specific version, which carries the attribute (`decls.c:11022-11027` does not copy `ak_target` back).
- A call names the representative, and the body hangs on `gnu_extra_info->mv_info.representative.targeted_versions` [inferred].
- cerastes then refuses the call: `redirection`, `encode.cpp:36421-36424`, "an ifunc". So a user's contract does not help there either [inferred].
- Not affected: `_addcarry_u64`, `_subborrow_u64`, `_lzcnt_u64` and `__tzcnt_u64`. They have no `target` in clang 21, and the first two are in `extern "C"`.

**A user's redeclaration with a contract today** [read]: `callee_for_call` → `bodiless_callee_usable` (`:39582`) → `routine_has_contract` (`:39441`) → `function_of`, `:10482-10487`:

```cpp
f->trusted_reason = in_verified_file(decl) ? (…)
                        : "trusted, never verified: declared in a system file";
```

- `_tzcnt_u64` is a macro for `__tzcnt_u64`. A user declaration of any name starting `__` is refused (`reject_reserved_name`, `:36089-36193`). So `__tzcnt_u64` and `__rdtsc` cannot be given a contract this way today.
- `__rdtsc` is a front-end builtin with no position (EDG `builtin_defs.h:174125`), so it needs its own rule.

**Order in `Encoder::call`** [read]: spec routines, then `heap_shape_of` (`:31756`), then `callee_for_call` (`:31760`). A table placed beside `heap_shape_of` wins silently over a program's contract. The contract must therefore be refused explicitly.

**Precedent for refusing** [read]:

- `check_reserved_library` (`:37918`), called from the run loop at `:52280`, reports `annotation_reserved_library` and fills `reserved_rejected_`.
- Its names come from `vlibc_reserved` (`:113`) over `vlibc_names.inc`. That file is generated at configure time by `scripts/vlibc_contracts.py names` from vlibc's shim headers (`src/backend/CMakeLists.txt`).
- Intrinsics need their own table. `is_library_routine` (`:35939`) also requires external linkage in C, which `static __inline` functions lack.

## 6. Temporaries in an expression

Two mechanisms exist; both use `Function::new_local` (`src/vir/vir.h:1374`). An `AssignE` target must be declared and visible, and the node may be reachable only once (`src/vir/check.cpp:11483-11518`).

- **`cx_.pending_decls`** (item 11, record 0076 items 17 and 20). It is flushed only for:
  - a declaration's initializer (`encode.cpp:43176`);
  - an assignment to a local (`:46324`);
  - an expression statement (`:46410`);
  - `return` (`:46947`);
  - `check` and `fold` (`:41619`, `:40237`).

  A store `*p = f(…)` does not flush (`:46300-46320`), and I saw no flush for `if` or loop conditions. A leftover is an internal error, exit 3 (`:48097-48112`).
- **`cx_.literal_pending`**, for compound literals. This is the better precedent: `new_local`, then `comma(store_expr(…), …)` (`:33604-33627`). `child_statement` declares the local without an initializer before the enclosing statement (`:48077-48093`).

**Sequencing trap** [read]: the checker pairs a call's arguments as unsequenced (`check.cpp:15544-15555`) but not the two sides of a `Comma` (`:15514`). An inline `Comma` expansion of `_mulx_u64(x++, y, &t[x])` would hide undefined behaviour.

**Recommendation: a synthesized trusted `vir::Function`** called through `call_arguments` (`encode.cpp:31793`). Arguments are then evaluated once and paired. Precedents are `fn_dispatcher` (`:30885-30933`) and `heap_view` (`:38171-38291`). The out-parameter needs:

- An `Owns` atom over the `Formal` in both `requires` and `ensures`.
- `params[k].init = InitMarker::MustInit`.
- `trusted_reason`, which is mandatory for a function without a body (`vir.h:1315`).
- Atom numbers. `finish_atoms(f)` (`:28279`) numbers `requires` atoms from 0 (`:28409`) and pairs `ensures` atoms by kind and place (`:28554-28618`). It takes only a `vir::Function`; otherwise pass amount `0` to `b_.atom` (`vir.h:2306`).
- `check_marker_atoms` (`:8385`) works from `markers_[routine]`, so it never sees a synthesized function.

## 7. The harness

**`cerastes verify` lane** [read]:

- `VERIFY_OPTIONS_ALLOWED` (`scripts/run_tests.py:401`), enforced in the header parser at `:740-758`.
- `verify_command` (`:2169`), `regen_vpr.py:99`, `rejections.py:142` and `mutate.py:2396` forward the options already.
- `native_command` (`:2372`) and its caller `run_native` (`:2508`) do not. `native-ok` tests need `-mbmi2` added there.
- Pins in `scripts/test_run_tests.py`: `:16659-16660` and `:16734-16735` (list equality), `:11542`, `:11656`, `:11665`, `:17037-17039` (exact native words), `:23773-23783` (driver words).
- Text: `tests/README.md:394-425`.

**`run_contracts.py`** [read]:

- `run-contracts-flags:` accepts any words but replaces the standard flags, and is refused unless every verdict is `refused` (`:177-178`; self-tests `test_run_contracts.py:162-165`, `:204-208`). A run with `ok` and `-mbmi2` needs a new additive line in `parse_plan` and `TestPlan`, passed as `extra` through `Lane.check` to `compile_command` (`:239`).
- There is no platform skip in `default_tests`, `test_problems` or `run_lane`. Only the sweep honours `platform:` (`:477`), and `sweep_extra` (`:481`) would need the `-m` options too.

## 8. CI

- **Architectures** [read]:
  - Linux x86-64, asserted at `scripts/ci-linux.sh:25,69`.
  - Windows through WSL 2 on x86-64 (`ci-wsl.sh:21,55`).
  - macOS arm64.
  - `scripts/bootstrap.sh:50-73` accepts only `Darwin-arm64` and `Linux-x86_64`.
- **No skip by architecture exists.** `HOST_PLATFORM` is by OS (`run_tests.py:413`). `platform: linux` therefore implies x86-64 today, and `tests/README.md:486-489` already uses it for an x86 register name.
- **The macOS profile has GCC 16** (`scripts/ci_toolchains.toml`), so x86 files in `tests/run_contracts/` would be attempted there.

## Surprises and silent traps

1. **C++ multiversioning** (item 5). Spike the four affected names in C++ before the plan rests on them. Include a user redeclaration without `target`; I could not settle its effect by reading.
2. **EDG does not enforce features.** I found no check that refuses `_pdep_u64` without `-mbmi2`. The refusal must be cerastes's own.
3. **The compilers disagree on required flags** [read from headers]. clang 21 gives `_lzcnt_u64` and `__tzcnt_u64` no `target`. gcc 16 puts them under `target("lzcnt")` and `target("bmi")`. Require the union, or gcc `native-ok` runs fail.
4. **`#undef __BMI2__`** in a verified file would not be `annotation_macro_changed`, unlike `#undef __SSE2__`. A `-D` macro is not `is_predefined` (`annotation_checks.cpp:1942-1950`).
5. **The residual of question 672 narrows but stays.** With `-mbmi2`, `#ifdef __BMI2__` agrees with that build. Without it, a program built natively with `-mbmi2` or `-march=native` still differs silently.
6. **Calls folded to constants.** Most of these functions are `constexpr` in C++, and comments (`encode.cpp:20283`, `:21135`) say `call` rejects calls the front end folded. Test an intrinsic with constant arguments.
