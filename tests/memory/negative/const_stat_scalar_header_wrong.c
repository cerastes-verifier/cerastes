// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_header.c
// Pins: the header's `static const` read through its address is 4, not 5
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include "../headers/const_stat_scalar_header.h"

int holder(void)
    CERASTES_ENSURES(r, r == 5)
{
  const int *p = &limit;
  return *p;  // <- here
}

int main(void)
{
  return 0;
}
