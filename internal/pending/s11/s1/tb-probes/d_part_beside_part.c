#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int a[4];
};

void f(struct buf *s, struct buf *t)
    CERASTES_REQUIRES((s == NULL || cerastes_owns_block(s)) && cerastes_owns_block(t))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t->a[0] = i;
    if (s != NULL) {
      s->a[0] = i;
    }
    i += 1;
  }
  free(s);
  free(t);
}
