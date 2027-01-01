# 0006 — A call that owns `**h` ends in status 3 where the pointer may name one of two cells

- **Kind:** fail closed
- **Found:** 2027-01-01, by S10's evaluation, in the confirmation round of area A3 (loops), at cerastes `16b59a7724`
  (pins: EDG `9613577df0`, Silicon `6b540aa45e`, vlibc `8034236ed6`)
- **Status:** open | with S10's fixes (`internal/notes/s10-fixes.md`)
- **Records:** 0045 (places reached through a heap read); 0037 item 8 (the case splits before a call); the same symptom with another cause:
  E8 (`internal/notes/m8.md` 1309)

## Summary
A right program calls a function whose contract owns `*h` and `**h`, and what `*h` points to is known only as "`a` or `b`". The rows
before the call read the cell behind the loaded pointer without a case split, Silicon cannot find the permission, and the user gets status 3 ("insufficient.permission,
not a failed assertion") and no error about the program. The page (`memory.adoc`, "Loops": "A pointer that the loop assigns needs an invariant saying
where it points (`p == &x || p == &y`)") recommends this very invariant.

## Reproducer
`internal/pending/s10/eval/A3/confirm-programs/h9_noloop_requires_two_targets_ok.c` (no loop needed), and with the page's invariant `h6d_ptrptr_ok.c`:
```c
#include <cerastes.h>
void set(int **h)
    CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(**h))
    CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(**h) && *h == cerastes_old(*h))
{
  **h = 9;
}
void g(int **pp, int *a, int *b)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(*a) && cerastes_owns(*b) && (*pp == a || *pp == b))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(*a) && cerastes_owns(*b))
{
  set(pp);
}
int main(void)
{
  int x = 1;
  int y = 2;
  int *p = &y;
  g(&p, &x, &y);
  return 0;
}
```
**Actual:** status 3 in both modes: "Silicon reported assert.failed .. insufficient permission to access v_pp__0.v_ptr_int.d_int".
**Expected:** verified.

## Confirmation
Found and reduced by an auditor (Opus), run again by the orchestrator: `internal/pending/s10/eval/A3/confirm.md`. In the kept Viper one line before the rows,
`if (v_pp__0.v_ptr_int == v_a__1) { }`, makes the same text verify (`h9_asis.vpr` against `h9_split.vpr`, beside the program).

**A second trigger** (A5's confirmation round, run again by the orchestrator): a loop calls a function whose contract owns `*h` and `*h->p` with the address of a local structure, and no
invariant says where the member points: `internal/pending/s10/eval/A5/confirm-programs/M/m9_member_loop.c`. Status 3 in both modes and no error about the program. With `h.p == &b` in the
invariant it verifies (`m10`); with an `int **` in the place of the structure the user gets the proper `permission` error (`m7`). So "one of two cells" is one way to it, not the class; its cause was not traced.

## Analysis
The splits before a call (`call_atoms`, `src/vir/lower.cpp` 23725, the stages at 24683 and 24718) do not cover a cell reached through a loaded pointer that equals one of
two others by a disjunction. Read by the auditor; the exact gate was not traced.

## Suggested fix
To be written by the fix part (S10's plan, §4).

## Impact
To be written by the fix part (S10's plan, §4).
