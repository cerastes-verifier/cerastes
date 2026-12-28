// expect: error check @ L21
// mode: c++20
// twin: tests/memory/const_stat_scalar_constexpr.cpp
// Pins: the value row of a `constexpr` object's block: `get(&K)` is 5, not 6
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

constexpr int K = 5;

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int main()
{
  int a = get(&K);
  CERASTES_CHECK(a == 6);  // <- here
  (void)a;
  return 0;
}
