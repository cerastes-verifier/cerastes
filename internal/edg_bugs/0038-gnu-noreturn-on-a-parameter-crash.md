# 0038 — `[[gnu::noreturn]]` on a parameter crashes the front end; in a type-id a type is read as a routine

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half A (2026-12-27). Reproduced on unmodified upstream `6c9d69db9f` (`main`,
  2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** fixed on branch `0038`, commit `dcbb4a95ba` on upstream `6c9d69db9f`
- **Upstream issue:** not filed

## Summary

`[[gnu::noreturn]]` (the GNU attribute in the standard's spelling) on something that is not a function is handled as if the
entity were a routine. On a parameter the front end crashes, also for a valid program: a parameter of type pointer to
function (`void p([[gnu::noreturn]] void (*cb)(void));`). In a type-id it reads the type's memory as a routine's; what it
does then depends on those bytes: usually nothing shows, and a build with AddressSanitizer reports the read.

## Reproducer

```c++
int k([[gnu::noreturn]] int a);
```

Command: `cpfe --c++20 x.cpp` (also `--c23` on the same text in a `.c` file).

**Actual:** `Segmentation fault (core dumped)`.

**Expected:** a warning that the attribute does not apply, as for `sizeof(int * [[gnu::noreturn]])` ("attribute
"gnu::noreturn" does not apply to non-function type"). GCC 16 and Clang 21 accept the program with a warning
(`-Wattributes`, `-Wignored-attributes`).

## Confirmation

`apply_noreturn_attr` in `src/attribute.c`: the first test rejects a non-routine only for the standard and `__declspec`
forms (`!is_gcc_attribute(ap)`); the second branch is taken for every attribute of family `af_std`, which
`[[gnu::noreturn]]` has, and casts `entity` to `a_routine_ptr` whatever `entity_kind` is. For
`unsigned long n = sizeof(int * [[gnu::noreturn]]);` a debugger shows the branch entered with `entity_kind == iek_type`
and `rp->storage_class` read from the type; the program ends with the ordinary warning.

## Fix

Branch `0038`, commit `dcbb4a95ba` "[[gnu::noreturn]] on a parameter or type no longer reads it as a routine": the branch for
the standard attribute is taken only for a routine; other entities are handled as the `__attribute__` form is (the function
type behind a pointer does not return; anything else is diagnosed). Tests `GH-noreturn-target.sft.cpp` and
`GH-noreturn-target-c.sft.c` under `tests/tests/changes/`: all five cases crash before and pass after; an AddressSanitizer
build is clean on 13 forms. `changes` in both 64-bit configurations: no other difference.

## Impact on cerastes

None on soundness (a crash, or a warning that is right). Found while the fork's attribute rules were reviewed (M5b).
