# edg-fork-m, report 2 (2026-12-24 04:46Z): the measure at c0ad499c44

## Outcome
1. **One refusal of the fork does not fire in the 32-bit (i686) build: a defect of the rule.** `pp_value_wraps` is silent for a signed left shift into the sign bit: `#if (1 << 63) < 0` and `(3 << 62) < 0`. Needs your decision (fix proposed below). cerastes's configuration is not affected [I, from its macros].
2. **One crash, `legacy` only**, fail closed: internal error for a ghost statement that calls a `constexpr` spec-only function.
3. **Every other wrong outcome is the test not fitting the configuration** (a size, a missing feature, a mode, or the C++ generator), as far as traced; two macro attributions are not bisected.
4. `cmp_run.py`'s chains agree with `edgy` on all ten configurations: new = `edgy`'s `+` lines, 0 vanished = 0 `-` lines [R]. No `REQUIREMENTS NOT MET` line is missing.
Nothing of ours runs on the box (other people's `drone-*` containers started there about 04:43Z).

## Wrong outcomes (fork tests only; every mismatching `GH-*` case is a fork test)

### 1. Rule: the shift (8 cases each in `edg_x86_32`, `_cp`)
`GH-pp-wrap-c` `fn` 1-4 (line 68) and `GH-pp-wrap` `fn` 1-4 (line 37). The harness shows `FAIL(REGEX)`: the file is still refused by its other lines, but that line draws no diagnostic.
- [R] i686 `cpfe`, `--c23 --diag_error=pp_value_wraps`: `(1 << 63) < 0` is true with no diagnostic; `(3 << 62) < 0` likewise. `3 << 63`, `3u << 63`, `*`, `+`, `-`, negate and `INT64_MIN / -1` are all reported. The local x86-64 build reports all of them.
- Cause [R, `folding.c` `integer_operation_wraps`, `eok_shiftl`; `targ_def.h`]: the check relies on `an_integer_value` being wider than the result type. Without `__int128` (i686, `MAX_SIZEOF_LARGEST_INTEGER` 8) the shifted bit lands in the sign bit, no bit is lost and the value is "in range".
- cerastes: `INT128_EXTENSIONS_ALLOWED` 1 in the stock `cmake_defines.h` and `edg_config` does not override it, so 128 bits, reported. Not run through cerastes's own front end (`$W/build` is older than the diagnostic). macOS arm64: [I] the same.
- **Proposed fix** (I would take it): for a signed left operand, also report when the shifted value is negative. A few lines; harmless with 128 bits. Its test exists (the eight cases above), but it fails on the parent only in a 32-bit build, so it is verified on the box (`run2.sh M-32`, about 2 minutes).

### 2. `fn` accepted: `legacy` 16, `legacy_cp` 15. Test (mode)
`GH-first-decl` 12, 19; `GH-postfunc-subst-error` 21 (not in `_cp`); `GH-reg-account` 4; `GH-reg-err` 17; `GH-typedef-fn-err` 8; `GH-typedef-ptr-redecl-dep-err` 1-7, 9-11.
- Cause: **`DEFAULT_SUN_COMPATIBILITY=1`** (`support/ci-variants/legacy`): Sun mode, template definitions are not scanned.
- [R] with the `legacy` binary, every one of the 16 is refused again under `--no_sun`; `GH-first-decl` 12 and 19 also reproduce on the local x86-64 build with `--sun` or `--no_parse_templates`.
- cerastes: `DEFAULT_SUN_COMPATIBILITY` 0. **Not the same value.**

### 3. `fp` refused
| cases | configurations | cause (macro) | cerastes |
|---|---|---|---|
| `GH-lambda-template-param` 1, 2; `GH-generic-lambda-substitution` 8 | 32, 32_cp | `TARG_SIZEOF_LONG` 4: the test's constraint or assert needs 8 [R errors; 8's reason I] | 8, differs |
| `GH-spec-only-implicit-ok` 2 | 32, 32_cp | `size_t` is `unsigned int`; the test declares `operator new(unsigned long, ...)` | differs |
| `GH-pp-wrap-ok` 1, 2, 3, 5 | 32, 32_cp | no `__int128`: `18446744073709551616u` in `#if` is "integer constant is too large" | has int128 |
| `GH-macos-vector-types` 1 | macos, windows (both pairs) | `GNU_VECTOR_TYPES_ALLOWED=0` | 1, differs |
| `GH-generic-lambda-substitution` 1, 2, 4, 6, 8 | variants_cp, legacy_cp | `cpfe` accepts [R]; the generated C++ is refused by the second pass. Macro **not bisected** | no code generator (`BACK_END_IS_CP_GEN_BE` 0) |
| `GH-pp-events`, `-c`, `-chain`, `-chain-c` (10) | variants_cp | the second pass: `missing closing parenthesis for __VA_OPT__` in a generated `#define`; **`RECORD_MACROS_IN_IL=1`** | **same value 1**, see below |

### 4. Crash: `legacy` 1, `GH-spec-only-constexpr-ok` 2
`internal error: assertion failed at: "lower_name.c" ... mangled_encoding_for_function_type`, exit 134, also under `--no_sun`.
- [R] with the `legacy` binary: the same code without `ghost` compiles; the unused spec-only `constexpr` function compiles; a non-`constexpr` one called from the ghost statement compiles; the `constexpr` one called from it aborts. So it needs the fork's spec-only code.
- Macro: a `legacy` one, **not bisected** (`IA64_ABI=0` alone is not enough: `windows_like` has it and passes).
- cerastes: `IA64_ABI` 1, `DO_IL_LOWERING` 0. [R] the same shape with `cerastes::ghost` through cerastes's front end (build in `$W`) gives no internal error; cerastes refuses a `constexpr` lemma anyway.

## One finding for the pin move (not a fork rule)
The IL's macro record of `#define VA(...) 0 __VA_OPT__(+ __COUNTER__)` has the text `#define VA(__VA_ARGS__...) 0 __VA_OPT__(+ __COUNTER__`, **without the last `)`**, in cerastes's configuration too [R: `cerastes-fe.sh --il_display`, the build in `$W`]. cerastes reads this text in `gnu_comma_form` (`annotation_checks.cpp` 5532). A lost closing parenthesis at the very end cannot hide a `, ## __VA_ARGS__` [I]. Probably upstream EDG (not checked on unmodified upstream); not chased.

## Counts
The table per configuration and the upstream to-do paragraph: `$S/m/upstream-section.md`. Fork tests' cases run: 1502 in each plain configuration, 1310 in each `_cp` (228 and 199 test files with an archive).

## How, and what was not run
- `runs/M-{32,macos-like,windows-like,variants,legacy}` on the box, `changes/GH`, 48 jobs, 04:34:17Z to 04:38Z; comparison `$S/m/measure_cmp.py`; probes with the built variant binaries in EDG's container (`cerastes-edg-m5b-probe-*`), 04:40Z to 04:44Z. Rows and probe output: `$S/m/measure-rows.json`, `$S/m/probe.out`.
- The 64-bit pair was not rerun: the control is session 2's run T6 (same sources, 0 differences).
- Not judged: the 87 output-only mismatches beyond their count; the IL-listing regexes beyond "exit status right".
- At the final tip only this session's new tests are to be measured again, as you said.
