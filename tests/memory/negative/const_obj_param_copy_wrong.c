// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/const_obj_param_copy.c
// Pins: the frozen copy of a `const` parameter holds the argument, not another value
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int scalar(const int x)
    CERASTES_ENSURES(r, r == x)
{
  return get(&x);
}

int use(void)
{
  int a = scalar(3);
  CERASTES_CHECK(a == 4);  // <- here
  return a;
}
