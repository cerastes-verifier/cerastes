// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19 (questions 828 and 831): two functions of this file pass the address of a `static` local to each other and neither does anything else with it: a least fixpoint over the variables finds that nothing leaves
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

static void odd_step(int* p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
    CERASTES_DECREASES(n);

static void even_step(int* p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p))
    CERASTES_DECREASES(n)
{
  if (n > 0)
  {
    odd_step(p, n - 1);
  }
}

static void odd_step(int* p, int n)
{
  if (n > 0)
  {
    even_step(p, n - 1);
  }
}

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void where(void)
{
  static int s;
  int* g = get();
  s = 3;
  even_step(&s, 4);
  *g = 5;
  CERASTES_CHECK(s == 3);
}
