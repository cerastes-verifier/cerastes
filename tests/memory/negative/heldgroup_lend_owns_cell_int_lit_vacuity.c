// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_cell_int_lit.c
// Pins: vacuity: a CERASTES_CHECK(false) after the lend fails, so the state after the call is satisfiable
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
  set(p);
  CERASTES_CHECK(false);  // <- here
}

int main(void)
{
  return 0;
}
