// expect: error null-dereference @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_param_address.c
// Pins: record 0076 item 9: the cell of a parameter holds the argument's value, which may be null
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int apply(int (*f)(int), int x)
{
  int (**pp)(int) = &f;
  return (*pp)(x);  // <- here
}

int use(int x)
{
  return apply(NULL, x);
}
