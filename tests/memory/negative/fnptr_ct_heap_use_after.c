// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_heap.c
// Pins: record 0076 items 5, 6: the type takes the block for good: the caller's read after the call through the pointer is `permission`
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef void dropper_fn(int *p)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p));

int after(dropper_fn *d)
    CERASTES_REQUIRES(d != NULL)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 7;
  d(p);
  return *p;  // <- here
}
