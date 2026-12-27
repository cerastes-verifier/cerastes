// expect: error leak @ L12
// mode: c23, c++20
// twin: tests/memory/const_conv_owning_local.c
// Pins: an `owning` local over a pointer to `const` holds its block: returning without `free` loses it
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int f(void)
{
  CERASTES_OWNING const int *p = (const int *)calloc(1, sizeof(int));
  return p == NULL ? 0 : 1;  // <- here
}
