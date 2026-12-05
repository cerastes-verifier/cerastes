// expect: error uninitialized @ L21
// mode: c23, c++20
// twin: tests/memory/pred_int_block.c
// Pins: 0069 item 6
// Pre-registered from record 0069 item 1 and 6, before any run; one error: `uninitialized` at the `fold` of a block of one int that was never written
#include <cerastes.h>
#include <stdlib.h>

CERASTES_PREDICATE bool int_cell(int *p)
{
  return cerastes_owns_block(p);
}

int *create_int(void)
    CERASTES_ENSURES(r, int_cell(r))
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    abort();
  }
  CERASTES_FOLD(int_cell(p));  // <- here
  return p;
}
