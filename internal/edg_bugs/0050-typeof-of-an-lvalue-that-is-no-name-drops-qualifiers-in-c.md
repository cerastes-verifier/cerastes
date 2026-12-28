# 0050 — In C with GNU or Clang emulation, `__typeof__` of an lvalue that is no plain name drops `const` and `volatile`

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half B (2026-12-28), question 2026 (record 0084 C7). Reproduced on unmodified upstream
  `6c9d69db9f` (`main`, 2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open
- **Upstream issue:** not filed

## Summary

In C (`--gcc` or `--clang` emulation), `__typeof__(e)` and `typeof(e)` remove the qualifiers of the type unless `e` is the name of
a variable. GCC 16 and Clang 21 keep them for a dereference, an array element, a member and a compound literal. A program then has
another type than with both compilers, without a diagnostic: the object declared with it can be written, and `_Generic` selects
another association.

## Reproducer

```c
const int ci = 1;
const int *p = &ci;
volatile int *vp;
const int ca[2];
struct S { const int k; int m; };
const struct S cs;
struct S sf(void);

#define SAME(e, T) _Generic((__typeof__(e) *)0, T *: 1, default: 0)
_Static_assert(SAME(ci, const int), "a plain name");
_Static_assert(SAME((ci), const int), "a name in parentheses");
_Static_assert(SAME(*p, const int), "a dereference");
_Static_assert(SAME(*vp, volatile int), "a volatile dereference");
_Static_assert(SAME(ca[0], const int), "an element");
_Static_assert(SAME(cs.m, const int), "a member of a const structure");
_Static_assert(SAME(cs.k, const int), "a const member");
_Static_assert(SAME(sf().k, const int), "a const member of a returned structure");
_Static_assert(SAME((const int){0}, const int), "a compound literal");
```

Command: `cpfe --c23 --clang --clang_version=210000 ty.c` (the same with `--gcc --gnu_version=160000`, with `--c17`, and with the
keyword `typeof` in C23).

**Actual:** the assertions from "a dereference" on fail (seven errors); the first two hold. With `__typeof__(*p) x = 0; x = 1;`
in a function there is no diagnostic.

**Expected:** no diagnostic for the assertions, as `gcc-16 -std=c23` and `clang-21 -std=c23`; for the assignment an error, as
both (`assignment of read-only variable`).

## Confirmation

The assertions above, on the upstream build named in the header. The place is `scan_typeof_operator` (`src/expr.c`, about line
19450 at that commit): in `gcc_mode`, `if (!operand_is_lvalue_for_variable(&operand, &var))` the result is
`make_unqualified_type(result)`; the comment says "In GNU C mode (but not in GNU C++ mode) top-level cv-qualifiers are ignored if
the argument of typeof is an expression more complex than a simple variable". Without an emulation (`--c23`, `typeof`) the same
assertions hold.

## Suggested fix

Keep the qualifiers of an lvalue operand (not only of a variable), and of a member of a structure that is returned by value.
Where a compiler version that is emulated dropped them, the test can follow the version. A test: the reproducer in both
emulations, with a cast (`(const int)i`: `int` in both compilers) as the case that stays unqualified.

## Impact on cerastes

**Unsound**: `__typeof__(*p) x` over a `const int *p` is a `const` object in the compiled program and a mutable one for the front
end. cerastes refuses an operand whose node has a qualifier that the type lacks (record 0084 C7, C only).
