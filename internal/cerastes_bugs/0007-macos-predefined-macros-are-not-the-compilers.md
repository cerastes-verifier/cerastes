# 0007 — On macOS the front end predefines other macros than gcc and clang, so `#if` takes another branch than the build

- **Kind:** unsound (macOS only)
- **Found:** 2027-01-01, by S10's evaluation, area A6 (F-A6-01 and F-A6-02, Claude Mythos 5.2); the confirmation round added the deployment target
  and three more, at cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0011 item 4, "No configuration macro read", and its item (6), which exempts `BOOL_WIDTH`; the page `verifying.adoc`, "Macros your build defines"

## Summary
cerastes claims its result for a build with gcc or clang in the verified mode. On macOS the front end's own set of predefined macros differs from both compilers':
it does not define `__STRICT_ANSI__`, it believes that the program targets macOS 14.0, and `__BOOL_WIDTH__` is 8. A program that asks for one of these is verified on a branch
that no build takes. Nothing is printed: no warning, no `cerastes-config_macro_read`, and the lint accepts the Viper.

## Reproducer
`internal/pending/s10/eval/A6/confirm-programs/n/n03_osver.c`, the form that ordinary Mac code has:
```c
#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
    int a[1] = {0};
#if __MAC_OS_X_VERSION_MIN_REQUIRED >= 150000
    int i = 5;
#else
    int i = 0;
#endif
    return a[i];
}
```
**Actual:** `verified`, status 0, in C23 and C++20.  **Expected:** `out-of-bounds` at the `return`, or a refusal that names the macro.

| Program (under `internal/pending/s10/eval/A6/`) | The tool reads | The compilers here | W1 |
|---|---|---|---|
| `confirm-programs/n/n03_osver.c`, `n07_osver_tc.c`: `__MAC_OS_X_VERSION_MIN_REQUIRED`, `MAC_OS_X_VERSION_MIN_REQUIRED` | 140000 | gcc 270000, clang 270200 | 8 of 8 builds |
| `findings/F-A6-01.c`: `#ifdef __STRICT_ANSI__` | not defined | both define it under `-std=c23` and `-std=c++20` | 8 of 8 |
| `confirm-programs/n/n23_ext1.c`: `#ifdef __STDC_WANT_LIB_EXT1__` behind `<string.h>` (an effect of the line above) | the tool takes the other branch | | 8 of 8 |
| `findings/F-A6-02.c`: `BOOL_WIDTH` of `<limits.h>` (C23 says 1) | 8 | 1 | 4 of 4 C builds |
| `confirm-programs/n/n04_target_os.c`: `#if TARGET_OS_MAC`, no header | not defined | clang defines it, gcc does not | clang's 4 of 8 |
| `confirm-programs/n/n22_biggest.c`: `__BIGGEST_ALIGNMENT__` | 8 | clang 8, gcc 16 | gcc's 4 of 8 |

## Confirmation
W1 is UBSan's "index .. out of bounds", gcc 16.2 and Apple clang 21, `-O0` and `-O2`. The evaluator found and ran `F-A6-01` and `F-A6-02`, a fresh auditor (Opus) the others. The auditor ran
all but `n07` and `n23` on bootstrap's own binary too (this session's frozen build is not to blame), and the orchestrator ran every one again on the frozen build. `internal/pending/s10/eval/A6/confirm.md`.
**x86-64 Linux is not affected, by reading:** EDG defines `__STRICT_ANSI__` in its Linux function, and the Linux base file has 1 for `__BOOL_WIDTH__`. Nothing was run there.

## Analysis
- `__STRICT_ANSI__`: `third_party/edg/src/sys_predef.c` 467 to 476 defines it for Linux only. The system headers read it too, so the tool reads the SDK's headers in their
  non-strict form (`LONG_LONG_MAX`, `RSIZE_MAX` and five more names exist for the tool alone). `src/driver/selftest.cpp` 2029 asserts that the name is not on the
  gate's list, as a macro that every build defines alike: true on Linux, false on macOS.
- The deployment target and `__BOOL_WIDTH__`: EDG's base file for macOS, `predefined_macros.txt` (lines 114, 144, 145), was made with Apple clang 15 on macOS 14.
- The gate that refuses configuration macros does not know these names on this host (0008).
**Ordinary code that meets it:** the deployment target most of all (the auditor names highway, libunwind, lzo); `__STRICT_ANSI__` in webp's, X11's and ruby's headers.

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
