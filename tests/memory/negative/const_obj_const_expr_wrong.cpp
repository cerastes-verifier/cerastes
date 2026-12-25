// expect: error check @ L20
// mode: c++20
// twin: tests/memory/const_obj_const_expr.cpp
// Pins: the array whose bound is a frozen local is zero filled behind its initializers: its last element is not 1
// Pre-registered from record 0078 item 2 and Audit L S3, before any run
#include <cerastes.h>

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int use(void)
{
  const int k = 5;
  const int *p = &k;
  int z[k] = {1, 2, 3};
  CERASTES_CHECK(z[4] == 1);  // <- here
  return get(p) + z[2];
}
