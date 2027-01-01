# 0011 — A read beside `a || f(p)` is not ordered against the call: the row is guarded by a temporary that the branch has overwritten

- **Kind:** unsound
- **Found:** 2027-01-01, by S10's evaluation, the reserve area R2 (F-R2-07, Claude Mythos 5.2), at cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0028 item 13; 0039 item 4; 0086 item 10 (a local that a call takes is assigned once: the lint names it here in C23 mode)

## Summary
In `two((x != 0 || bump(p) > 0), *q)` with `p == q`, the call and the read of `*q` have no fixed order, and the result depends on it. cerastes writes the `unsequenced` row for this pair, but behind the branch, and guards it with
the temporary that held "the branch is taken". The branch has assigned its own result to that temporary, so the guard is false exactly when the call ran. One order is proved as if it were the only one.

## Reproducer
`internal/pending/s10/eval/R2/findings/F-R2-07.c`:
```c
// H14: an access in the right operand of || or && (a branch), then a conflicting access made after the branch closed
#include <cerastes.h>
int bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == *p)
{
  *p = *p + 1;
  return *p;
}
int two(int u, int v)
    CERASTES_REQUIRES(0 <= u && u < 100 && 0 <= v && v < 100)
    CERASTES_ENSURES(r, r == u * 10 + v)
{
  return u * 10 + v;
}
int main(void)
{
  int x = 0;
  int t[2] = {0, 0};
  int *p = &x;
  int *q = &x;
  int v = 0;
  v = two((x != 0 || bump(p) > 0), *q);
  CERASTES_CHECK(v == 10);
  return (v == 10) ? 0 : 1;
}
```
**Actual:** `verified`, status 0, in C23 and C++20; `v == 10` is proved.  **Expected:** `unsequenced` at the call, as for the twin with the arguments exchanged (`F-R2-07.twin.c`).
**The worst form:** `int r = (a != 0 || drop(p) == 1) + *q;`, where `drop` frees the block that `q` points to, is verified and is a heap use after free in every build
(`confirm-programs/a/n2/b06_or_drop_read.w.c`; with `&&`: `n6/b06_and_drop_read.w.c`).

## Confirmation
- **W1.** All 8 native builds (gcc 16.2, Apple clang 21, `-O0`, `-O2`, as C and as C++) compute 11; with the contracts on the `CERASTES_CHECK` stops in 4 of 4 builds. For the worst form AddressSanitizer reports `heap-use-after-free` in 8 of 8.
- The program is unspecified, not undefined: the call and the read are indeterminately sequenced, so 10 and 11 are both allowed. Found by the evaluator, confirmed by a fresh auditor (Opus) and run again by the orchestrator. `internal/pending/s10/eval/R2/confirm-a.md`.

## Analysis
`src/vir/lower.cpp` 27201 to 27246 and 27132. Kept Viper: `if (!t__3) { .. t__3 := .. }` and behind it `assert (!t__3) ==> (v_q__3 != v_p__2)`.
**How far it reaches** (the auditor, 140 programs): `||`, `&&`, nested ones, in an initializer, an argument, a `switch`, the body of a `for`; in the condition of an `if` or a `while` and in a `return` the row is missing too (no run here shows it); `free` and then
an ordering of the pointers. Reported as they should be: the arms of `?:`, an operand without an effect.
**No other kind of row has this guard:** `branch_guards_` is read by `and_guard` alone, and that by `register_access` alone; eight wrong programs with a division, an overflow, a missing value, a permission, a lifetime and a leak behind a branch are all reported.

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
