// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_read.c
// Pins: the value row of the block: a read through `&G` claimed to be 7 fails
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

const int G = 6;

int main(void)
{
  const int *q = &G;
  CERASTES_CHECK(*q == 7);  // <- here
  return *q;
}
