// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/const_obj_local_scalar.c
// Pins: the value of a frozen scalar read back through a `reads` callee is its initializer's, not another
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int use(void)
{
  const int k = 7;
  int a = get(&k);
  CERASTES_CHECK(a == 8);  // <- here
  return a;
}
