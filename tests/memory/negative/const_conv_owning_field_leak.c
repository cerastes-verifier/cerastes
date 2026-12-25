// expect: error leak @ L21
// mode: c23, c++20
// twin: tests/memory/const_conv_owning.c
// Pins: an `owning` field over a pointer to `const` holds its block: freeing the structure alone loses it
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct box {
  const int *data CERASTES_OWNING;
  int n;
};

void box_destroy(struct box *b)
    CERASTES_REQUIRES(b == NULL || cerastes_owns_block(b))
{
  if (b != NULL) {
    free(b);
  }
}  // <- here
