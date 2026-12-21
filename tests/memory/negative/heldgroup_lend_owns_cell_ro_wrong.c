// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_cell_ro.c
// Pins: a check of a value the callee did not write (8 for 7) beside the const array: one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

void f(int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  (void)K[i];
  set(p);
  CERASTES_CHECK(*p == 8);  // <- here
}

int main(void)
{
  return 0;
}
