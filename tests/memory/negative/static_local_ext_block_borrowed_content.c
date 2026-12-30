// expect: error check @ L41
// mode: c23, c++20
// twin: tests/memory/static_local_ext_block_borrowed.c
// Pins: the twin of static_local_ext_block_borrowed: `refill` borrows the block of `o->p` and may write it, so what was stored there before the call is not known after it. `from_parameter` holds no result of `where()` (question 2237: with it the run takes over 300 s); the whole program is tests/long/memory/negative/static_local_ext_block_borrowed_content_result_held.c
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct box
{
  CERASTES_OWNING int* p;
};

int* owned_global;

void refill(struct box* o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o) && o->p == cerastes_old(o->p));

void refill_global(void)
    CERASTES_REQUIRES(cerastes_owns(owned_global) && cerastes_owns_block(owned_global))
    CERASTES_ENSURES(cerastes_owns(owned_global) && cerastes_owns_block(owned_global) && owned_global == cerastes_old(owned_global));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;
  return &s;
}

void from_parameter(struct box* o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o))
{
  // No `where()` here: a caller that holds its result takes minutes in C23 (the long test)
  if (o->p != NULL)
  {
    *o->p = 9;
    refill(o);
    CERASTES_CHECK(o->p == NULL || *o->p == 9);
  }
}

void from_global(void)
    CERASTES_REQUIRES(cerastes_owns(owned_global) && cerastes_owns_block(owned_global))
    CERASTES_ENSURES(cerastes_owns(owned_global) && cerastes_owns_block(owned_global))
{
  int* q = where();
  refill_global();
  *q = 3;
  *owned_global = 6;
  CERASTES_CHECK(*q == 3);
}

void from_malloc(void)
{
  int* q = where();
  int* m = (int*)malloc(sizeof(int));
  if (m == NULL)
  {
    abort();
  }
  *m = 7;
  *q = 3;
  CERASTES_CHECK(*q == 3);
  CERASTES_CHECK(*m == 7);
  free(m);
}
