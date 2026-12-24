# 0033 — A requires-expression evaluated for an instantiation sees functions of an overload set declared after the template

- **Labels:** `bug`
- **Found:** cerastes M5b session 3. Reproduced on unmodified upstream `6c9d69db9f` (`main`, 2026-12-23),
  `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

A name that is used as a function in a requires-expression of a template, and that names two or more functions at the
template's definition, also finds a function of that name declared after the template when the requires-expression is
evaluated for an instantiation. Only argument-dependent lookup may add declarations at that point ([temp.res],
[temp.dep.candidate]). The requires-expression or concept gets the wrong value, silently. With a single function at the
definition the value is right.

## Reproducer

```c++
constexpr int h(long *) { return 1; }
constexpr int h(int *) { return 1; }
template <class T> constexpr bool r(T t) { return requires { h(t); }; }
constexpr int h(double) { return 2; }
static_assert(!r(1.0));
```

Command: `cpfe --c++20 --no_code_gen --no_wrap_diagnostics two.cpp` (`EDG_BASE=bases/docker/dev-env/gcc`).

**Actual:**

```
"two.cpp", line 5: error: static assertion failed
  static_assert(!r(1.0));
  ^
```

**Expected:** no diagnostic, as with `g++ -std=c++20` (15.2.0) and `clang++ -std=c++20` (21.1.8): `h` has no viable
function for a `double` at the point of the template.

The same with a concept:

```c++
constexpr int h(long *) { return 1; }
constexpr int h(int *) { return 1; }
template <class T> concept C = requires(T t) { h(t); };
constexpr int h(double) { return 2; }
static_assert(!C<double>);
```

and with a static data member of a class template:

```c++
namespace N {
constexpr int h(long *) { return 1; }
constexpr int h(int *) { return 1; }
template <class T> struct X { static constexpr bool v = requires(T t) { h(t); }; };
constexpr int h(double) { return 2; }
}
static_assert(!N::X<double>::v);
```

## Confirmation

Upstream `6c9d69db9f`: the first program fails with `--c++20`, `--c++23`, `--c++20 --g++`, `--c++20 --clang`,
`--c++20 --clang_version=210108` and `--c++20 --clang_version=210108 --no_defer_parse_function_templates
--instantiate=used`; the concept and the class-template programs fail with `--c++20` and with the last of those sets.
GCC and Clang accept all three.

Right on the same build:

- the first program without `h(int *)` (one function at the definition), with `--c++20` and with the clang set that
  has `--no_defer_parse_function_templates`. (With `--g++` or `--clang` alone that one-function program fails too:
  the template body's parsing is deferred in those modes, which is emulation behaviour and not this bug.)
- a plain dependent call in the body, `template <class T> constexpr int f(T t) { return h(t); }`, with a better
  match declared later: the later function is not found (all sets above; `--c++20 --microsoft` finds it, as deferred
  parsing does).
- a `decltype(h(t))` trailing return type in SFINAE with the first program's functions: the later function is not
  found.

Noticed beside it, not investigated: with `--c++20 --microsoft` the first program, with one or two functions, is an
internal error (`assertion failed: missing default rescan info`, `exprutil.c`, `get_expr_rescan_info`).

## Suggested fix

Not investigated. The behaviour is that of a rescan that repeats ordinary unqualified lookup, or keeps the overload set
symbol (to which later declarations are added) rather than the functions that were in it at the definition; either way
the set of the definition is what the rescan should use, plus argument-dependent lookup.

## Impact on cerastes

None today: cerastes refuses templates, requires-expressions and concept-ids. It **binds M5**: a concept or a
requires-expression with a wrong value can select another overload or `if constexpr` branch from the one GCC and Clang
build, so M5 must not accept these forms until this is fixed or shown not to reach them. The fork's Part O
(a set of one function of the program and spec-only ones) binds that one function at a template's definition so that
spec-only code cannot create such a set where the program has a single function.
