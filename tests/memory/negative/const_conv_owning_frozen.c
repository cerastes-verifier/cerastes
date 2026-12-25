// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/const_conv_owning.c
// Pins: an `owning` parameter over a pointer to `const` asks `write`: it is not lent a frozen local
// Pre-registered from record 0078 items 3 and 13, before any run
#include <cerastes.h>
#include <stddef.h>

void set_cell(CERASTES_OWNING const int *p)
{
  if (p != NULL) {
    *(int *)p = 1;
  }
}

void f(void)
{
  const int k = 1;
  set_cell(&k);  // <- here
}
