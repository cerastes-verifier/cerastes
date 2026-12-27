// expect: rejected cerastes-unsupported_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: 1509: a `reads` atom on a `const` object of static storage
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int f(void)
    CERASTES_REQUIRES(cerastes_reads(K))  // <- here
{
  const int *p = &K;
  return *p;
}

int main(void)
{
  return 0;
}
