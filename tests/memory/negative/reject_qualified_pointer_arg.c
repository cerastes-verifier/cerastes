// expect: rejected incompatible_param @ L18
// c-only: C++ accepts this conversion (qualification conversion, ptrptr_const_both.cpp); in C the front end rejects it here
// twin: tests/memory/ptrptr_const_middle.c
// Pins: 0040 item 2 (P62 H2): the same conversion of an argument to a const int *const * parameter is the front end's #167 at the merged fork
#include <cerastes.h>
#include <stddef.h>

int take(const int *const *q)
{
  return q == NULL;
}

int qualified_arg(void)
{
  int x = 0;
  int *p = &x;
  int **pp = &p;
  return take(pp);
}
