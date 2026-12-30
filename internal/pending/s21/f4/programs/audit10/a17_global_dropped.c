// a17_global_dropped.c
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

static struct buf g;

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct buf u = { NULL, 0 };
    u.data = (int *)malloc(sizeof(int));
    u.n = i;
    free(u.data);
    u.data = NULL;
    if (i == 1) {
      free(g.data);
      g.data = NULL;
    }
    i = i + 1;
  }
  int r = 0;
  if (g.data != NULL) {
    r = *g.data;
  }
  free(g.data);
  g.data = NULL;
  return r;
}
