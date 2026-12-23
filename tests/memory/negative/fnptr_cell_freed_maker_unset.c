// expect: error uninitialized @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_freed.c
// Pins: record 0076 item 9: a maker that never stores the member: its `owns_block` result reads a cell before it is written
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
{
  struct ops *s = (struct ops *)malloc(sizeof(struct ops));
  if (s != NULL) {
    s->k = 0;
  }
  return s;  // <- here
}
