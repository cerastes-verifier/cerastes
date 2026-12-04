// expect: error check @ L19
// expect: error precondition @ L35
// expect: error invariant-entry @ L43
// mode: c23, c++20
// twin: tests/memory/ptr_spec_apply_noread.c
// Pins: 0065 item 10, audit round C-a's finding 1: the twin of ptr_spec_apply_noread.c with a wrong value in each position: `pick(p + 1, 0) == 1` is false in a `check` (check at the check), in a `requires` (the caller's call does not establish it: precondition at the call; the callee's own body has no obligation of it) and in a loop invariant over a local array (invariant-entry at the invariant)
// Pre-registered from audit round C-a (finding 1), before any run: one error in each position. UNSURE: the order of the rows is the order of the lines (check, precondition at the call, invariant-entry); a second error at the invariant (the back edge keeps `i` only: the invariant is false on entry, so it is also not preserved: one row listed once, question 160). Re-read after the fifth end-to-end probe found the twin's positive at fault (question 160, no row changed): `use_requires` returned `x + a[0] - 1`, the same latent overflow on an unconstrained `a[0]` after the call (my inference, not checked: it matched on the fifth probe because the failed precondition ends the path before the subtraction); it now returns `x`
#include <cerastes.h>

CERASTES_PURE int pick(const int *, int i)
{
  return i;
}

int check_wrong(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  CERASTES_CHECK(pick(p + 1, 0) == 1);  // <- here
  (void)p;
  return 0;
}

int requires_wrong(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && pick(p + 1, 0) == 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  (void)p;
  return 0;
}

int use_requires(void)
{
  int a[3] = {1, 2, 3};
  int x = requires_wrong(a);  // <- here
  return x;
}

int invariant_wrong(void)
{
  int a[3] = {1, 2, 3};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && pick(a + 1, 0) == 1)  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i += 1;
  }
  return a[0] - 1;
}
