# 0042 — An enumerator of a block-scope enumeration whose value is a call of a lambda that captures a constant is an internal error

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half A (2026-12-27, Audit X). Reproduced on unmodified upstream `6c9d69db9f`
  (`main`, 2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

A lambda that captures a `constexpr` local, called in the value of an enumerator in a function, ends in a failed assertion.

## Reproducer

```c++
int g() { constexpr int k = 3; enum { L = [k] { return k * 2; }() }; return L; }
```

Command: `cpfe --c++20 x.cpp` (also `cpfe-cp`).

**Actual:** internal error, assertion failed in `mem_manage.c`, line 1982.

**Expected:** no error.

## Confirmation

The run above. By reading, not shown: the enumerator's constant lies in the file-scope memory region, and the expression that
is recorded for it holds the lambda with its capture, which names a variable of the function.

## Impact on cerastes

None: cerastes refuses every lambda in verified code. Its front end accepts the program; the IL then holds a pointer from a
file-scope entry into the function's memory.
