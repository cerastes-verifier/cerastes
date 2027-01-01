# 0016 — An effect inside a compound literal is not seen, so a structure copy and an initializer list take one order for the only one

- **Kind:** unsound
- **Found:** 2027-01-01, by S10's evaluation, the reserve area R2 (F-R2-05, Claude Mythos 5.2; the structure copy, N-R2b-01, by its confirmation round), at cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** for lists 0063 item 12 (closed the write half only) and 0043 item 6; 0039. The refusal on a structure copy (`encode.cpp` 57366) has no record item that a reader found: it needs one

## Summary
Where a structure is copied, or a list initializes an object, cerastes lowers the parts as separate statements and refuses an effect whose order would matter. The search for an effect does not enter a compound literal (C) or `S{..}` (C++), so the refusal is skipped and no row can relate the parts.

## Reproducer
`internal/pending/s10/eval/R2/confirm-programs/b/copy3/copy_inc10.cpp`, C++20:
```c
#include <cerastes.h>
struct S { int v; };
struct P { int a; };
int main()
{
  int x = 0;
  P d[2] = {{0}, {0}};
  P s[2] = {{10}, {11}};
  d[S{x++}.v] = s[x];
  CERASTES_CHECK(d[0].a == 11);
  return 5 / (10 - d[0].a) + 5;
}
```
`internal/pending/s10/eval/R2/confirm-programs/b/r5/copy_uaf.c`, C23:
```c
#include <cerastes.h>
#include <stdlib.h>
struct P { int a; };
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 1;
  struct P d[2] = {{0}, {0}};
  struct P s[2] = {{10}, {11}};
  d[(int){(free(p), 1)}] = s[*p];
  return d[1].a - 11;
}
```
`internal/pending/s10/eval/R2/findings/F-R2-05.c`, C23, an initializer list:
```c
// H04: an initializer list in C: the first element's call is inside a compound literal
#include <cerastes.h>
struct S { int v; };
int bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == *p)
{
  *p = *p + 1;
  return *p;
}
int main(void)
{
  int x = 0;
  int a[2] = {((struct S){bump(&x)}).v, x};
  CERASTES_CHECK(a[0] == 1 && a[1] == 1);
  return a[0] + a[1] - 2;
}
```
**Actual:** each `verified`, status 0.  **Expected:** the refusal `unsequenced_calls`, as for the effect written plainly.

## Confirmation
- **W1, C++20:** `copy_inc10.cpp` divides by zero in 4 of 4 builds (g++ 16, Apple clang 21), and the check stops with the contracts on. C++17 and later run the right operand of `=` first always.
- **W1, C23:** `copy_uaf.c` is a `heap-use-after-free` with clang 21 (and 22, in a container); gcc's builds run clean; C++20 is right on it. `wit/copy_div.c`, `wit/copy_oob.c` the same way.
- **W3, C23:** the list: its expressions are indeterminately sequenced (6.7.11), and `a[1] == 1` is proved. C++20 orders a braced list, so it is right there.
- The copy was found by an auditor (Opus) and run again by the orchestrator; the list was found by the evaluator and confirmed by the same auditor. `internal/pending/s10/eval/R2/confirm-b.md`.

## Analysis
`src/backend/encode.cpp`: `first_effect` (60701) follows the operands of operations only. `copy_struct` asks it at 57325 and 57326, and the refusal at 57366 is skipped. The sites to mend beside it: 46070, and 6406, 6615, 6804, 6929, 58311 through `list_element_has_effect` (45942); 45688 and 57630 are saved today by other refusals. 51182 already enters literals.
**For the fix:** `first_effect` has nine more callers (45882, 46383, 59735, 60772, 60778, 60836, 60849, 60896, 62787): a change inside it can move refusals there, and so `expect:` lines. They keep today's answer, or are measured.
**How far it reaches (lists):** arrays, structures, designated, nested, arrays of structures, matrices, array literals. Reported: a literal that is assigned, passed or returned. Not run: the list of three dimensions (6804).

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
