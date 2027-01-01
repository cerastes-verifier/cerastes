# 0013 — A pointer value is checked to be alive before a `free` that stands in the same expression, and used after it

- **Kind:** unsound
- **Found:** 2027-01-01, by S10's evaluation, the reserve area R2 (F-R2-01 and F-R2-03, Claude Mythos 5.2), at cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0028 item 3a and 0032 item 6 (every use of a pointer value is checked live). **Form (1) is what record 0026 item 2 says to emit** (base sets only assert earlier, which is no weakening but for a `lifetime` row): its text has to change, question 2419

## Summary
Two forms of one mistake: the `lifetime` row of a pointer's use stands before the `free` in the emitted text, although the use comes after it.
(1) `((free(p), p) < e) + 100 / (one(), d)`: the value of a comma whose left operand frees the object. (2) `p == (free(p), q)`, `pa[(free(p), 0)] = p;`, `(struct W){p, (free(p), 0)}`: an operator that uses `p` itself, while its other operand frees.

## Reproducer
`internal/pending/s10/eval/R2/findings/F-R2-01.c`:
```c
// H02: step 2 (base sets): the lifetime row of the comma's value before the free; `<` of two dead pointers
#include <cerastes.h>
#include <stdlib.h>
int one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int main(void)
{
  int d = 1;
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int *e = p + 1;
  int r = ((free(p), p) < e) + 100 / (one(), d);
  return r - 101;
}
```
and `internal/pending/s10/eval/R2/findings/F-R2-03.c`:
```c
// H01: `p == (free(p), q)`: the comparison uses p's value after free(p), in every order
#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  int x = 0;
  int *q = &x;
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int r = (p == (free(p), q));
  return r;
}
```
**Actual:** both `verified`, status 0, in C23 and C++20.  **Expected:** `lifetime`, as for the twins (the first without its second summand; the second with the `free` in a statement before).

## Confirmation
- **(1) W1:** AddressSanitizer, `invalid-pointer-pair`, both addresses in the freed block: gcc 16.2 and Apple clang 21 at `-O0`, as C and as C++. Undefined in C23 in every order; in C++20 implementation-defined, and wrong by cerastes's own rule.
- **(2) W3, C23:** the operator uses a pointer whose object has ended, in every order for `==` and for the store, in one allowed order for the literal's leaf (C23 6.2.4p2). In C++20 implementation-defined for the first two, and the third is right there. gcc 16 warns
  with `-Wuse-after-free=3`. No compiler tried here makes a run show it.
- Two fresh auditors (Opus), one for each form; run again by the orchestrator. `internal/pending/s10/eval/R2/confirm-a.md`, `confirm-b.md`.

## Analysis
`src/vir/lower.cpp`. (1): a comma's value carries no floor in step 2 of record 0026, so the row of `ptr_use` stands in the base half (27100, 8805). (2): the liveness record sits at the operator's path, an ancestor of the `free`; "ordered" (`order_rel`, 21119 to 21138) is true there, but the
row stands too early: the use has to be registered at the operand's own place, as 26126 does for a call's arguments. One fix should carry both.
**How far it reaches.** (1): the second summand can be any check over another call's result; in an initializer, a condition, a difference; a callee that frees in place of `free`. (2): `==` and `!=` on either side, with `NULL` too, in a condition; the stores `pa[..] = p`, `wa[..].p = p`,
`(free(p), h)->p = p`. Reported as they should be: `<`, `-`, `*`, `[]`, a store through `p`, a direct argument. No other kind of row gives a wrong verdict by its place in the base half (by reading, and by programs that end in status 3).

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
