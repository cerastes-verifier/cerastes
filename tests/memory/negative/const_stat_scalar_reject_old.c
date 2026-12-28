// expect: rejected cerastes-unsupported_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: M8: `&K` under `old`
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int f(void)
    CERASTES_ENSURES(r, r == cerastes_old(*&K))  // <- here
{
  const int *p = &K;
  return *p;
}

int main(void)
{
  return 0;
}
