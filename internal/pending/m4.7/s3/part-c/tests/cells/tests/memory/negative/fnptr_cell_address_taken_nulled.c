// expect: error null-dereference @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_address_taken.c
// Pins: record 0076 item 9: a store through the address is seen by a call by name
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(int x)
{
  int (*p)(int) = inc;
  int (**pp)(int) = &p;
  *pp = NULL;
  return p(x);  // <- here
}
