// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_read.c
// Pins: a store through a written cast of `&K`: the block holds half of the cell (record 0078 item 13)
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int main(void)
{
  int *p = (int *)&K;
  *p = 6;  // <- here
  return 0;
}
