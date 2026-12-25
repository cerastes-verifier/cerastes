#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
CERASTES_PREDICATE bool boxed(int *p)
{
  return p == NULL || cerastes_owns_block(p);
}
int *obtain(void) CERASTES_ENSURES(r, boxed(r) && r != NULL);
void lose(int *n) CERASTES_REQUIRES(boxed(n));
void keep(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void where(void)
{
  static int s;
  keep(&s);
  int *p = obtain();
  s = 3;
  CERASTES_UNFOLD(boxed(p));
  *p = 5;
  CERASTES_CHECK(s == 3);
  CERASTES_FOLD(boxed(p));
  lose(p);
}
