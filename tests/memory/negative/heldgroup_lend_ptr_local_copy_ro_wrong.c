// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_ptr_local_copy_ro.c
// Pins: a check of 8 for the 7 the callee wrote through the copy beside a const array: one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  *p = 7;
}

static const int K[2] = {1, 2};

void f(int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  (void)K[i];
  int *r = p;
  set(r);
  CERASTES_CHECK(*p == 8);  // <- here
}

int main(void)
{
  return 0;
}
