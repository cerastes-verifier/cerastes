// expect: rejected cerastes-unsupported_type @ L16
// expect: rejected cerastes-unsupported_type @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp.c
// Pins: record 0076 Not built (S15; C6): the pointee of `K *const *` is a `const` cell, as a parameter and as the type of a local that takes the address of a `const` local (UNSURE: the tag and, in the second, whether the `const` local is named first)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int param(int (*const *pp)(int))  // <- here
{
  return pp != NULL;
}

int local(void)
{
  int (*const p)(int) = inc; int (*const *pp)(int) = &p;  // <- here
  return pp != NULL;
}
