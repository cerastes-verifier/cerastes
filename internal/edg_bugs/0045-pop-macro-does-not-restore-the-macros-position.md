# 0045 — `#pragma pop_macro` does not restore a macro that was redefined and then undefined, nor its position

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half A (2026-12-27, Audit P). Reproduced on unmodified upstream `6c9d69db9f`
  (`main`, 2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** fixed on branch `0045`, commit `5cc08e6f5c` on upstream `6c9d69db9f`
- **Upstream issue:** not filed

## Summary

A macro that is redefined without `#undef` between `push_macro` and `pop_macro` and then undefined has the *redefinition* after the
pop: the program computes with the wrong value. Without the `#undef` the pop restores the definition, but not its position, and
a later diagnostic names the wrong line.

## Reproducer

```c
#define N 1
#pragma push_macro("N")
#define N 2
#undef N
#pragma pop_macro("N")
int main(void) { return N; }    /* 1 with GCC 16 and Clang 21; N is 2 for the front end. */
```

The position:

```c
#define M 1
#pragma push_macro("M")
#define M 2
#pragma pop_macro("M")
#define M 3
int x = M;
```

Command: `cpfe --c23 x.c`.

**Actual** (the position; the second warning): `"x.c", line 5: warning: incompatible redefinition of macro "M" (declared at line 3)`.

**Expected:** `declared at line 1`, as GCC 16 says ("this is the location of the previous definition", line 1).

## Confirmation

The redefinition moves the symbol's position (`src/macro.c`, 10839 and 10892 at the fork's `9a224d16f2`); `pop_macro_pragma`
(`src/symbol_tbl.c`, 18551) restores only the definition, and only while the symbol that was pushed is still entered: the
redefinition had changed that symbol's `a_macro_def` in place, and after an `#undef` the pop enters the symbol again as it is.

## Fix

Branch `0045`, commit `5cc08e6f5c` "pop_macro restores a macro's definition and its position": the push saves the position beside
the definition (`src/symbol_tbl.h`, `a_saved_macro_state`), and the pop puts both back in every case. Test
`tests/tests/changes/GH-pop-macro-restore.sft.c` (nested pushes, an `#undef` before the pop, a push of an undefined macro). `changes` in both
64-bit configurations: no other difference.

## Impact on cerastes

The front end's preprocessing events (the fork's series) give the position of each macro in an event's chain, from the
symbol: a program that redefines a library's macro between a push and a pop has an event in which everything seems to be the
library's (`program_macro_in_system_file` refuses the ones that were tried; record 0084's C5 reads that position). **The wrong
value is unsound in cerastes** (question 2014): a contract over the reproducer's `N` verifies with 2.
