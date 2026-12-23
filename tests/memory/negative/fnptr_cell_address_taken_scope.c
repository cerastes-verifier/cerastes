// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_address_taken.c
// Pins: record 0076 item 9: the cell of an address-taken local goes with its scope: a call through its address after the block fails
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(int x)
{
  int (*g)(int) = inc;
  int (**pp)(int) = &g;
  {
    int (*p)(int) = inc;
    pp = &p;
  }
  return (*pp)(x);  // <- here
}
