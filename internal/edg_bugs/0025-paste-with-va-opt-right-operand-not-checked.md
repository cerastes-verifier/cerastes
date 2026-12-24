# 0025 — A `##` whose right operand is `__VA_OPT__(...)` is never diagnosed when it does not form a valid token

- **Labels:** `bug`
- **Found:** cerastes M4.5f3 (Audit G5: a paste through `__VA_OPT__` raises no diagnostic 1665). Reproduced on
  unmodified upstream `6c9d69db9f` (`main`, 2026-12-23) by M5b session 2, `linux-clang-debug` preset, clang 21,
  `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

In the modes that check concatenations (GNU, Clang, strict, or `--check_concatenations`), a `##` whose result is not a
single preprocessing token gets the diagnostic "concatenation with … does not create a valid token" (a warning, an
error with `--strict`). When the right operand of the `##` is `__VA_OPT__(...)`, no diagnostic is given in any mode:
the joined text is lexed again and silently becomes several tokens. GCC and Clang reject the program.

## Reproducer

```c
#define NEG(...) - ## __VA_OPT__(1)
#define CTL(a, b) a ## b
int v[NEG(x) == -1 ? 1 : -1];
```

Command: `cpfe --c23 --gcc --no_code_gen --no_wrap_diagnostics paste.c`, the same with `--strict` instead of `--gcc`
(`EDG_BASE=bases/docker/dev-env/gcc`).

**Actual:** no diagnostic, exit 0, with `--gcc` and with `--strict`. The plain form of the same paste is diagnosed
(line 3 replaced by `int v[CTL(-, 1) == -1 ? 1 : -1];`):

```
"control.c", line 3: warning: concatenation with "1" in macro "CTL" does not create a valid token
  int v[CTL(-, 1) == -1 ? 1 : -1];
        ^
```

(with `--strict` the same text as an error).

**Expected:** a diagnostic for line 3, as for the plain form. `gcc -std=c23` (15.2.0): `error: pasting "-" and "1"
does not give a valid preprocessing token`. `clang -std=c23` (21.1.8): `error: pasting formed '-1', an invalid
preprocessing token`.

## Confirmation

Upstream `6c9d69db9f`: `--c23 --gcc`, `--c23 --clang --clang_version=210108`, `--c23 --strict`, `--c++20 --g++`,
`--c++20 --strict` and `--c++23 --strict` all accept the file silently; the control is diagnosed in each of them. The
mirrored form `__VA_OPT__(x) ## +` is diagnosed. The default modes (no GNU, Clang or strict mode) check no
concatenation at all (`DEFAULT_CHECK_CONCATENATIONS` is FALSE), so they are not part of this.

In C++, the text that is lexed again can be a raw string literal: `X ## __VA_OPT__(R"x(") _Pragma("push_macro(\"N\")")
) Q ")x")`, with `XR` and `Q` defined as `EAT(` (`#define EAT(...)`), runs the `_Pragma` that was
inside the raw string, silently; with the plain paste `CAT(X, R"x(…)x")` the warning appears.

## Suggested fix

The concatenation record is made in the section loop of the macro expansion (`src/macro.c` near line 8267) only when
the section after a `##` copies text. The `rt_optional_text` section (the start of `__VA_OPT__`, near line 7924)
copies none, and the end of the loop then resets `prev_section_is_paste` and `prev_sect_len` (near lines 8278 to
8283), so the first section inside `__VA_OPT__` is not seen as the right operand. Keep the paste state across a
`__VA_OPT__` section whose operand is not skipped (and do not carry it past an operand that contributes no text).
Not built or tested.

## Impact on cerastes

The raw-string form could run a `_Pragma` that no other compiler runs (a wrong program verified). cerastes's own scan
of the source refuses the shape (record 0074 item 18; test `annotations/negative/pp_vaopt_raw_pragma.cpp`).
