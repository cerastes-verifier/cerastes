# 0009 — `va_list` and `max_align_t` have another size for the front end than in the build (macOS on arm64)

- **Kind:** unsound (macOS on arm64; `max_align_t` with gcc only)
- **Found:** 2027-01-01, by S10's evaluation, area A6 (F-A6-03 and F-A6-05, Claude Mythos 5.2), at cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** none names a type of a system or compiler header in C: question 2417. The nearest rule is 0083 item 7 (the size of a class of the C++ library is refused when no measured row stands behind it); 0011 item 4 is about macros. The page on values computed while compiling (`verifying.adoc`) rejects sizes of some library classes in C++

## Summary
The front end lays two types of the compilers' own headers out otherwise than the compilers do. Their sizes reach the program through `sizeof`, and cerastes proves an index that the
build does not compute. No gate looks at types.

| Type | The tool | Apple clang 21 | gcc 16 on the same Mac |
|---|---|---|---|
| `va_list` | 32 bytes (the structure of the standard arm64 ABI) | 8 (`char *`) | 8 |
| `max_align_t` | 8 | 8 | 32, alignment 16 |

## Reproducer
`internal/pending/s10/eval/A6/findings/F-A6-03.c` and `F-A6-05.c`; in ordinary code, a small arena that rounds up to `alignof(max_align_t)`: `confirm-programs/n/n09_arena.c`. The shortest:
```c
#include <cerastes.h>
#include <stddef.h>
int main(void)
{
    int a[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    unsigned long n = sizeof(max_align_t);
    if (n < 64UL)
    {
        return a[n];
    }
    return 0;
}
```
**Actual:** `verified`, status 0, in C23 and C++20; gcc's program reads `a[32]`.  **Expected:** a refusal of the size, or the size that every supported compiler gives.

## Confirmation
W1, UBSan "index 32 out of bounds": `F-A6-05.c` (`va_list`) in all 8 builds, `F-A6-03.c` in gcc's 4, `n09_arena.c` in gcc's 4. Run by the finder, a fresh auditor and the orchestrator.
About 250 facts of types (size, sign, alignment) were compared between the front end, gcc and clang here: these two are the only ones that differ and verify
(`internal/pending/s10/eval/A6/confirm.md`). On x86-64 Linux all three agree, by reading (24 bytes; 32 bytes).

## Analysis
`va_list`: `third_party/edg/src/sys_predef.c` at 1980 has no case for Apple. `max_align_t`: the tool reads clang's `<stddef.h>`; a build with gcc reads gcc's. A structure with a `va_list` or a `max_align_t` member is refused
(`confirm-programs/n/n10_va_member.c`, `n30_max_align_member.c`), so only the type's own size reaches a program.

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
