// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_two_cells_lit.c
// Pins: a check that the second cell holds 1 (the callee wrote 2): one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void set2(int *a, int *b)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b) && *a == 1 && *b == 2)
{
  *a = 1;
  *b = 2;
}

void f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q) && *p == 1 && *q == 2)
{
  (void)"abc"[0];
  set2(p, q);
  CERASTES_CHECK(*q == 1);  // <- here
}

int main(void)
{
  return 0;
}
