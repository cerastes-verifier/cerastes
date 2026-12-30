// r36_move_given.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

struct buf mk(int v)
    CERASTES_ENSURES(r, r.data == NULL || cerastes_owns_block(r.data))
{
  struct buf t = { NULL, 0 };
  t.data = (int *)malloc(sizeof(int));
  if (t.data != NULL) {
    *t.data = v;
  }
  t.n = v;
  return t;
}

int f(void)
{
  struct buf s = { NULL, 0 };
  struct buf t = mk(4);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data == NULL) {
      s = t;
      t.data = NULL;
    }
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;
  free(t.data);
  t.data = NULL;
  return r;
}
