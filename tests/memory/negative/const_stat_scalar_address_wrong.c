// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_address.c
// Pins: the value row of the block: the function claims 6 for the read through `&G`
#include <cerastes.h>

const int G = 5;
int address_of_global(void)
    CERASTES_ENSURES(r, r == 6)
{
  const int *p = &G;
  return *p;  // <- here
}
