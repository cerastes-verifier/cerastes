// r35_fnptr_set.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

typedef void set_fn(struct buf *b)
    CERASTES_REQUIRES(cerastes_owns(b->data) && b->data == NULL)
    CERASTES_ENSURES(cerastes_owns(b->data) && (b->data == NULL || cerastes_owns_block(b->data)));

int f(set_fn *m)
    CERASTES_REQUIRES(m != NULL)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data == NULL) {
      m(&s);
    }
    s.n = i;
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  return r;
}
