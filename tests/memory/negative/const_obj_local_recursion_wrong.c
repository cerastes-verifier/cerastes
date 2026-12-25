// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/const_obj_local_recursion.c
// Pins: a frozen local passed down a recursion keeps its value
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

static int down(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
    CERASTES_DECREASES(n)
{
  if (n == 0) {
    return *p;
  }
  return down(p, n - 1);
}

int use(void)
{
  const int k = 4;
  int a = down(&k, 3);
  CERASTES_CHECK(a == 5);  // <- here
  return a;
}
