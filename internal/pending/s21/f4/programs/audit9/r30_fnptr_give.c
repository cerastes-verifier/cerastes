// r30_fnptr_give.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

typedef int *give_t(void);
int *give(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int *p = (int *)malloc(sizeof(int));
  if (p != NULL) {
    *p = 3;
  }
  return p;
}

int f(void)
{
  struct buf s = { NULL, 0 };
  give_t *g = give;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data == NULL) {
      s.data = g();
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
