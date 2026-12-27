// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: M8: `&K` in a `check`
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int main(void)
{
  const int *p = &K;
  CERASTES_CHECK(p == &K);  // <- here
  return *p - 5;
}
