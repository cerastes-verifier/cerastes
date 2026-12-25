// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/const_obj_local_dynamic.c
// Pins: an array element that is a call is stored before the freeze, and holds the call's value
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int seven(void)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

int use(void)
{
  const int a[2] = {1, seven()};
  int b = get(&a[1]);
  CERASTES_CHECK(b == 1);  // <- here
  return b;
}
