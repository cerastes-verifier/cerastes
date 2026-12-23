# 0030 — A lambda in a concept that names a parameter of the requires-expression makes the concept false, and code generation crashes

- **Labels:** `bug`
- **Found:** cerastes M5b session 1. Reproduced on unmodified upstream `6c9d69db9f` (`main`, 2026-12-23) by M5b
  session 2, `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

A concept whose definition holds a lambda that names a parameter of the enclosing requires-expression (in an
unevaluated operand) evaluates to `false` when it should be `true`, so a template constrained by it is not viable and
another overload is called. With code generation the front end stops with an internal error.

## Reproducer

```c++
template<class U> concept KL = requires(U a) {
    requires [] { return sizeof(decltype(a)) > 0; }();
};
static_assert(KL<int>);
```

Command: `cpfe --c++20 --no_code_gen --no_wrap_diagnostics cl.cpp` (`EDG_BASE=bases/docker/dev-env/gcc`).

**Actual:**

```
"cl.cpp", line 4: error: static assertion failed
  static_assert(KL<int>);
  ^
```

**Expected:** no diagnostic, as with `g++ -std=c++20` (15.2.0) and `clang++ -std=c++20` (21.1.8).

With an overload:

```c++
template<class U> concept KL = requires(U a) {
    requires [] { return sizeof(decltype(a)) > 0; }();
};
int pick(...) { return 1; }
template<KL T> int pick(T) { return 2; }
int main() { return pick(0); }
```

`cpfe --c++20 --instantiate=used clrun.cpp`: `internal error: assertion failed: lower_expr: bad kind (lower_il.c,
line 17446 in lower_expr_full)`. GCC's and Clang's programs return 2.

## Confirmation

Upstream `6c9d69db9f`: the first program fails with `--c++20`, `--c++23`, `--c++20 --g++`, `--c++20 --clang` and
`--c++20 --microsoft`; `static_assert(!KL<int>)` and `static_assert(pick(0) == 1)` are accepted (GCC and Clang reject
both). The same requirement without the lambda, a lambda that names a template parameter only, and the same
requires-expression written in the body of a function template are right.

## Suggested fix

Not investigated.

## Impact on cerastes

None today: cerastes refuses concepts (templates) and concept-ids. M5's refusal of concept-ids stays until this is
fixed.
