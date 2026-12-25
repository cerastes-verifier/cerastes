// expect: error leak @ L14
// mode: c23, c++20
// twin: tests/memory/const_conv_owning_static_local.c
// Pins: an `owning` `static` local over a pointer to `const` holds its block: overwriting it loses it
#include <cerastes.h>
#include <stdlib.h>

int f(void)
{
  CERASTES_OWNING static const int *s = NULL;
  if (s == NULL) {
    s = (const int *)calloc(1, sizeof(int));
  }
  s = (const int *)calloc(1, sizeof(int));  // <- here
  return s == NULL;
}
