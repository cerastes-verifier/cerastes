#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
CERASTES_PREDICATE bool boxed(int *p)
{
  return p == NULL || cerastes_owns_block(p);
}
int *obtain(void) CERASTES_ENSURES(r, boxed(r) && r != NULL);
void lose(int *n) CERASTES_REQUIRES(boxed(n));
int *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;
  return &s;
}
void use(void)
{
  int *q = where();
  int *p = obtain();
  *q = 3;
  CERASTES_UNFOLD(boxed(p));
  *p = 5;
  CERASTES_CHECK(*q == 3);
  CERASTES_FOLD(boxed(p));
  lose(p);
}
