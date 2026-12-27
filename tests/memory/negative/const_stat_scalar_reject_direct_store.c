// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_read.c
// Pins: a write that names the block behind the cast (record 0075 item 11)
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int main(void)
{
  *(int *)&K = 6;  // <- here
  return 0;
}
