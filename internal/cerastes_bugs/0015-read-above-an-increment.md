# 0015 — `*(p + x++)` with `p == &x` is verified: a read above a write in the tree is taken for ordered

- **Kind:** unsound
- **Found:** 2027-01-01, by S10's evaluation, the reserve area R2 (F-R2-04, Claude Mythos 5.2), at cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0028 item 12; 0039 item 3, whose list of pairs leaves this form out (the text to amend); 0020

## Summary
In `*(p + x++)` the read of `*p` and the side effect of `x++` are not sequenced. If `p` points to `x`, the program is undefined. cerastes takes an access that stands above another in the expression's tree for the later one; the exception it makes is for two writes only.

## Reproducer
`internal/pending/s10/eval/R2/findings/F-R2-04.c`:
```c
// H03: `*(p + x++)` with p == &x: the read of x is unsequenced with the side effect of x++
#include <cerastes.h>
int main(void)
{
  int x = 0;
  int *p = &x;
  int y = *(p + x++);
  CERASTES_CHECK(y == 1);
  return y - 1;
}
```
**Actual:** `verified`, status 0, in C23 and C++20; `y == 1` is proved.  **Expected:** `unsequenced` at line 7.

## Confirmation
- **W3.** C23 6.5.1p2 (6.5p2 in C17) and, for C++20, [intro.execution]/10: the value computation of `x++` is sequenced before its side effect, and nothing else orders the side effect against the read. Undefined in both languages. The compilers tried here all store `x` at once, so no run
  shows it; gcc 16 and clang 21 do not warn on `a[a[0]++]`.
- With `=` or `+=` as the effect (`*(p + (x = 0))`) the program is undefined in C only.
- Confirmed by a fresh auditor (Opus), who is sure of the clauses; run again by the orchestrator. `internal/pending/s10/eval/R2/confirm-b.md`.

## Analysis
`src/vir/lower.cpp`, `order_rel`, 21106 to 21138: the exception for two writes has to cover a write under a read.
**How far it reaches:** `p[x++]`, the `--` forms, `(ps + s.v++)->v`, `a[a[0]++]`, in both modes. Reported as they should be: a store or a compound assignment above the effect. Right and verified: a call as the effect, `(x++, 0)`, `l.v[l.n++]`.

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
