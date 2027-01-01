# 0012 — Behind a branch the place of a call is read after the call has changed it, so the row compares the wrong cell

- **Kind:** unsound
- **Found:** 2027-01-01, by S10's evaluation, the reserve area R2 (found by the confirmation round of 0011, N-R2a-01), at cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0045 item 6 (the snapshot of a place at a call: it is made for loaded pointers only); 0028 item 13; 0039 item 4

## Summary
`push(&b->buf[b->n], &b->n)` writes the slot `b->buf[b->n]` and raises `b->n`. If such a call stands in an arm of `?:` or behind `&&` (and, by reading, `||`), and another operand reads a slot of the buffer, cerastes compares that slot with `b->buf[b->n]` computed
*after* the call, which is the next slot. The row holds, and the conflict is not seen. This is the shape that ordinary code has.

## Reproducer
`internal/pending/s10/eval/R2/confirm-programs/a/n5/t2_struct_push.w.c`:
```c
#include <cerastes.h>
#include <stddef.h>
struct B { int n; int buf[4]; };
int push(int *slot, int *n)
    CERASTES_REQUIRES(cerastes_owns(*slot) && cerastes_owns(*n) && 0 <= *n && *n < 4)
    CERASTES_ENSURES(r, cerastes_owns(*slot) && cerastes_owns(*n) && *slot == 1 && *n == cerastes_old(*n) + 1 && r == 1)
{
  *slot = 1;
  *n = *n + 1;
  return 1;
}
int use(struct B *b)
    CERASTES_REQUIRES(cerastes_owns(*b) && b->n == 0 && b->buf[0] == 0)
    CERASTES_ENSURES(r, cerastes_owns(*b) && r == 10)
{
  return 10 * (b->n < 4 ? push(&b->buf[b->n], &b->n) : 0) + b->buf[0];
}
int main(void)
{
  struct B b = {0, {0, 0, 0, 0}};
  int v = use(&b);
  CERASTES_CHECK(v == 10);
  return v - 10;
}
```
**Actual:** `verified`, status 0, in C23 and C++20; `r == 10` is proved.  **Expected:** `unsequenced` at the `return`, as without the branch.
The smallest form: `int v = 10 * (a == 0 ? bump2(&arr[x], &x) : 0) + arr[0];` (`confirm-programs/a/n3/s1_cond_stale_place.w.c`).

## Confirmation
- **W1.** All 8 native builds give 11; the check stops in 4 of 4 contract builds.
- Found and reduced by an auditor (Opus), run again by the orchestrator. With a plain local as the index, and without the branch, the tool reports `unsequenced`. The right twin (`+ arr[1]`) is a false alarm from the same cause. `internal/pending/s10/eval/R2/confirm-a.md`.

## Analysis
`src/vir/lower.cpp`: `add_branch` (27190 to 27195) places the rows behind the branch; `needs_snapshot` (21061 to 21074) leaves a cell read inline when the only memory call on that field is the one it is an argument of.
**Not 0011:** it also happens with `?:`, where the guard is right; repairing 0011's guard alone leaves this open.
**How far it reaches:** `?:`, `&&`, inside an `if`; an index through a pointer, out of an array's element or a global that the callee owns; the count of a range atom (`n3/s7`), the guard of an atom (`n5/t3`).

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
