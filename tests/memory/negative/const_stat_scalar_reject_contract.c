// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: M8: `&K` in the contract of a function with a body
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int f(const int *p)
    CERASTES_REQUIRES(p == &K)  // <- here
{
  return 0;
}

int main(void)
{
  return 0;
}
