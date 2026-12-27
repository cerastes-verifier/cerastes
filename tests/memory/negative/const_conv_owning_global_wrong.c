// expect: error leak @ L13
// mode: c23, c++20
// twin: tests/memory/const_conv_owning_global.c
// Pins: an `owning` global over a pointer to `const` holds its block: overwriting it loses it
#include <cerastes.h>
#include <stdlib.h>

CERASTES_OWNING const int *g = NULL;

int main(void)
{
  g = (const int *)calloc(1, sizeof(int));
  g = NULL;  // <- here
  return 0;
}
