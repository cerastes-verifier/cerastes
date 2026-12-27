# 0043 — `__builtin_wmemcmp`, `__builtin_wcscmp` and `__builtin_wcsncmp` in a constant expression compare `wchar_t` as unsigned

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half A (2026-12-27, Audit X, beside 0036). Reproduced on unmodified upstream
  `6c9d69db9f` (`main`, 2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

Where `wchar_t` is signed (Linux x86-64), the wide comparison builtins give the wrong sign for a negative element: the
elements are compared as unsigned values. C compares the values of the `wchar_t` elements.

## Reproducer

```c++
constexpr wchar_t a[] = {-1, 0}, b[] = {1, 0};
static_assert(__builtin_wmemcmp(a, b, 1) < 0, "wmemcmp");
static_assert(__builtin_wcscmp(a, b) < 0, "wcscmp");
static_assert(__builtin_wcsncmp(a, b, 1) < 0, "wcsncmp");
```

Command: `cpfe --c++20 x.cpp`.

**Actual:** three errors, "static assertion failed"; each comparison is 1.

**Expected:** no error; Clang 21 accepts the file.

## Confirmation

The run above. `do_constexpr_builtin_strcmp` in `src/interpret.c` (line 12904 at the fork's `9a224d16f2`) compares the
elements as unsigned, which is right for the narrow functions alone.

## Impact on cerastes

`std::wstring_view(a).compare(std::wstring_view(b))` is 1 in the front end and -1 in the binaries of g++ and clang. cerastes
refuses calls of the library in a constant, so no program verifies with the value; a session that takes such calls back must
not trust it (`internal/notes/m6-m7.md`).
