# 0028 — A requires-expression that should be false, in a lambda that is rescanned for a template instance, is not false

- **Labels:** `bug`
- **Found:** cerastes M5b session 1. Reproduced on unmodified upstream `6c9d69db9f` (`main`, 2026-12-23) by M5b
  session 2, `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

A lambda in the declaration of a function template (a trailing return type, a default template argument, a
requires-clause) is scanned again when template arguments are substituted. A requires-expression in it whose
requirement is not satisfied then does not yield `false`: in a `static_assert`, an `if constexpr` or a `constexpr
bool` it behaves as an erroneous value (the assertion fails for `b` and for `!b`), and as a template argument it has
been seen as `true`, so an invalid program is accepted. A satisfied requires-expression is right.

## Reproducer

```c++
template<class T> auto f(T) -> decltype([] {
    static_assert(!requires { typename T::nope; });   // int::nope does not exist
    return 1;
}());

int u() { return f(1); }
```

and, the accepted invalid program:

```c++
template<bool B> struct X { static constexpr bool value = B; };
template<class T, class R = decltype([] { return X<requires(T t) { t.nope(); }>{}; }())>
R f(T) { return {}; }
static_assert(decltype(f(1))::value);                 // must fail: int has no nope()
```

Command: `cpfe --c++20 --no_code_gen --no_wrap_diagnostics rq.cpp` (`EDG_BASE=bases/docker/dev-env/gcc`).

**Actual:** the first program:

```
"rq.cpp", line 2: error: static assertion failed
      static_assert(!requires { typename T::nope; });   // int::nope does not exist
      ^
```

The second program: no diagnostic.

**Expected:** the first program is accepted and the second rejected, as `g++ -std=c++20` (15.2.0) and `clang++
-std=c++20` (21.1.8) do (`X<false>::value`).

## Confirmation

Upstream `6c9d69db9f`: the first program fails with `--c++20`, `--c++23`, `--c++20 --strict`, `--c++20 --g++
--gnu_version=150200` and `--c++20 --clang --clang_version=210108`; `--c++20 --microsoft` accepts it. The same
happens in a requires-clause (`template<class T> requires ([] { static_assert(!requires { typename T::nope; });
return true; }()) ...`). In a trailing return type, a `X<requires …>` in the lambda's return gives "template
instantiation resulted in unexpected function type of …". A lambda in the body of a function template, and a
requires-expression in the lambda's own `return` statement, are right.

## Suggested fix

Not investigated. The substitution failure inside a requires-expression seems to be reported as an error of the
rescan instead of making the expression `false`.

## Impact on cerastes

None: cerastes verifies no template. It matters for M5 (contracts of templates), which must not accept a
requires-expression in a lambda until this is fixed.
