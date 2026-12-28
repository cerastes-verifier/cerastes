# 0037 — `_Noreturn` on a declaration with two function declarators crashes the front end

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half A (2026-12-27). Reproduced on unmodified upstream `6c9d69db9f` (`main`,
  2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** fixed on branch `0037`, commit `c16e22601a` on upstream `6c9d69db9f`
- **Upstream issue:** not filed

## Summary

In C, a declaration with `_Noreturn` that declares two functions crashes with a segmentation fault.

## Reproducer

```c
_Noreturn void f(void), g(void);
```

Command: `cpfe --c23 x.c` (also `--c11`).

**Actual:** `Segmentation fault (core dumped)`.

**Expected:** no diagnostic; both functions do not return. GCC 16 (`-std=c2x`) and Clang 21 (`-std=c23`) accept it. Two
declarations (`_Noreturn void f(void); _Noreturn void g(void);`) are accepted by the front end too.

## Confirmation

`apply_c11_noreturn` in `src/decl_spec.c` runs once for each declarator. It looks for the specifier's position in a linked
list (`epk_noreturn`) and takes it out of the list; for the second declarator the entry is gone, and the loop that looks for
it runs off the end of the list.

## Fix

Branch `0037`, commit `c16e22601a` "Every declarator of a _Noreturn declaration records it, without a crash":
`apply_c11_noreturn` leaves the position entry on the declaration's list for the later declarators and gives each function
a copy of it. The entry is removed only after an error, so a declaration that declares something other than a function is
diagnosed once. Tests `tests/tests/changes/GH-noreturn-declarators{,-error,-il}.sft.c` (C11, C23, GNU and Clang modes, the
IL): all eight cases fail before and pass after. `changes` in both 64-bit configurations: no other difference.

A `_Noreturn` declaration at *block* scope is a second bug, in builds with source sequence lists only:
[0040](0040-block-scope-noreturn-internal-error.md).

## Impact on cerastes

None on soundness: `cerastes verify` ends with the front end's crash. Found while the fork's `noreturn` rules were reviewed
(M5b).
