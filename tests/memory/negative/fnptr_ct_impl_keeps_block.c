// expect: error function-type:leak @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_heap.c
// Pins: record 0076 item 5: the type takes the block for good, the implementer gives it back: the dispatcher holds a block its contract does not return, `function-type` with `leak`
#include <cerastes.h>
#include <stddef.h>

typedef void dropper_fn(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p));

void keep(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  *p = 0;
}

int use(void)
{
  dropper_fn *d = keep;  // <- here
  return d != NULL;
}
