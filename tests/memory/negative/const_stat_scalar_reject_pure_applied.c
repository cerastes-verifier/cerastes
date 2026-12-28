// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: M8: a `pure` function that names `*&K`, written before the code that takes `&K` and applied in a contract (record 0078 item 4)
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

const int K = 5;

CERASTES_PURE int k_of(void)
{
  return *&K;  // <- here
}

int holder(void)
    CERASTES_ENSURES(r, r == k_of())
{
  const int *p = &K;
  return *p;
}

int main(void)
{
  return 0;
}
