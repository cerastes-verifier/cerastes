// expect: rejected cerastes-unsupported_declaration @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_static_cover_block_counter.c
// Pins: record 0076 item 8 (B) (M8): a handed-out `static` structure with two pointer leaves, on a declared-only function whose contract hands over a block under `owns(*r)` beside an `owning` cell: the lowering drops the block of a covered output, so the local is refused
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

int** where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct cell s;  // <- here
  return &s.m;
}
