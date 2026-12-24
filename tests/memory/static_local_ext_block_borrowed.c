// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 19 (question 824): beside a handed-out `static` local, heap blocks that cannot be the local are accepted: a block site rooted at a parameter (an `owning` member, tied to the pointer it was), one rooted at a file-scope global (the same tie), and a block of `malloc` (vlibc carries no atom)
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
  int* q = where();
  refill(o);
  *q = 3;
  if (o->p != NULL)
  {
    *o->p = 5;
    CERASTES_CHECK(*o->p == 5);
  }
  CERASTES_CHECK(*q == 3);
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
