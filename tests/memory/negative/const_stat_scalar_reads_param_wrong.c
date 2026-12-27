// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: a holder that lends `&K` to `get` claims the result 6
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int holder(void)
    CERASTES_ENSURES(r, r == 6)
{
  return get(&K);  // <- here
}

int main(void)
{
  int b = holder();
  (void)b;
  return 0;
}
