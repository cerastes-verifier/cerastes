// expect: error check @ L26
// mode: c++20
// twin: tests/memory/const_obj_local_constexpr.cpp
// Pins: a wrong sum of a `constexpr` structure's members, read through a `reads` callee
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static int sum_of(const P *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= p->x && p->x <= 100 && 0 <= p->y && p->y <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->x + p->y)
{
  return p->x + p->y;
}

int use(void)
{
  constexpr P s = {5, 6};
  int w = sum_of(&s);
  // the sum is 11
  CERASTES_CHECK(w == 12);  // <- here
  return w;
}
