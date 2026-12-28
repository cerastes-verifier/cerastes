# 0041 — The C++-generating back end aborts on a statement expression in the bound of a cast's type

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half A (2026-12-27), beside 0035. Reproduced on unmodified upstream `6c9d69db9f`
  (`main`, 2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

`cpfe-cp` fails with an internal error when a statement expression that declares a variable stands in the array bound of a
type in an expression.

## Reproducer

```c++
int f(int n) { (void)sizeof(((int (*)[({ int q = 3; q; })])0)[0][0]); return n; }
```

Command: `cpfe-cp --g++ --c++20 x.cpp`.

**Actual:** internal error, "check_for_and_take_source_seq_entry: wrong entry".

**Expected:** no error; `cpfe` accepts the program, and so do GCC and Clang.

## Confirmation

The run above. The cause was not looked for.

## Impact on cerastes

None: cerastes does not generate C++, and it refuses statement expressions.
