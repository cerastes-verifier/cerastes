# 0008 — The gate on configuration macros was measured on x86-64 Linux, and on macOS it lets names through that the compilers define otherwise

- **Kind:** unsound (macOS only)
- **Found:** 2027-01-01, by S10's evaluation, area A6 (F-A6-04, Claude Mythos 5.2), widened by its confirmation round, at cerastes `16b59a7724`
  (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0011 item 4, "No configuration macro read", with its items (4) to (6). The page states the class ("a macro that a system header defines from one of these in its own
  `#if` lines"; names on a platform that was not measured) and names no program

## Summary
cerastes refuses a program that reads a macro whose presence or value differs between its own reading, gcc's and clang's. The list of these names was measured on
x86-64 Linux. On macOS other names differ, and a program that asks for one is verified on a branch that the build does not take.

## Reproducer
`internal/pending/s10/eval/A6/findings/F-A6-04.c`:
```c
#include <cerastes.h>
#include <string.h>
int main(void)
{
    int a[1] = {0};
#ifdef memcpy
    int i = 5;
#else
    int i = 0;
#endif
    return a[i];
}
```
**Actual:** `cerastes verify --std=c23`: `verified`, status 0, no message.  **Expected:** a refusal (`cerastes-config_macro_read`).
The SDK's `<string.h>` makes `memcpy` and nine more functions macros in C unless `_FORTIFY_SOURCE` is 0, and the tool defines it as 0 on macOS.

Beside it: `confirm-programs/n/n05_strlcpy.c` (`#ifndef strlcpy`; clang alone; shown by the exit status, no sanitizer report).

**How many names:** with one program a name, 62 of the 63 names that the tool alone reads otherwise than both compilers are not refused (`programs/mac/single.py`). Over all names that differ
between any two of the three readers, 159 are not refused in C23 (`ungated-true-c23.txt`) and 120 in C++20 (`ungated-true-c++20.txt`, without the C++ libraries' own). The evaluator's
number, 531, was wrong: one big program hides refusals behind others (`confirm.md`).

## Confirmation
W1: UBSan, "index 5 out of bounds", in gcc 16.2's C builds. Apple clang 21's sanitized builds run clean, because AddressSanitizer turns the SDK's fortify macros off; its plain builds
take the wrong branch too (`findings/F-A6-04.exit-code.c` ends with 5). Run by the finder, by a fresh auditor and by the orchestrator. `internal/pending/s10/eval/A6/confirm.md`.
On Linux the same hole was measured and closed when the list was made (its group O); there glibc uses inline functions. Nothing was run on Linux.

## Analysis
`src/backend/config_macros.cpp` and `config_macros_measured.inc`; the exemptions at `config_macros.cpp` 265 to 278 rest on "no value or type differs", which is false here for `BOOL_WIDTH` (0007).
The repository's check of the list compares no C names on macOS (read by the auditor). 0007 is the other half: the tool's own set is not the host's.

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
