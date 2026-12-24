# 0034 — A using-declaration of an overload set makes a hidden friend in the set visible to ordinary lookup

- **Labels:** `bug`
- **Found:** cerastes M5b session 3. Reproduced on unmodified upstream `6c9d69db9f` (`main`, 2026-12-23),
  `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

A friend function that is defined or declared only in a class is found by argument-dependent lookup alone. When its
namespace also declares a function of that name and a using-declaration names it, the front end introduces the friend
too, and the introduced declaration is visible to ordinary lookup. A call through the using-declaration can then select
the friend: a program that is valid is compiled to call another function than the one GCC and Clang call, with no
diagnostic, and a program that is not valid is accepted.

## Reproducer

```c++
namespace N {
struct F { friend constexpr int h(long) { return 1; } };
constexpr int h(char *) { return 3; }
}
namespace M {
constexpr int h(double) { return 2; }
using N::h;
constexpr int g() { return h(1L); }
}
static_assert(M::g() == 2);
```

Command: `cpfe --c++20 --no_code_gen --no_wrap_diagnostics fr.cpp` (`EDG_BASE=bases/docker/dev-env/gcc`).

**Actual:**

```
"fr.cpp", line 10: error: static assertion failed
  static_assert(M::g() == 2);
  ^
```

(`static_assert(M::g() == 1)` is accepted: the friend was called.)

**Expected:** no diagnostic, as with `g++ -std=c++20` (15.2.0) and `clang++ -std=c++20` (21.1.8): the friend is not
a member of the set that the using-declaration introduces ([namespace.udecl], [namespace.memdef]).

A call that no visible function can take is accepted:

```c++
namespace N {
struct F { friend constexpr int h(long) { return 1; } };
constexpr int h(char *) { return 3; }
}
namespace M { using N::h; }
int i = M::h(1L);
```

GCC and Clang reject the call (`long` does not convert to `char *`). EDG rejects `N::h(1L)`, without the
using-declaration.

The same with the using-declaration in a block:

```c++
namespace N {
struct F { friend constexpr int h(long) { return 1; } };
constexpr int h(char *) { return 3; }
}
constexpr int h(double) { return 2; }
constexpr int g() { using N::h; return h(1L); }
static_assert(g() == 2);
```

## Confirmation

Upstream `6c9d69db9f`: the first and third programs fail and the second is accepted, with `--c++20`, `--c++20 --g++`,
`--c++20 --clang` and `--c++20 --clang_version=210108 --no_defer_parse_function_templates --instantiate=used`. GCC and
Clang accept the first and reject the other two.

## Suggested fix

Cause (read from the source, the fix not built): in `src/decls.c`, `nonmember_using_declaration` calls
`create_nonmember_using_declaration` for every symbol of the overload set's list, invisible ones included, and
`make_namespace_projection_symbol` (`src/symbol_tbl.c`), which makes the introduced symbol, does not carry
`is_invisible` over from the symbol it projects. Lookup tests that flag on the symbol it finds. The loop should pass
over a symbol that ordinary lookup does not see.

## Impact on cerastes

None today: cerastes refuses friend declarations. It **binds M7** (friends): with this bug the front end resolves a call
to a function other than the one the binary calls, so the verifier would check the wrong function.
