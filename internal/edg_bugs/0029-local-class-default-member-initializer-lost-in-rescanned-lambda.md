# 0029 — The default member initializers of a local class in a lambda that is rescanned for a template instance are lost

- **Labels:** `bug`
- **Found:** cerastes M5b session 1. Reproduced on unmodified upstream `6c9d69db9f` (`main`, 2026-12-23) by M5b
  session 2, `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

A lambda in the declaration of a function template is scanned again for an instance. A class defined in its body loses
its default member initializers in that copy: the member is not initialized, at compile time and at run time, with no
diagnostic but a "used before its value is set" warning. Overload resolution then picks another function.

## Reproducer

```c++
template<class T>
    requires ([] { struct L { int v = 7; }; return L().v; }() == 7)
constexpr int f(T) { return 1; }
constexpr int f(...) { return 2; }
static_assert(f(0) == 1);
```

Command: `cpfe --c++20 --no_code_gen --no_wrap_diagnostics lc.cpp` (`EDG_BASE=bases/docker/dev-env/gcc`).

**Actual:**

```
"lc.cpp", line 5: error: static assertion failed
  static_assert(f(0) == 1);
  ^
"lc.cpp", line 5: note: the final comparison was 2 == 1
  static_assert(f(0) == 1);
                     ^
```

**Expected:** no diagnostic, as with `g++ -std=c++20` (15.2.0) and `clang++ -std=c++20` (21.1.8).

The run time form (accepted by Clang; GCC rejects a class defined there):

```c++
template<class T, class R = decltype([] { struct L { int v = 7; }; return L{}; }())>
int g(T) { R r; return r.v; }
int main() { return g(1); }
```

`cpfe --c++20 --instantiate=used lcrun.cpp` warns `variable "r" is used before its value is set`; the generated C
declares the object and reads `r.v` without any initialization (built with gcc it returned 0; Clang's program
returns 7).

## Confirmation

Upstream `6c9d69db9f`: `static_assert(f(0) == 2)` in the place of line 5 is accepted with `--c++20`, `--c++23`,
`--c++20 --g++ --gnu_version=150200`, `--c++20 --clang --clang_version=210108` and `--c++20 --microsoft`. A `constexpr
L() : v(7) {}` in the place of the default member initializer is right, and so is the same lambda outside a template.

## Suggested fix

Not investigated. The rescan of the lambda (`copy_template_param_lambda_expr`, `il.c`) does not seem to run the
deferred scan of the default member initializers of a class defined in the body.

## Impact on cerastes

None: cerastes verifies no template. **M5 must not accept a contract's lambda with a local class in a template until
this is fixed** (a wrong value in a contract).
