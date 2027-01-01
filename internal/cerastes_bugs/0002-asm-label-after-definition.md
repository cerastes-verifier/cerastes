# 0002 — An asm label on a later declaration of a defined function is dropped with a warning, and gcc applies it

- **Kind:** unsound
- **Found:** 2027-01-01, by S10's evaluation, in the confirmation round of the corpus lane (looking for neighbours of 0001), at
  cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0046 item 8 (asm labels are refused: the refusal never sees this one); 0011 items 4 and 9. The handoff's §5, "What
  reaches the linker is compared with nothing", states the class and names no program.

## Summary
cerastes refuses an asm label (`__asm__("name")` behind a declarator), because it gives a function another function's symbol.
In C, EDG drops a label that stands on a declaration *after* the function's definition, with warning #1609, "asm name ignored
for previously defined entity". The encoder then finds no label. gcc 16 applies the label, so a call of a C library function in
the same file reaches the program's own function.

## Reproducer
`internal/pending/s10/corpus/findings/confirmed/q5_asm_after_def_strlen.c` (`_strlen` is the symbol of C's `strlen` on macOS; **on
Linux write `strlen`, or the bug looks closed there**):
```c
#include <cerastes.h>
#include <string.h>
static size_t my_len(const char *s)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
static size_t my_len(const char *s) __asm__("_strlen");
int main(void)
{
  char b[3] = {'a', 'b', '\0'};
  int v[3] = {0, 0, 0};
  size_t z = my_len(b);
  size_t k = strlen(b);
  CERASTES_CHECK(z == 0 && k == 2);
  return v[k - 2];
}
```
**Actual:** `cerastes verify --std=c23` prints warning #1609 and `verified (3 functions; ..)`, status 0; the lint accepts the Viper.
**Expected:** the refusal of an asm label, `cerastes-unsupported_declaration`, as `--std=c++20` gives for the same file.

## Confirmation
- **W1.** gcc 16.2, `-std=c23 -O0 -fsanitize=address,undefined`: "index 18446744073709551614 out of bounds for type 'int [3]'" at the
  `return`. With the contracts on (g++ 16, `-std=c++26 -fcontracts -O0`) the `CERASTES_CHECK` fails. gcc at `-O1` and `-O2` (it computes
  `strlen` itself) and Apple clang 21 run clean.
- A second program, `q1_asm_after_def.c`, gives a function the symbol of `exit`; its plain gcc `-O0` build crashes.
- Found by one auditor and run again by the orchestrator. `internal/pending/s10/corpus/confirm.md`, "Second step".

## Analysis
`third_party/edg/src/decls.c`, `record_asm_name_for_routine`: for a routine that is already defined, in C, EDG issues
`ec_asm_name_after_definition` (#1609) and forgets the label: "GNU C 4.0.0 and later ignore asm names appearing on declarations of
previously defined functions with a warning". gcc 16 does not ignore it at `-O0`. The driver's list of C warnings that are errors
(`src/driver/verify_main.cpp` 757) has no #1609: the cause of 0001. In C++ EDG keeps the label and the encoder refuses it. The same
warning exists for variables (`decls.c` 7213); that form was not run.

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
