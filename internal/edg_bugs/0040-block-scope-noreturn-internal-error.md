# 0040 — A `_Noreturn` declaration at block scope is an internal error in builds with source sequence lists

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half A (2026-12-27), beside 0037. Reproduced on unmodified upstream `6c9d69db9f`
  (`main`, 2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** open, not fixed
- **Upstream issue:** not filed

## Summary

In the C++-generating build (`cpfe-cp`), which generates source sequence lists, a block-scope function declaration with
`_Noreturn` fails an assertion, also with one declarator.

## Reproducer

```c
int t(void) { _Noreturn void k(void); k(); }
```

Command: `cpfe-cp --c11 x.c`.

**Actual:** `assertion failed at: "mem_manage.c", line 1982 in expensive_il_entry_prefix_of`.

**Expected:** no error, as from `cpfe`, GCC and Clang.

## Confirmation

The run above. By reading, not shown: the position entry of the specifier is allocated in the function's memory region and
hung on a source sequence entry of the file scope (`apply_c11_noreturn`, `src/decl_spec.c`).

## Suggested fix

Allocate the entry's copy in the region of the entry that it is hung on.

## Impact on cerastes

None known. cerastes's configuration generates source sequence lists too (record 0024 item 1), but its front end accepts the
program (run at the pin `9a224d16f2`): the failing check is not reached there.
