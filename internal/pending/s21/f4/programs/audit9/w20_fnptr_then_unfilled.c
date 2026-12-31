// w20_fnptr_then_unfilled.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

typedef int *maker_fn(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));

int f(maker_fn *m)
    CERASTES_REQUIRES(m != NULL)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data == NULL) {
      s.data = m();
    }
    if (i == 2) {
      free(s.data);
      s.data = (int *)malloc(sizeof(int));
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
