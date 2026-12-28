# 0036 — `__builtin_memcmp` in a constant expression has the value of the host's `memcmp`, not -1, 0 or 1

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half A (2026-12-27). Reproduced on unmodified upstream `6c9d69db9f` (`main`,
  2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** fixed on branch `0036`, commit `9e8bb66e3a` on upstream `6c9d69db9f`
- **Upstream issue:** not filed

## Summary

In a constant expression, `__builtin_memcmp` on `void*` operands yields the value that the host's `memcmp` returned, which
is a byte difference on many hosts. `__builtin_strcmp`, `__builtin_strncmp`, the wide forms and the element loop of
`memcmp` itself give -1, 0 or 1. GCC and Clang give -1, 0 or 1 for `__builtin_memcmp` (GCC folds some other calls to a byte
difference: `__builtin_strncmp("ab\xff", "ab\x01", 3)` is 254). The value depends on the machine that
compiles, and code that compares with 1 or -1 (the imported Clang test below) fails.

## Reproducer

```c++
constexpr int lt = __builtin_memcmp("a", "z", 1);
constexpr int gt = __builtin_memcmp("\x80", "\x01", 1);
static_assert(lt == -1, "lt");
static_assert(gt == 1, "gt");
int f() { return lt + gt; }
```

Command: `cpfe --c++20 x.cpp`.

**Actual:** two errors, "static assertion failed with "lt"" with the note "the final comparison was -25 == -1", and
"static assertion failed with "gt"" with "the final comparison was 127 == 1".

**Expected:** no error (g++ 16 and clang 21 accept the file).

## Confirmation

`do_constexpr_builtin_strcmp` in `src/interpret.c`: the `void*` path stores the result of `memcmp` unchanged; the element
loop stores what `cmp_integer_values` gives, which is -1, 0 or 1. The recordings of
`tests/tests/imported/clang/cpp/SemaCXX/constexpr-string.sft.cpp` show the failing comparisons (`131 == 1`, `128 == 1`, 255).

## Fix

Branch `0036`, commit `9e8bb66e3a` "__builtin_memcmp in a constant expression yields -1, 0 or 1": the result of the host's
`memcmp` is reduced to its sign (`src/interpret.c`, `do_constexpr_builtin_strcmp`). Test
`tests/tests/changes/GH-builtin-memcmp-value.sft.cpp` (bytes above 0x7f, equal prefixes, a length of zero, literals of unequal
length). The recordings of the imported `constexpr-string.sft.cpp` lose the eleven static assertions that failed.

## Impact on cerastes

With libc++ `std::string_view("c").compare("a")` is computed through this path: 2 for the front end, 1 in the binaries of
both compilers. cerastes refuses such a call where it can see it; where the expression was dropped (0035) a program was
verified with the wrong value (question 1614).
