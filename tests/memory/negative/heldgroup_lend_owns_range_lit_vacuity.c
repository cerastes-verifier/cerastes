// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_owns_range_lit.c
// Pins: vacuity: CERASTES_CHECK(false) after the range lend fails
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check
#include <cerastes.h>
#include <stddef.h>

void fill(int *p, int n)
    CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 5)
{
  (void)n;
  p[0] = 5;
}

void f(int *p, int n)
    CERASTES_REQUIRES(1 <= n && n < 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[0] == 5)
{
  (void)"abc"[0];
  fill(p, n);
  CERASTES_CHECK(false);  // <- here
}

int main(void)
{
  return 0;
}
