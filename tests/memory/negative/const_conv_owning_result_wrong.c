// expect: error leak @ L15
// mode: c23, c++20
// twin: tests/memory/const_conv_owning_result.c
// Pins: an `owning` result over a pointer to `const` must be kept by an owner or freed
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING const int *mk(void) { return (const int *)calloc(1, sizeof(int)); }

int use(void)
{
  const int *p = mk();
  return p == NULL ? 0 : 1;
}  // <- here
