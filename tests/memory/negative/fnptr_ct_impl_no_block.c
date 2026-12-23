// expect: error function-type:permission @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_heap.c
// Pins: record 0076 items 4, 5: the type's result hands over a block, a declared-only implementer promises only a non-null pointer: `function-type` with `permission`
#include <cerastes.h>
#include <stddef.h>

typedef int *maker_fn(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));

int *borrowed(void)
    CERASTES_ENSURES(r, r != NULL);

int use(void)
{
  maker_fn *m = borrowed;  // <- here
  return m != NULL;
}
