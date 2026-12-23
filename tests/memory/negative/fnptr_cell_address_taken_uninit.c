// expect: error uninitialized @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_address_taken.c
// Pins: record 0076 item 9: a cell of an uninitialized local read through its address: `uninitialized`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int x)
{
  int (*p)(int);
  int (**pp)(int) = &p;
  return (*pp)(x);  // <- here
}
