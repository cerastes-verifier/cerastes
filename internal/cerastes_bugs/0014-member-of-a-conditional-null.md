# 0014 — `&(c ? &s : NULL)->y` is verified although `c` may be 0

- **Kind:** unsound
- **Found:** 2027-01-01, by S10's evaluation, the reserve area R2 (F-R2-02, Claude Mythos 5.2), at cerastes `16b59a7724` (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0043 item 5; the page `error-messages.adoc`, `null-dereference`: "Taking the address of a member, `&p->x`, is reported too when `p` may be null"

## Summary
The address of a member of a null pointer is an error, and cerastes reports it, except where the pointer is a `?:` of an address and a null constant: that shape is taken for an address that needs no check.

## Reproducer
`internal/pending/s10/eval/R2/findings/F-R2-02.c`:
```c
// H18: `&(c ? &s : NULL)->y` with c == 0: the address of a member of a null pointer is formed and not used
#include <cerastes.h>
#include <stddef.h>
struct S { int x; int y; };
static struct S gs = {1, 2};
int f(int c)
    CERASTES_ENSURES(r, r == 0)
{
  int *q = &(c ? &gs : (struct S *)NULL)->y;
  return 0;
}
int main(void)
{
  return f(0);
}
```
**Actual:** `verified`, status 0, in C23 and C++20.  **Expected:** `null-dereference` at line 9, as for the twin through a local (`F-R2-02.twin.c`).

## Confirmation
- **W1.** UBSan, "member access within null pointer of type 'struct S'", in all 8 builds and with the contracts on. Undefined in C23 (only `&*E` and `&E[i]` are exempt) and in C++20 (by the auditor's reading of CWG 2823, from memory).
- **A false claim is proved too:** `&(c ? &gs : NULL)->x != NULL`; without sanitizers gcc and clang both give false (`confirm-programs/a/f02/m10`).
- Confirmed by a fresh auditor (Opus), run again by the orchestrator. `internal/pending/s10/eval/R2/confirm-a.md`.

## Analysis
`src/vir/lower.cpp`: `member_addr` skips its null row when `address_or_null` says yes (22532, 8737 to 8753).
**How far it reaches:** a nested `?:`, a cast around it, `0` and `nullptr`, arms that are member addresses. **The skipped row has a second half, one past the end:** `&(c == 0 ? &v[2] : &v[0])->y` verifies as well (`f02/m16`; UBSan shows it in clang's `-O2` builds), with no null in it: a fix that looks for null only leaves it.
Reported: the comma form, `&(..)[0]`, `(..) + 1`, and a pointer formed so that is stored and then compared or written through.

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
