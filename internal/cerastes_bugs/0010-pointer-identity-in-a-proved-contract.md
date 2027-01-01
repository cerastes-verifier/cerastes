# 0010 — `p != q` in a contract is proved for two pointers that compare equal when the program runs

- **Kind:** unsound by the letter (a verified program's own `requires` is false in the run; no wrong behaviour of code is known through it)
- **Found:** 2027-01-01, by S10's evaluation, the confirmation round of area A1, at cerastes `16b59a7724`
  (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with question 2416 (the owner's: the rule text is what does this)
- **Records:** 0037 item 12 (`==` and `!=` of pointers in a contract mean identity in the model, without a check); the page `annotations.adoc`, "Pointers compared in a contract without a body"
  (212 to 233): "For a function with a body that is safe"

## Summary
In a contract `p != q` means "not the same object and place". In C a pointer one past the end of one object can compare equal to a pointer to the next. So a caller can be
verified against a `requires(p != q)` that is false when the contracts run.

## Reproducer
`internal/pending/s10/eval/A1/confirm-programs/p2/id_requires.c`:
```c
#include <cerastes.h>
struct S { int x; int y; };
int differ(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p != q)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == 1)
{
  return 1;
}
int main(void)
{
  struct S s = {1, 2};
  return differ(&s.x + 1, &s.y) - 1;
}
```
**Actual:** `verified`, status 0, in both modes; the lint accepts the Viper.  **Expected:** decided by question 2416.

## Confirmation
W1: with the contracts on (g++ 16, `-std=c++26 -fcontracts`, level 1 and 2, `-O0` and `-O2`) the program stops at `differ`'s `requires`. Found and run by an auditor (Opus): `internal/pending/s10/eval/A1/confirm.md`.
In code the same comparison is reported (`pointer-comparison`; `programs/h29_check_identity.c` for a `check`), so a body that compares `p` and `q` is not verified on a false belief.

## Analysis
By design of record 0037 item 12: a row on every `==` would report `ensures(r, r == p || r == q)` always. Identity in the model implies C's equality, so a proved `==` is never false in the run; a proved `!=` can be.

## Suggested fix
The options are in question 2416.

## Impact
To be written by the fix part (S10's plan, §4). S23 changes the same comparisons (record 0090).
