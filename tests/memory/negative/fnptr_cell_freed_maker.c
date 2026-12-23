// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_freed.c
// Pins: record 0076 item 9: a maker that stores null does not meet its `r->cb != NULL`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct ops {
  int (*cb)(int);
  int k;
};

struct ops *make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
    CERASTES_ENSURES(r, r == NULL || r->cb != NULL)
{
  struct ops *s = (struct ops *)malloc(sizeof(struct ops));
  if (s != NULL) {
    s->cb = NULL;
    s->k = 0;
  }
  return s;  // <- here
}
