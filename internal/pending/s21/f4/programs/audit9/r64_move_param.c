// r64_move_param.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

int f(struct buf *t)
    CERASTES_REQUIRES(cerastes_owns(*t) && (t->data == NULL || cerastes_owns_block(t->data)))
    CERASTES_ENSURES(cerastes_owns(*t) && t->data == NULL)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (t->data != NULL && s.data == NULL) {
      s.data = t->data;
      t->data = NULL;
    }
    s.n = i;
    i = i + 1;
  }
  free(t->data);
  t->data = NULL;
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  return r;
}
