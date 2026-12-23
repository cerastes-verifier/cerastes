#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int a[4];
};

void f(int *x, struct buf *s)
    CERASTES_REQUIRES(cerastes_owns(*x) && (s == NULL || cerastes_owns_block(s)))
    CERASTES_ENSURES(cerastes_owns(*x))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *x = i;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  free(s);
}
