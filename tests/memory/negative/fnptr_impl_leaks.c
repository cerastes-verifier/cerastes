// expect: error function-type:leak @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_returns_pointer.c
// Pins: record 0076 item 5: an implementer that hands its caller a block the type cannot pass on: the dispatcher leaks it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

#include <stdlib.h>

int *make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 0;
  }
  return q;
}

int use(void)
{
  int *(*f)(void) = make;  // <- here
  return f != NULL;
}
