// expect: rejected cerastes-unsupported_expression @ L15
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_read.c
// Pins: `free((void *)&K)`: refused (a read-only block is no allocation, record 0078 item 13)
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

#include <stdlib.h>

static const int K = 5;

int main(void)
{
  free((void *)&K);  // <- here
  return 0;
}
