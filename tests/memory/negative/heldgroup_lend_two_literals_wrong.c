// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_two_literals.c
// Pins: a check of 8 for the 7 the callee wrote, beside two literals: one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  (void)"abc"[0];
  (void)"xyz"[2];
  set(p);
  CERASTES_CHECK(*p == 8);  // <- here
}

int main(void)
{
  return 0;
}
