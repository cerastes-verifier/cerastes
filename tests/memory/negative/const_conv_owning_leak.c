// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/const_conv_owning.c
// Pins: an `owning` local over a pointer to `const`, from an `owning` result over one, holds its block: a return without `free` loses it
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING const int *make_zero(void)
{
  return (const int *)calloc(1, sizeof(int));
}

int f(void)
{
  CERASTES_OWNING const int *p = make_zero();
  if (p == NULL) {
    return -1;
  }
  return *p;  // <- here
}
