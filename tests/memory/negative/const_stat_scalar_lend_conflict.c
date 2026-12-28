// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: M8: a callee that holds `K` itself and takes `&K` as a `reads` argument: the held share is not lent and held at once (record 0075 item 11 (c))
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

static int both(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  const int *q = &K;
  return *q;
}

int main(void)
{
  int v = both(&K);  // <- here
  (void)v;
  return 0;
}
