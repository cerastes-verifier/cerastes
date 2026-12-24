// expect: rejected cerastes-unsupported_declaration @ L16
// mode: c23, c++20
// twin: tests/memory/static_local_ext_block_borrowed.c
// Pins: record 0076 item 19 (question 824): the block site stands behind the result of `get` under `reads(*r)`, which rule (B) of item 8 does not look at (it asks `owns` outputs only). The other file of `get` has `static int *other; other = where(); return &other;` through a `void *`, so the caller takes `s` for a block of its own and `CERASTES_CHECK(*q == NULL)` verified where `s` is not null
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r) && *r != NULL && cerastes_owns_block(*r));

int** where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int* s;
  return &s;
}

int* use(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int** q = where();
  int** w = get();
  int* x = *w;
  *q = NULL;
  if (x != NULL)
  {
    *x = 5;
    CERASTES_CHECK(*q == NULL);
  }
  return x;
}
