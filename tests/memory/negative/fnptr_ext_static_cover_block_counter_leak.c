// expect: error leak @ L35
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_static_cover_block_counter.c
// Pins: the caller frees the block of `*r` only where the result is its own cell: elsewhere the block is dropped
// Pre-registered from record 0055 item 3 ("The read of a covered place") and record 0076 item 8 before the merge of S16's main; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct cell
{
  int* m;
  int* k;
  int n;
};

int** get(CERASTES_OWNING int** p)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
    CERASTES_ENSURES(r, *r == NULL || cerastes_owns_block(*r));

int tick(void)
{
  static struct cell s;
  s.n = 1;
  s.k = NULL;
  int* c = NULL;
  int** q = get(&c);
  CERASTES_CHECK(q != &s.m);
  CERASTES_CHECK(q != &s.k);
  if (q == &c)
  {
    free(*q);
  }
  return s.n > 0;
}  // <- here
